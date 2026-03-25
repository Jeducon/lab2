#include "MainWindow.h"
#include "FindDialog.h"

#include <QPlainTextEdit>
#include <QMenuBar>
#include <QAction>
#include <QTextCursor>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    m_editor(new QPlainTextEdit(this)),
    m_findDialog(new FindDialog(this))
{
    setCentralWidget(m_editor);
    setWindowTitle(tr("Простий редактор"));

    auto *editMenu = menuBar()->addMenu(tr("Правка"));

    auto *findAct = new QAction(tr("Знайти..."), this);
    findAct->setShortcut(QKeySequence::Find);

    connect(findAct, &QAction::triggered,
            this, &MainWindow::showFindDialog);

    editMenu->addAction(findAct);

    // опційно: хоткей F3 для "знайти далі"
    auto *findNextAct = new QAction(tr("Знайти далі"), this);
    findNextAct->setShortcut(Qt::Key_F3);
    connect(findNextAct, &QAction::triggered,
            this, &MainWindow::findNext);
    editMenu->addAction(findNextAct);
}

void MainWindow::showFindDialog()
{
    if (m_findDialog->exec() == QDialog::Accepted)
        findNext();
}

void MainWindow::findNext()
{
    const QString meta = m_findDialog->pattern();
    if (meta.isEmpty())
        return;

    static bool firstSearch = true;

    bool fromStart = false;
    if (firstSearch) {
        fromStart = m_findDialog->fromStart();
        firstSearch = false;
    }

    if (!findWithMeta(meta, fromStart)) {
        QMessageBox::information(this, tr("Пошук"),
                                 tr("Більше співпадінь не знайдено"));
        firstSearch = true;
    }
}

// перетворюємо твій меташаблон у пошук з QRegularExpression
QVector<Token> MainWindow::parseMask(const QString &mask)
{
    QVector<Token> tokens;
    for (int i = 0; i < mask.size(); ) {
        if (mask[i] == '{') {
            int j = mask.indexOf('}', i + 1);
            if (j == -1) {
                tokens.push_back({Token::Literal, mask[i], 0});
                ++i;
                continue;
            }
            bool ok = false;
            int len = mask.mid(i + 1, j - i - 1).toInt(&ok);
            if (ok) {
                tokens.push_back({Token::Meta, QChar(), len});
            } else {
                for (int k = i; k <= j; ++k)
                    tokens.push_back({Token::Literal, mask[k], 0});
            }
            i = j + 1;
        } else {
            tokens.push_back({Token::Literal, mask[i], 0});
            ++i;
        }
    }
    return tokens;
}

static bool isAscendingDistinct(const QString &s)
{
    if (s.size() == 0) return false;
    for (int i = 0; i + 1 < s.size(); ++i) {
        ushort a = s[i].unicode();
        ushort b = s[i+1].unicode();
        if (!(a < b))
            return false;
    }
    return true;
}

bool MainWindow::matchWordWithMask(const QString &word,
                                   const QVector<Token> &tokens)
{
    int pos = 0;
    for (const Token &t : tokens) {
        if (t.type == Token::Literal) {
            if (pos >= word.size() || word[pos] != t.ch)
                return false;
            ++pos;
        } else { // Meta {len}
            if (pos + t.len > word.size())
                return false;
            QString seq = word.mid(pos, t.len);
            if (!isAscendingDistinct(seq))
                return false;
            pos += t.len;
        }
    }
    return pos == word.size();
}

bool MainWindow::findWithMeta(const QString &mask, bool fromStart)
{
    QVector<Token> tokens = parseMask(mask);
    QString text = m_editor->toPlainText();

    int startPos = fromStart ? 0 : m_editor->textCursor().position();

    auto isSep = [](QChar c) {
        return c.isSpace() || QString(".,;:!?()[]{}\"'").contains(c);
    };

    int i = startPos;
    while (i < text.size()) {
        while (i < text.size() && isSep(text[i])) ++i;
        if (i >= text.size()) break;

        int wordStart = i;
        while (i < text.size() && !isSep(text[i])) ++i;
        int wordEnd = i;

        QString word = text.mid(wordStart, wordEnd - wordStart);

        if (matchWordWithMask(word, tokens)) {
            QTextCursor c = m_editor->textCursor();
            c.setPosition(wordStart);
            c.setPosition(wordEnd, QTextCursor::KeepAnchor);
            m_editor->setTextCursor(c);
            return true;
        }
    }
    return false;
}
