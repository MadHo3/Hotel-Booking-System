#include "hotel.h"
#include <fstream>
#include <QDebug>
#include <QDate>
using namespace std;

Hotel::Hotel() {

    this->setHotelName("SKU");
    this->setOwner("SKU-Owner");
    this->setPeopleInHotelCount(400);
    this->setReservedRoomsCount(0);
    this->setFreeRoomsCount(0);
    this->setAddress("");
    this->setPhoneNumber("");
    this->setIsAccepting(false);
    this->setStartDateLimit(QDate::currentDate().year(), QDate::currentDate().month(), QDate::currentDate().day());
    this->setEndDateLimit(QDate::currentDate().year(), QDate::currentDate().addMonths(1).month(), QDate::currentDate().day());
    this->setPricePerRoom(200);
    this->setHotelPicPath("../../assets/hotels-pics/hotel-default.png");

    this->allHotelClients = new vector<HotelClients>();
    this->waitRequests = new vector<HotelClients>();
    this->rejectRequests = new vector<HotelClients>();
}

void Hotel::setHotelName(QString name){
    this->hotelName = name;
}

void Hotel::setOwner(QString owner){
    this->owner = owner;
}

void Hotel::setPhoneNumber(QString phoneNumber){
    this->phoneNumber = phoneNumber;
}

void Hotel::setAddress(QString address){
    this->address = address;
}

void Hotel::setPeopleInHotelCount(int count){
    this->peopleInHotelCount = count;
}

void Hotel::setReservedRoomsCount(int count){
    this->reservedRoomsCount = count;
}

void Hotel::setFreeRoomsCount(int count){
    this->freeRoomsCount = count;
}

void Hotel::setIsAccepting(bool isAccepting){
    this->isAccepting = isAccepting;
}

void Hotel::setAllRoomsCount(int c){
    this->freeRoomsCount = c - this->reservedRoomsCount;
}

void Hotel::setHotelId(int id){
    this->hotelId = id;
}

void Hotel::setStartDateLimit(int year, int month, int day){
    this->dateLimit[0][0] = year;
    this->dateLimit[1][0] = month;
    this->dateLimit[2][0] = day;
}


void Hotel::setEndDateLimit(int year, int month, int day){
    this->dateLimit[0][1] = year;
    this->dateLimit[1][1] = month;
    this->dateLimit[2][1] = day;
}

void Hotel::setPricePerRoom(int price){
    this->pricePerRoom = price;
}

void Hotel::setHotelPicPath(QString path){
    this->hotelPicPath = path;
}

QString Hotel::getHotelName(){
    return this->hotelName;
}

QString Hotel::getOwner() {
    return this->owner;
}

QString Hotel::getPhoneNumber(){
    return this->phoneNumber;
}


QString Hotel::getAddress(){
    return this->address;
}

QString Hotel::getHotelPicPath(){
    return this->hotelPicPath;
}

int Hotel::getPeopleInHotelCount(){
    return this->peopleInHotelCount;
}

int Hotel::getReservedRoomsCount(){
    return this->reservedRoomsCount;
}

int Hotel::getFreeRoomsCount(){
    return this->freeRoomsCount;
}

bool Hotel::getIsAccepting(){
    return this->isAccepting;
}

int Hotel::getAllRoomsCount(){
    return this->freeRoomsCount + this->reservedRoomsCount;
}

int Hotel::getHotelId(){
    return this->hotelId;
}

int Hotel::getStartDateLimit(){
    int date = (this->dateLimit[0][0] * 10000) + (this->dateLimit[1][0] * 100) + (this->dateLimit[2][0]);
    return date;
}


int Hotel::getEndDateLimit(){
    int date = (this->dateLimit[0][1] * 10000) + (this->dateLimit[1][1] * 100) + (this->dateLimit[2][1]);
    return date;
}

int Hotel::getPricePerRoom(){
    return this->pricePerRoom;
}

void Hotel::updateFile(){
    ifstream saveFile("../../hotel.csv");
    vector<string> lines;

    if(saveFile.is_open()){

        string l;
        while(getline(saveFile, l))
            lines.push_back(l);
    }
    saveFile.close();

    ofstream hotel("../../hotel.csv");

    if(hotel.is_open()){

        for(int i = 0; i < lines.size(); i++){

            int indexHotelId = lines[i].find(';');

            string hotelId;
            for(int j = 0; j < indexHotelId; j++)
                hotelId += lines[i][j];

            if(stoi(hotelId) == this->getHotelId()){
                string status;
                if(this->getIsAccepting())
                    status = "ENABLE";
                else
                    status = "DISABLE";

                hotel << this->getHotelId() << ";"
                     << status << ";"
                     << this->getHotelName().toStdString() << ";"
                     << this->getOwner().toStdString() << ";"
                     << this->getPeopleInHotelCount() << ";"
                     << this->getReservedRoomsCount() << ";"
                     << this->getFreeRoomsCount() << ";"
                     << this->getAddress().toStdString() << ";"
                     << this->getPhoneNumber().toStdString() << ";"
                     << this->getStartDateLimit() << ";"
                     << this->getEndDateLimit() << ";"
                     << this->getPricePerRoom() << ";"
                     << this->getHotelPicPath().toStdString() << ";\n";
            } else
                hotel << lines[i] << "\n";
        }
        hotel.close();
    }
}



HotelClients::HotelClients(int c){
    this->dayCount = c;
    this->reservedDate = new int[this->dayCount][3];
}

QString HotelClients::getClientUsername(){
    return this->clientUsername;
}

QString HotelClients::getClientFullName(){
    return this->clientFullName;
}

QString HotelClients::getClientPhoneNumber(){
    return this->clientPhoneNumber;
}

QString HotelClients::getClientHotelName(){
    return this->hotelName;
}

int HotelClients::getDayCount(){
    return this->dayCount;
}

long int HotelClients::getFinalPrice(){
    return this->finalPrice;
}

int HotelClients::getReserveDate(){
    int date = (this->reservedDate[0][0] * 10000) + (this->reservedDate[0][1] * 100) + (this->reservedDate[0][2]);
    return date;
}

int HotelClients::getParticipatesCount(){
    return this->participatesCount;
}

QString HotelClients::getParticipate(int index){
    return this->participates[index];
}

void HotelClients::setClientUsername(QString username){
    this->clientUsername = username;
}

void HotelClients::setFinalPrice(long int price){
    this->finalPrice = price;
}

void HotelClients::setReserveDate(int year, int month, int day){
    this->reservedDate[0][0] = year;
    this->reservedDate[0][1] = month;
    this->reservedDate[0][2] = day;
}

void HotelClients::setParticipate(QString nationalID){
    this->participates.push_back(nationalID);
}

void HotelClients::setParticipatesCount(int count){
    this->participatesCount = count;
}

void HotelClients::setClientFullName(QString fullName){
    this->clientFullName = fullName;
}

void HotelClients::setClientPhoneNumber(QString phoneNumber){
    this->clientPhoneNumber = phoneNumber;
}

void HotelClients::setClientHotelName(QString hotelName){
    this->hotelName = hotelName;
}
