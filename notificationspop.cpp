#include "notificationspop.h"
#include "ui_notificationspop.h"


NotificationsPop::NotificationsPop(User &u, QWidget *parent) : QDialog(parent), ui(new Ui::NotificationsPop)
{
    ui->setupUi(this);
    ui->notificationsTable->setRowCount(u.notifications.size());
    for(int i = 0; i < u.notifications.size(); i++){
        char c;
        if(u.getCurrentRole() == "مدیر")
            c = 'A';
        else if(u.getCurrentRole() == "کارشناس")
            c = 'E';
        else
            c = 'C';

        if(u.notifications[i].noteRoles.contains(c)){
            QTableWidgetItem *notifNote = new QTableWidgetItem(u.notifications[i].notes);
            ui->notificationsTable->setItem(i, 0, notifNote);
        }else
            ui->notificationsTable->setRowHidden(i, true);
    }
    connect(ui->removeNotifsBtn, &QPushButton::clicked, this, [this, &u](){
        u.deleteNotifs();
        this->close();
    });
}

NotificationsPop::~NotificationsPop() { delete ui; }
