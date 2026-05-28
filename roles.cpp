#include "roles.h"
#include <QString>
#include <QDebug>
#include <fstream>
#include <vector>

using namespace std;
User::User(){
}

QString User::getUsername(){
    return this->username;
}

QString User::getPassword(){
    return this->password;
}

bool User::getStatus(){
    return this->isEnable;
}

QString User::getFullName(){
    return this->fullName;
}

QString User::getAllRoles(){
    return this->allRoles;
}

QString User::getCurrentRole(){
    return this->currentRole;
}

QString User::getPhoneNumber(){
    return this->phoneNumber;
}

QString User::getAddress(){
    return this->address;
}

QString User::getProfilePath(){
    return this->profilePath;
}

void User::setUsername(QString username){
    this->username = username;
}

void User::setPassword(QString password){
    this->password = password;
}

void User::setStatus(bool isEnable){
    this->isEnable = isEnable;
}

void User::setFullName(QString fullName){
    this->fullName = fullName;
}

void User::setAllRoles(QString allRoles){
    this->allRoles = allRoles;
}

void User::setCurrentRole(QString role){
    this->currentRole = role;
}

void User::setPhoneNumber(QString phoneNumber){
    this->phoneNumber = phoneNumber;
}

void User::setAddress(QString address){
    this->address = address;
}

void User::setProfilePath(QString path){
    this->profilePath = path;
}

void User::updateCred(){

    if(this->username != "admin"){
        ifstream saveFile("../../credential.csv");
        vector<string> lines;

        if(saveFile.is_open()){

            string l;
            while(getline(saveFile, l))
                lines.push_back(l);
        }
        saveFile.close();

        ofstream cred("../../credential.csv");

        string status;
        if(cred.is_open()){

            if(this->getStatus())
                status = "ENABLE";
            else
                status = "DISABLE";

            for(int i = 0; i < lines.size(); i++){

                int indexUsername = lines[i].find(';');

                string usernameInFile;
                for(int j = 0; j < indexUsername; j++)
                    usernameInFile += lines[i][j];

                if(usernameInFile == this->getUsername().toStdString()){

                    cred << this->getUsername().toStdString() << ";"
                         << this->getPassword().toStdString() << ";"
                         << status << ";"
                         << this->getFullName().toStdString() << ";"
                         << this->getAllRoles().toStdString() << ";"
                         << this->getPhoneNumber().toStdString() << ";"
                         << this->getAddress().toStdString() << ";"
                         << this->getProfilePath().toStdString() << ";\n";
                }else {
                    cred << lines[i] << "\n";
                }
            }
            cred.close();
        }
    }
}

void User::deleteUser(){

    if(this->username != "admin"){
        ifstream readFile("../../credential.csv");

        vector<string> lines;
        string line;
        if(readFile.is_open()){
            while(getline(readFile, line)){

                string usernameInFile;
                for(int i = 0; i < line.find(';'); i++)
                    usernameInFile += line[i];

                if(usernameInFile == this->getUsername())
                    continue;

                lines.push_back(line);
            }
        }
        readFile.close();

        ofstream cred("../../credential.csv");

        if(cred.is_open()){
            for(int i = 0; i < lines.size(); i++){
                cred << lines[i] << "\n";
            }
        }
    }
}

void User::sendNotif(QString note, QString noteRoles){
    Notifs n;
    n.notes = note;
    n.noteRoles = noteRoles;
    this->notifications.push_back(n);
}

void User::updateNotifs(QString role){

    string fileName = "../../" + this->getUsername().toStdString() + "-" + role.toStdString() + "-notifs.csv";

    ofstream notif(fileName);
    if(notif.is_open()){
        for(int i = 0; i < this->notifications.size(); i++)
            notif << this->notifications[i].noteRoles.toStdString() << ";" << this->notifications[i].notes.toStdString() << ";\n";

        notif.close();
    }
}

void User::deleteNotifs(){
    string role;
    if(this->getCurrentRole() == "مدیر")
        role = "Admin";
    else if(this->getCurrentRole() == "کارشناس")
        role = "Expert";
    else
        role = "Client";

    string fileName = "../../" + this->getUsername().toStdString() + "-" + role + "-notifs.csv";
    ofstream notif(fileName);
    notif.close();

    this->notifications.clear();
}
