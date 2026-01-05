#ifndef SIGNUPDIALOG_H
#define SIGNUPDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QLabel>
#include <QPushButton>
#include "moviedatabase.h"

class SignupDialog : public QDialog
{
    Q_OBJECT
public:
    explicit SignupDialog(MovieDatabase *db, QWidget *parent = nullptr);

    User createdUser() const { return m_user; }

private slots:
    void handleCreate();

private:
    MovieDatabase *m_db;
    QLineEdit *m_usernameEdit;
    QLineEdit *m_passwordEdit;
    QLineEdit *m_passwordRepeatEdit;
    QLabel *m_errorLabel;
    QPushButton *m_createButton;

    User m_user;
};

#endif // SIGNUPDIALOG_H
