#ifndef HOTEL_H
#define HOTEL_H

#include <QString>
#include <vector>

using namespace std;

class HotelClients
{
  private:
    QString hotelName;
    QString clientUsername;
    QString clientFullName;
    QString clientPhoneNumber;
    int dayCount;
    long int finalPrice;
    // C1: daysCount, C2: date
    int (*reservedDate)[3];
    vector<QString> participates;
    int participatesCount;

  public:
    HotelClients(int c);

    QString getClientUsername();
    void setClientUsername(QString username);

    QString getClientFullName();
    void setClientFullName(QString fullName);

    QString getClientPhoneNumber();
    void setClientPhoneNumber(QString phoneNumber);

    QString getClientHotelName();
    void setClientHotelName(QString hotelName);

    int getDayCount();

    long int getFinalPrice();
    void setFinalPrice(long int price);

    int getReserveDate();
    void setReserveDate(int year, int month, int day);

    QString getParticipate(int index);
    void setParticipate(QString nationalID);

    int getParticipatesCount();
    void setParticipatesCount(int count);
};

class Hotel
{
  private:
    QString hotelName;
    QString owner;
    QString phoneNumber;
    QString address;
    QString hotelPicPath;
    bool isAccepting;
    int peopleInHotelCount;
    int reservedRoomsCount;
    int freeRoomsCount;
    int hotelId;

    // C1: start, C2: end
    int dateLimit[3][2];
    int pricePerRoom;


  public:
    Hotel();

    QString getHotelName();
    void setHotelName(QString name);

    QString getOwner();
    void setOwner(QString owner);

    QString getPhoneNumber();
    void setPhoneNumber(QString phoneNumber);

    QString getAddress();
    void setAddress(QString address);

    QString getHotelPicPath();
    void setHotelPicPath(QString path);

    int getPeopleInHotelCount();
    void setPeopleInHotelCount(int count);

    int getReservedRoomsCount();
    void setReservedRoomsCount(int count);

    int getFreeRoomsCount();
    void setFreeRoomsCount(int count);

    bool getIsAccepting();
    void setIsAccepting(bool isAccepting);

    int getAllRoomsCount();
    void setAllRoomsCount(int c);

    int getHotelId();
    void setHotelId(int id);

    int getStartDateLimit();
    void setStartDateLimit(int year, int month, int day);

    int getEndDateLimit();
    void setEndDateLimit(int year, int month, int day);

    int getPricePerRoom();
    void setPricePerRoom(int price);

    void updateFile();

    vector<HotelClients> *allHotelClients;
    vector<HotelClients> *waitRequests;
    vector<HotelClients> *rejectRequests;
};

#endif // HOTEL_H
