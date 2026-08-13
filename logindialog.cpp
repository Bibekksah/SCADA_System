#include "logindialog.h"
#include "ui_logindialog.h"
#include <QMessageBox>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>

LoginDialog::LoginDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::LoginDialog)
{
    ui->setupUi(this);

    // =====================================================================
    // 🔐 FIXED: LOGIN DIALOG POPUP BACKGROUND IMAGE STYLE SHEET
    // =====================================================================
    this->setStyleSheet(
        "QDialog {"
        "   background-image: url(:/background_factory_image.jpeg);"
        "   background-position: center;"
        "   background-repeat: no-repeat;"
        "   background-size: cover;"
        "}"
        "QLabel {"
        "   color: #ffffff;" // Forces "Username" and "Password" text to glow in bright white
        "   background-color: rgba(0, 0, 0, 160);" // Adds a clean dark back-shadow text outline
        "   padding: 2px;"
        "   font-weight: bold;"
        "}"
    );
    // =====================================================================

    QSqlDatabase db = QSqlDatabase::database();
    if (!db.isOpen()) {
        QMessageBox::critical(this, "Database Connection Error", "The SCADA security database could not be reached.");
    }
}


LoginDialog::~LoginDialog() {
    delete ui;
}

QString LoginDialog::getLoggedInUser() const {
    return currentSessionUser;
}

// 1. ➕ SIGNUP BUTTON ROUTINE: Creates a brand-new multi-user operator profile dynamically
void LoginDialog::on_btn_signup_clicked() {
    QString user = ui->txt_username->text().trimmed();
    QString pass = ui->txt_password->text();

    if (user.isEmpty() || pass.isEmpty()) {
        QMessageBox::warning(this, "Empty Input", "Please type a Username and Password to register.");
        return;
    }

    if (user.toLower() == "admin") {
        QMessageBox::critical(this, "Denied", "The username 'admin' is a protected system keyword.");
        return;
    }

    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT username FROM users WHERE username = :user");
    checkQuery.bindValue(":user", user);
    if (checkQuery.exec() && checkQuery.next()) {
        QMessageBox::warning(this, "Duplicate Account", "This username is already taken. Please choose another.");
        return;
    }

    QSqlQuery insertQuery;
    insertQuery.prepare("INSERT INTO users (username, password, attempts, is_blocked) VALUES (:user, :pass, 0, 0)");
    insertQuery.bindValue(":user", user);
    insertQuery.bindValue(":pass", pass);

    if (insertQuery.exec()) {
        QMessageBox::information(this, "Success", "Account '" + user + "' registered successfully! You can now Log In.");
    } else {
        QMessageBox::critical(this, "Database Write Error", insertQuery.lastError().text());
    }
}

// 2. 🔐 LOGIN BUTTON ROUTINE: Authenticates users and enforces the 3-strike brute-force lockout rule
void LoginDialog::on_btn_dialog_login_clicked() {
    QString user = ui->txt_username->text().trimmed();
    QString pass = ui->txt_password->text();

    if (user.isEmpty() || pass.isEmpty()) return;

    QSqlQuery query;
    query.prepare("SELECT password, attempts, is_blocked FROM users WHERE username = :user");
    query.bindValue(":user", user);

    if (query.exec() && query.next()) {
        int isBlocked = query.value(2).toInt();
        int attempts = query.value(1).toInt();
        QString dbPassword = query.value(0).toString();

        if (isBlocked == 1) {
            QMessageBox::critical(this, "Account Locked",
                "This user profile is BLOCKED due to security violations!\nAn administrator must unblock this account via the Admin Portal.");
            return;
        }

        // CORRECT COMBINATION DETECTED
        if (pass == dbPassword) {
            QSqlQuery resetQuery;
            resetQuery.prepare("UPDATE users SET attempts = 0 WHERE username = :user");
            resetQuery.bindValue(":user", user);
            resetQuery.exec();

            currentSessionUser = user;
            this->accept(); // Grant login permission return code
        }
        // WRONG PASSWORD INPUT MATCH
        else {
            attempts++;
            QSqlQuery updateQuery;

            if (attempts >= 3) {
                updateQuery.prepare("UPDATE users SET attempts = 3, is_blocked = 1 WHERE username = :user");
                QMessageBox::critical(this, "SECURITY BAN", "Account '" + user + "' has been BLOCKED after 3 consecutive failures!");
            } else {
                updateQuery.prepare("UPDATE users SET attempts = :att WHERE username = :user");
                QMessageBox::warning(this, "Access Denied", "Incorrect credentials. Remaining attempts: " + QString::number(3 - attempts));
            }

            updateQuery.bindValue(":att", attempts);
            updateQuery.bindValue(":user", user);
            updateQuery.exec();
        }
    } else {
        QMessageBox::warning(this, "Access Denied", "Username not recognized inside system files.");
    }
}
