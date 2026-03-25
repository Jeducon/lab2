#include "FindDialog.h"
#include <QLineEdit>
#include <QRadioButton>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>

FindDialog::FindDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Знайти"));

    auto *label = new QLabel(tr("Текст пошуку:"));
    m_lineEdit = new QLineEdit;

    m_fromStartRadio  = new QRadioButton(tr("Спочатку"));
    m_fromCursorRadio = new QRadioButton(tr("Від курсора"));
    m_fromStartRadio->setChecked(true);

    m_findButton  = new QPushButton(tr("Шукати"));
    m_closeButton = new QPushButton(tr("Закрити"));

    connect(m_findButton,  &QPushButton::clicked,  this, &QDialog::accept);
    connect(m_closeButton, &QPushButton::clicked,  this, &QDialog::reject);

    auto *top = new QHBoxLayout;
    top->addWidget(label);
    top->addWidget(m_lineEdit);

    auto *radioLayout = new QVBoxLayout;
    radioLayout->addWidget(m_fromStartRadio);
    radioLayout->addWidget(m_fromCursorRadio);

    auto *btnLayout = new QVBoxLayout;
    btnLayout->addWidget(m_findButton);
    btnLayout->addWidget(m_closeButton);

    auto *mainLayout = new QVBoxLayout;
    mainLayout->addLayout(top);
    mainLayout->addLayout(radioLayout);
    mainLayout->addLayout(btnLayout);

    setLayout(mainLayout);
}

QString FindDialog::pattern() const
{
    return m_lineEdit->text();
}

bool FindDialog::fromStart() const
{
    return m_fromStartRadio->isChecked();
}
