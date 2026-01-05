#include "signupdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>

SignupDialog::SignupDialog(MovieDatabase *db, QWidget *parent)
    : QDialog(parent),
      m_db(db)
{
    setWindowTitle("Create Account");
    resize(350, 200);

    auto *mainLayout = new QVBoxLayout(this);

    auto *userLayout = new QHBoxLayout();
    auto *userLabel = new QLabel("Username:", this);
    m_usernameEdit = new QLineEdit(this);
    userLayout->addWidget(userLabel);
    userLayout->addWidget(m_usernameEdit);

    auto *passLayout = new QHBoxLayout();
    auto *passLabel = new QLabel("Password:", this);
    m_passwordEdit = new QLineEdit(this);
    m_passwordEdit->setEchoMode(QLineEdit::Password);
    passLayout->addWidget(passLabel);
    passLayout->addWidget(m_passwordEdit);

    auto *pass2Layout = new QHBoxLayout();
    auto *pass2Label = new QLabel("Repeat password:", this);
    m_passwordRepeatEdit = new QLineEdit(this);
    m_passwordRepeatEdit->setEchoMode(QLineEdit::Password);
    pass2Layout->addWidget(pass2Label);
    pass2Layout->addWidget(m_passwordRepeatEdit);

    m_errorLabel = new QLabel(this);
    m_errorLabel->setStyleSheet("color: red;");
    m_errorLabel->setVisible(false);

    m_createButton = new QPushButton("Create", this);
    connect(m_createButton, &QPushButton::clicked,
            this, &SignupDialog::handleCreate);

    mainLayout->addLayout(userLayout);
    mainLayout->addLayout(passLayout);
    mainLayout->addLayout(pass2Layout);
    mainLayout->addWidget(m_errorLabel);
    mainLayout->addWidget(m_createButton);

    setLayout(mainLayout);
}

void SignupDialog::handleCreate()
{
    const QString username = m_usernameEdit->text().trimmed();
    const QString pass = m_passwordEdit->text();
    const QString pass2 = m_passwordRepeatEdit->text();

    if (username.isEmpty() || pass.isEmpty() || pass2.isEmpty()) {
        m_errorLabel->setText("All fields are required.");
        m_errorLabel->setVisible(true);
        return;
    }

    if (pass != pass2) {
        m_errorLabel->setText("Passwords do not match.");
        m_errorLabel->setVisible(true);
        return;
    }

    if (m_db->hasUser(username)) {
        m_errorLabel->setText("This username is already taken.");
        m_errorLabel->setVisible(true);
        return;
    }

    User u;
    if (!m_db->createUser(username, pass, u)) {
        m_errorLabel->setText("Could not create user.");
        m_errorLabel->setVisible(true);
        return;
    }

    m_user = u;
    accept();
}
