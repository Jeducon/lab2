#pragma once

#include <QDialog>
#include <QString>

class QLineEdit;
class QRadioButton;
class QPushButton;

class FindDialog : public QDialog
{
    Q_OBJECT
public:
    explicit FindDialog(QWidget *parent = nullptr);

    QString pattern() const;
    bool fromStart() const;

private:
    QLineEdit    *m_lineEdit;
    QRadioButton *m_fromStartRadio;
    QRadioButton *m_fromCursorRadio;
    QPushButton  *m_findButton;
    QPushButton  *m_closeButton;
};
