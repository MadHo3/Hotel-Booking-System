#ifndef ROLES_H
#define ROLES_H
#include <QString>
#include <vector>

using namespace std;

struct Notifs{
    QString notes;
    // A: admin, E: expert, C: client
    QString noteRoles;
};

class User
{
  private:
    QString username;
    QString password;
    bool isEnable;
    QString fullName;
    QString phoneNumber;
    QString address;
    QString allRoles;
    QString currentRole;
    QString profilePath;

  public:
    User();
    QString getUsername();
    void setUsername(QString username);

    QString getPassword();
    void setPassword(QString password);

    bool getStatus();
    void setStatus(bool isEnable);

    QString getFullName();
    void setFullName(QString fullName);

    QString getAllRoles();
    void setAllRoles(QString allRoles);

    QString getCurrentRole();
    void setCurrentRole(QString role);

    QString getPhoneNumber();
    void setPhoneNumber(QString phoneNumber);

    QString getAddress();
    void setAddress(QString address);

    QString getProfilePath();
    void setProfilePath(QString path);

    void updateCred();
    void deleteUser();

    vector<Notifs> notifications;
    void sendNotif(QString note, QString noteRoles);
    void updateNotifs(QString role);
    void deleteNotifs();

    bool isAdmin = false;
    bool isExpert = false;
    bool isClient = false;

};

#endif // ROLES_H
