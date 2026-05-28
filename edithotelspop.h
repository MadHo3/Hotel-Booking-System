#ifndef EDITHOTELSPOP_H
#define EDITHOTELSPOP_H

#include "hotel.h"
#include <QDialog>

namespace Ui
{
class EditHotelsInfo;
}

class EditHotelsInfo : public QDialog
{
    Q_OBJECT

  public:
    explicit EditHotelsInfo(Hotel &hotels, QWidget *parent = nullptr);
    ~EditHotelsInfo();
    int roomsCountTemp;

  private slots:
    void updateHotelsInfoPop();


  private:
    Ui::EditHotelsInfo *ui;
    Hotel *h;
};

#endif // EDITHOTELSPOP_H
