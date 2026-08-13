#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui { class LoginDialog; }
QT_END_NAMESPACE

class LoginDialog : public QDialog
{
    Q_OBJECT

public:
    explicit LoginDialog(QWidget *parent = nullptr);
    ~LoginDialog();
    QString getLoggedInUser() const;

private slots:
    void on_btn_dialog_login_clicked();
    void on_btn_signup_clicked(); // CRUCIAL: Add this slot for registration tracking

private:
    Ui::LoginDialog *ui;
    int loginAttempts = 0;
    QString currentSessionUser;
};

#endif // LOGINDIALOG_H
