#ifndef EDITUSERSPOP_H
#define EDITUSERSPOP_H

#include "roles.h"
#include <QDialog>

namespace Ui
{
class EditUsersInfo;
}

class EditUsersInfo : public QDialog
{
    Q_OBJECT

  public:
    explicit EditUsersInfo(User &user, QWidget *parent = nullptr);
    ~EditUsersInfo();

  private slots:
    void updateUsersInfoPop();

  private:
    Ui::EditUsersInfo *ui;
    User *u;
};

#endif // EDITUSERSPOP_H
