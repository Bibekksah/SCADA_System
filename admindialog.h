#ifndef ADMINDIALOG_H
#define ADMINDIALOG_H

#include <QDialog>

QT_BEGIN_NAMESPACE
namespace Ui { class AdminDialog; }
QT_END_NAMESPACE

class AdminDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AdminDialog(QWidget *parent = nullptr);
    ~AdminDialog();

private slots:
    void on_btn_admin_unblock_clicked();
    void refreshAdminUserList();

private:
    Ui::AdminDialog *ui;
};

#endif // ADMINDIALOG_H
