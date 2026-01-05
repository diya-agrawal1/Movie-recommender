#include "loginwindow.h"
#include "signupdialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>

LoginWindow::LoginWindow(MovieDatabase *db, QWidget *parent)
    : QDialog(parent),
      m_db(db)
{
    setWindowTitle("Movie Recommender - Login");
    resize(360, 190);
    setModal(true);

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

    m_errorLabel = new QLabel(this);
    m_errorLabel->setStyleSheet("color: red;");
    m_errorLabel->setVisible(false);

    auto *buttonLayout = new QHBoxLayout();
    m_loginButton = new QPushButton("Login", this);
    m_signupButton = new QPushButton("Sign Up", this);

    buttonLayout->addWidget(m_loginButton);
    buttonLayout->addWidget(m_signupButton);

    connect(m_loginButton, &QPushButton::clicked,
            this, &LoginWindow::handleLogin);
    connect(m_signupButton, &QPushButton::clicked,
            this, &LoginWindow::handleSignup);

    mainLayout->addLayout(userLayout);
    mainLayout->addLayout(passLayout);
    mainLayout->addWidget(m_errorLabel);
    mainLayout->addLayout(buttonLayout);

    setLayout(mainLayout);
}

void LoginWindow::handleLogin()
{
    const QString username = m_usernameEdit->text().trimmed();
    const QString password = m_passwordEdit->text();

    if (username.isEmpty() || password.isEmpty()) {
        m_errorLabel->setText("Please enter username and password.");
        m_errorLabel->setVisible(true);
        return;
    }

    User u;
    if (!m_db->checkCredentials(username, password, u)) {
        m_errorLabel->setText("Invalid username or password.");
        m_errorLabel->setVisible(true);
        return;
    }

    m_errorLabel->setVisible(false);
    emit loginSuccess(u);
    accept();
}

void LoginWindow::handleSignup()
{
    SignupDialog dlg(m_db, this);
    if (dlg.exec() == QDialog::Accepted) {
        User u = dlg.createdUser();
        m_usernameEdit->setText(u.username);
        m_passwordEdit->setText(u.password);
    }
}
