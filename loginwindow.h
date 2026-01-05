#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QDialog>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include "moviedatabase.h"
#include "user.h"

class LoginWindow : public QDialog
{
    Q_OBJECT
public:
    explicit LoginWindow(MovieDatabase *db, QWidget *parent = nullptr);

signals:
    void loginSuccess(const User &user);

private slots:
    void handleLogin();
    void handleSignup();

private:
    MovieDatabase *m_db;

    QLineEdit *m_usernameEdit;
    QLineEdit *m_passwordEdit;
    QLabel *m_errorLabel;
    QPushButton *m_loginButton;
    QPushButton *m_signupButton;
};

#endif // LOGINWINDOW_H
