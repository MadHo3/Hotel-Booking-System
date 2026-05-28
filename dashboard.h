#ifndef DASHBOARD_H
#define DASHBOARD_H
#include "hotel.h"
#include "roles.h"
#include <QPixmap>
#include <QMainWindow>
#include <vector>

using namespace std;
namespace Ui
{
class Dashboard;
}

class Dashboard : public QMainWindow
{
    Q_OBJECT

  private slots:
    void changeRole();
    void logout();
    void updateInfo();
    void changeStatusInComboBox();
    void createHotel();
    void deleteHotel();

  private:
    Ui::Dashboard *ui;
    User *user;
    void makeCustomMenuByRole();
    vector<User> allUsers;
    vector<Hotel> allHotels;
    void makePages();
    void updateNotifBtn();

    int userProfileInfoIndex;
    int usersManagerPageIndex;
    int hotelManagerPageIndex;
    int reserveHotelPageIndex;
    int reserveRequestManagerIndex;
    int acceptedRequestIndex;
    int rejectedRequestIndex;

  public:
    explicit Dashboard(QString username, QWidget *parent = nullptr);
    void findRole(QString username);
    int findIdByUsername(QString username);
    ~Dashboard();
    void extractUsersData();
    void extractHotelsData();
    void extractRequests(QString fileName = "ALL");
    static void sendNotification(QString note, QString noteRole, User reciver);
    static QPixmap makeRoundPixmap(QPixmap source, int size, QString type);
    void extractNotifs();
};

#endif // DASHBOARD_H
