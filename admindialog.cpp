#include "admindialog.h"
#include "ui_admindialog.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QMessageBox>
#include <QListWidgetItem>

AdminDialog::AdminDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::AdminDialog)
{
    ui->setupUi(this);
    this->setMinimumSize(420, 360);
    this->setWindowTitle("SCADA Administrative Security Console");
    refreshAdminUserList();
}

AdminDialog::~AdminDialog() {
    delete ui;
}

void AdminDialog::refreshAdminUserList() {
    ui->admin_user_list->clear();
    QSqlQuery query("SELECT username, is_blocked FROM users");
    while (query.next()) {
        QString user = query.value(0).toString();
        int blocked = query.value(1).toInt();
        QString statusText = (blocked == 1) ? " [⛔ BLOCKED - 3/3 FAILURES]" : " [✓ ACTIVE NORMAL]";
        ui->admin_user_list->addItem(user + statusText);
    }
}

void AdminDialog::on_btn_admin_unblock_clicked() {
    QListWidgetItem *selectedItem = ui->admin_user_list->currentItem();
    if (!selectedItem) {
        QMessageBox::warning(this, "Selection Required", "Please click on a username row from the list first.");
        return;
    }

    QString itemText = selectedItem->text();
    QString targetUser = itemText.split(" ").at(0);

    if (targetUser == "admin") return;

    QSqlQuery updateQuery;
    updateQuery.prepare("UPDATE users SET attempts = 0, is_blocked = 0 WHERE username = :user");
    updateQuery.bindValue(":user", targetUser);

    if (updateQuery.exec()) {
        QMessageBox::information(this, "Success", "Operator account '" + targetUser + "' has been unblocked!");
        refreshAdminUserList();
    }
}
