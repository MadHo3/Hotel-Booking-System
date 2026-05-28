#ifndef RESERVEHOTELPOP_H
#define RESERVEHOTELPOP_H
#include "hotel.h"
#include "roles.h"
#include <vector>
#include <QDate>
#include <QDialog>

namespace Ui
{
class ReserveHotelPop;
}

class ReserveHotelPop : public QDialog
{
    Q_OBJECT

  public:
    explicit ReserveHotelPop(Hotel &hotel, vector<User> &allUser, QString username, QWidget *parent = nullptr);
    vector<User> *allUsers;
    ~ReserveHotelPop();

  private slots:
    void makeReserveRequest(QString username);

  private:
    Ui::ReserveHotelPop *ui;
    Hotel *h;
    User *u;
    int dayCountTemp = 0;
    vector<QDate> allDates;

};

#endif // RESERVEHOTELPOP_H
