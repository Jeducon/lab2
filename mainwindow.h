#pragma once

#include <QMainWindow>

struct Token {
    enum Type { Literal, Meta } type;
    QChar ch;
    int len;
};

class QPlainTextEdit;
class FindDialog;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void showFindDialog();
    void findNext();

private:
    QVector<Token> parseMask(const QString &mask);
    bool matchWordWithMask(const QString &word,
                           const QVector<Token> &tokens);
    bool findWithMeta(const QString &mask, bool fromStart);

    QPlainTextEdit *m_editor;
    FindDialog     *m_findDialog;
};
