#ifndef RESERVEREQUESTDETAIL_H
#define RESERVEREQUESTDETAIL_H
#include "hotel.h"
#include <QDialog>

namespace Ui
{
class ReserveRequestDetail;
}

class ReserveRequestDetail : public QDialog
{
    Q_OBJECT

  public:
    explicit ReserveRequestDetail(Hotel &h, HotelClients &hc, QString mode, QWidget *parent = nullptr);
    ~ReserveRequestDetail();

  private:
    Ui::ReserveRequestDetail *ui;
};

#endif // RESERVEREQUESTDETAIL_H
