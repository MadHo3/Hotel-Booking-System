#ifndef NOTIFICATIONSPOP_H
#define NOTIFICATIONSPOP_H

#include <QDialog>
#include "roles.h"

namespace Ui
{
class NotificationsPop;
}

class NotificationsPop : public QDialog
{
    Q_OBJECT

  public:
    explicit NotificationsPop(User &u, QWidget *parent = nullptr);
    ~NotificationsPop();

  private:
    Ui::NotificationsPop *ui;
};

#endif // NOTIFICATIONSPOP_H
