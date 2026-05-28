#include "dashboard.h"
#include "ui_dashboard.h"
#include <QMenu>
#include <QDebug>
#include <QMessageBox>
#include <QHBoxLayout>
#include <QPixmap>
#include <QPainter>
#include <QBitmap>
#include <QPainterPath>
#include <QFileDialog>
#include <fstream>
#include "roles.h"
#include "entry.h"
#include "hotel.h"
#include "edituserspop.h"
#include "edithotelspop.h"
#include "reservehotelpop.h"
#include "reserverequestdetail.h"
#include "notificationspop.h"


using namespace std;

Dashboard::Dashboard(QString username, QWidget *parent) : QMainWindow(parent), ui(new Ui::Dashboard)
{
    ui->setupUi(this);

    this->userProfileInfoIndex = ui->stackedWidget->indexOf(ui->profileInfo_Page);
    this->usersManagerPageIndex = ui->stackedWidget->indexOf(ui->userManager_Page);
    this->hotelManagerPageIndex = ui->stackedWidget->indexOf(ui->hotelManager_Page);
    this->reserveHotelPageIndex = ui->stackedWidget->indexOf(ui->reserveHotel_Page);
    this->reserveRequestManagerIndex = ui->stackedWidget->indexOf(ui->requestManager_Page);
    this->acceptedRequestIndex = ui->stackedWidget->indexOf(ui->acceptedRequest_Page);
    this->rejectedRequestIndex = ui->stackedWidget->indexOf(ui->rejectedRequest_Page);

    ui->todayDate->setDate(QDate::currentDate());

    this->extractUsersData();
    this->extractHotelsData();
    this->extractRequests();

    this->findRole(username);

    if (user->isAdmin)
        ui->roleMenu->addItem("مدیر");

    if (user->isExpert)
        ui->roleMenu->addItem("کارشناس");

    if(user->isClient)
        ui->roleMenu->addItem("متقاضی");

    if(user->getUsername() == "admin")
        ui->updateInfoBtn->setEnabled(false);

    user->setCurrentRole(ui->roleMenu->currentText());
    this->makeCustomMenuByRole();
    this->makePages();

    this->extractNotifs();

    this->updateNotifBtn();

    QPixmap pic(user->getProfilePath());
    QPixmap roundedPic = makeRoundPixmap(pic, 100, "C");
    ui->profilePic->setPixmap(roundedPic);
    ui->profilePic->setStyleSheet("background-color: transparent;");

    connect(ui->notificationBtn, &QPushButton::clicked, this, [this](){
        NotificationsPop *n = new NotificationsPop(*user);
        n->exec();
        this->extractNotifs();

        bool isNotifExistAgain = false;
        QString a;
        if(user->getCurrentRole() == "مدیر")
            a = "A";
        else if(user->getCurrentRole() == "کارشناس")
            a = "E";
        else
            a = "C";

        for(int i = 0; i < user->notifications.size(); i++)
            if(user->notifications[i].noteRoles == a){
                isNotifExistAgain = true;
                break;
            }

        if(!isNotifExistAgain){
            ui->notificationBtn->setEnabled(false);
            ui->notificationBtn->setText("اعلانی ندارید");
            ui->notificationBtn->setStyleSheet("background-color: rgb(36, 36, 36);");
        }
    });


    // set name in header
    ui->fullNameInHeader->setText(user->getFullName());

    connect(ui->listWidget, &QListWidget::currentItemChanged, this, [this](QListWidgetItem *current, QListWidgetItem *){
        if(current){
            int pageIndex = current->data(Qt::UserRole).toInt();
            ui->stackedWidget->setCurrentIndex(pageIndex);
        }
    });
    connect(ui->roleMenu, &QComboBox::currentIndexChanged, this, &Dashboard::changeRole);
    connect(ui->logoutBtn, &QPushButton::clicked, this, &Dashboard::logout);
    connect(ui->updateInfoBtn, &QPushButton::clicked, this, &Dashboard::updateInfo);
    connect(ui->createHotelBtn, &QPushButton::clicked, this, &Dashboard::createHotel);
    connect(ui->deleteHotelBtn, &QPushButton::clicked, this, &Dashboard::deleteHotel);
    connect(ui->uploadUserPic, &QPushButton::clicked, this, [this](){
        QString fileName = QFileDialog::getOpenFileName(this, "انتخاب عکس", "", "Images (*.png *.jpg *.jpeg)");

        if(!fileName.isEmpty()) {
            QPixmap avatar(fileName);
            if(!avatar.isNull()) {
                QString savePath = "../../assets/profiles/" + user->getUsername() + ".png";
                avatar.save(savePath, "PNG");
                user->setProfilePath(savePath);
                user->updateCred();
                ui->profilePicInfo->setPixmap(makeRoundPixmap(avatar, 100, "C"));
            }
        }
    });
    connect(ui->deleteUserPic, &QPushButton::clicked, this, [this](){
        user->setProfilePath("../../assets/profiles/profile-default.png");
        user->updateCred();
        QPixmap pic(user->getProfilePath());

        QPixmap roundedPic = makeRoundPixmap(pic, 100, "C");
        ui->profilePic->setPixmap(roundedPic);
        ui->profilePic->setStyleSheet("background-color: transparent;");
        ui->profilePicInfo->setPixmap(roundedPic);
    });
}

Dashboard::~Dashboard() {
    delete ui;
    delete user;
}

QPixmap Dashboard::makeRoundPixmap(QPixmap source, int size, QString type)
{
    if(source.isNull()){
        if(type == "C")
            source = QPixmap("../../assets/profiles/profile-default.png");
        else if(type == "R")
            source = QPixmap("../../assets/hotels-pics/hotel-default.png");
    }


    QPixmap pixmap = source.scaled(size, size, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    QPixmap rounded(size, size);
    rounded.fill(Qt::transparent);

    QPainter painter(&rounded);
    painter.setRenderHint(QPainter::Antialiasing);

    QPainterPath path;
    if(type == "C")
        path.addEllipse(0, 0, size, size);
    else if(type == "R")
        path.addRect(0, 0, size, size);

    painter.setClipPath(path);
    painter.drawPixmap(0, 0, pixmap);

    return rounded;
}

void Dashboard::updateNotifBtn(){
    bool isNotifExist = false;
    QString r;
    if(user->getCurrentRole() == "مدیر")
        r = "A";
    else if(user->getCurrentRole() == "کارشناس")
        r = "E";
    else
        r = "C";

    for(int i = 0; i < user->notifications.size(); i++)
        if(user->notifications[i].noteRoles == r && (!user->notifications[i].notes.isEmpty())){
            isNotifExist = true;
            break;
        }

    if(isNotifExist){
        ui->notificationBtn->setEnabled(true);
        ui->notificationBtn->setText("اعلان جدید");
        ui->notificationBtn->setStyleSheet("background-color: gold; color: black;");
    }else {
        ui->notificationBtn->setEnabled(false);
        ui->notificationBtn->setText("اعلانی ندارید");
        ui->notificationBtn->setStyleSheet("background-color: rgb(36, 36, 36); color: white;");
    }
}


void Dashboard::extractUsersData(){
    this->allUsers.clear();
    vector<string> fileName = {"main-admin-cred", "credential"};
    for(string &f : fileName){
        ifstream cred("../../" + f + ".csv");

        if (cred.is_open()){
            string line;
            while(getline(cred, line)){
                User u;

                       // extract info from line
                int indexUsername = line.find(';');
                int indexPassword = line.find(';', indexUsername+1);
                int indexStatus = line.find(';', indexPassword+1);
                int indexFullName = line.find(';', indexStatus+1);
                int indexRoles = line.find(';', indexFullName+1);
                int indexPhoneNumber = line.find(';', indexRoles+1);
                int indexAddress = line.find(';', indexPhoneNumber+1);
                int indexProfilePath = line.find(';', indexAddress+1);

                string username, password, status, fullName, Roles, phoneNumber, address, profilePath;

                for (int i = 0; i < indexUsername; i++)
                    username += line[i];

                for (int i = indexUsername + 1; i < indexPassword; i++)
                    password += line[i];

                for (int i = indexPassword + 1; i < indexStatus; i++)
                    status += line[i];

                for (int i = indexStatus + 1; i < indexFullName; i++)
                    fullName += line[i];

                for (int i = indexFullName + 1; i < indexRoles; i++)
                    Roles += line[i];

                for (int i = indexRoles + 1; i < indexPhoneNumber; i++)
                    phoneNumber += line[i];

                for (int i = indexPhoneNumber + 1; i < indexAddress; i++)
                    address += line[i];

                for (int i = indexAddress + 1; i < indexProfilePath; i++)
                    profilePath += line[i];

                u.setUsername(QString::fromStdString(username));
                u.setPassword(QString::fromStdString(password));
                if (status == "ENABLE")
                    u.setStatus(true);
                else
                    u.setStatus(false);
                u.setFullName(QString::fromStdString(fullName));
                u.setAllRoles(QString::fromStdString(Roles));
                u.setPhoneNumber(QString::fromStdString(phoneNumber));
                u.setAddress(QString::fromStdString(address));
                u.setProfilePath(QString::fromStdString(profilePath));

                if(Roles.find('A') != string::npos)
                    u.isAdmin = true;

                if(Roles.find('E') != string::npos)
                    u.isExpert = true;

                if(Roles.find('C') != string::npos)
                    u.isClient = true;

                this->allUsers.push_back(u);

            }

        }
        cred.close();
    }
}

int Dashboard::findIdByUsername(QString username){
    for(int i = 0; i < allUsers.size(); i++)
        if(allUsers[i].getUsername() == username)
            return i;
    return -1;
}

void Dashboard::logout(){

    Entry *newEntry = new Entry();
    newEntry->show();

    this->close();
}

void Dashboard::findRole(QString username){

    int index = this->findIdByUsername(username);
    string s = allUsers[index].getAllRoles().toStdString();

    user = new User();
    user->setUsername(allUsers[index].getUsername());
    user->setPassword(allUsers[index].getPassword());
    user->setStatus(allUsers[index].getStatus());
    user->setFullName(allUsers[index].getFullName());
    user->setAllRoles(allUsers[index].getAllRoles());
    user->setPhoneNumber(allUsers[index].getPhoneNumber());
    user->setAddress(allUsers[index].getAddress());
    user->setProfilePath(allUsers[index].getProfilePath());

    if(s.find('A') != string::npos)
        user->isAdmin = true;

    if(s.find('E') != string::npos)
        user->isExpert = true;

    if(s.find('C') != string::npos)
        user->isClient = true;
}

void Dashboard::changeRole(){
    QString userRole = ui->roleMenu->currentText();
    QString message = " شما اکنون " + userRole + " هستید !!!";
    QMessageBox::information(this, "Role changed", message);

    QString username = user->getUsername();
    QString password = user->getPassword();
    QString fullName = user->getFullName();
    bool status = user->getStatus();
    QString allRoles = user->getAllRoles();
    QString address = user->getAddress();
    QString phoneNumber = user->getPhoneNumber();

    ui->stackedWidget->setCurrentIndex(0);

    user->setUsername(username);
    user->setPassword(password);
    user->setStatus(status);
    user->setFullName(fullName);
    user->setAllRoles(allRoles);
    user->setAddress(address);
    user->setPhoneNumber(phoneNumber);

    user->setCurrentRole(userRole);
    this->makeCustomMenuByRole();
    this->extractNotifs();
    this->updateNotifBtn();
    this->makePages();

}

void Dashboard::makeCustomMenuByRole(){
    ui->listWidget->clear();

    ui->listWidget->addItem("اطلاعات کاربری");

    if(user->getCurrentRole() == "مدیر"){

        QListWidgetItem *itemUsersManager = new QListWidgetItem("مدیریت کاربران");
        itemUsersManager->setData(Qt::UserRole, usersManagerPageIndex);
        ui->listWidget->addItem(itemUsersManager);

        QListWidgetItem *itemHotelsManager = new QListWidgetItem("مدیریت مهمانسرا");
        itemHotelsManager->setData(Qt::UserRole, hotelManagerPageIndex);
        ui->listWidget->addItem(itemHotelsManager);

    }else if(user->getCurrentRole() == "متقاضی"){

    QListWidgetItem *itemReserveHotels = new QListWidgetItem("مهمانسراها");
    itemReserveHotels->setData(Qt::UserRole, reserveHotelPageIndex);
    ui->listWidget->addItem(itemReserveHotels);

    }

    if(user->getCurrentRole() == "کارشناس" || user->getCurrentRole() == "مدیر" || user->getCurrentRole() == "متقاضی"){

        QListWidgetItem *itemReserveRequestManager = new QListWidgetItem("درخواست های جاری");
        itemReserveRequestManager->setData(Qt::UserRole, reserveRequestManagerIndex);
        ui->listWidget->addItem(itemReserveRequestManager);

        QListWidgetItem *itemAcceptedRequest = new QListWidgetItem("درخواست های تایید شده");
        itemAcceptedRequest ->setData(Qt::UserRole, acceptedRequestIndex);
        ui->listWidget->addItem(itemAcceptedRequest);

        QListWidgetItem *itemRejectedRequest = new QListWidgetItem("درخواست های رد شده");
        itemRejectedRequest ->setData(Qt::UserRole, rejectedRequestIndex);
        ui->listWidget->addItem(itemRejectedRequest);

    }
}

void Dashboard::updateInfo(){

    bool semiColonInText = (ui->password1Info->text().toStdString().find(';') != string::npos) || (ui->addressInfo->text().toStdString().find(';') != string::npos) || (ui->fullNameInfo->text().toStdString().find(';') != string::npos) || (ui->phoneNumberInfo->text().toStdString().find(';') != string::npos);
    if(ui->password1Info->text() == ui->password2Info->text() && !semiColonInText){

        int index = findIdByUsername(user->getUsername());
        user->setFullName(ui->fullNameInfo->text());
        user->setUsername(ui->usernameInfo->text());
        user->setPassword(ui->password1Info->text());
        user->setPhoneNumber(ui->phoneNumberInfo->text());
        user->setAddress(ui->addressInfo->text());

        allUsers[index].setFullName(user->getFullName());
        allUsers[index].setUsername(user->getUsername());
        allUsers[index].setPassword(user->getPassword());
        allUsers[index].setPhoneNumber(user->getPhoneNumber());
        allUsers[index].setAddress(user->getAddress());

        // Update TopLayer
        ui->fullNameInHeader->setText(user->getFullName());
        // Update ProfilePic in info page
        ui->profilePic->setPixmap(makeRoundPixmap(user->getProfilePath(), 100, "C"));

        user->updateCred();

        QMessageBox::information(this, "Fine fileds", "اطلاعات با موفقیت ثبت شد.");

    }else if(semiColonInText)
        QMessageBox::warning(this, "Semicolon error", "در ورودی های وارد شده نباید از ';' استفاده کنید.");
    else
        QMessageBox::warning(this, "Password match", "پسورد با تکرار آن همخوانی ندارد.");
}

void Dashboard::makePages(){

    // UserInfo Page
    ui->usernameInfo->setText(user->getUsername());
    ui->fullNameInfo->setText(user->getFullName());
    ui->password1Info->setText(user->getPassword());
    ui->password2Info->setText(user->getPassword());
    ui->phoneNumberInfo->setText(user->getPhoneNumber());
    ui->addressInfo->setText(user->getAddress());

    QPixmap pic(user->getProfilePath());
    QPixmap roundedPic = makeRoundPixmap(pic, 100, "C");
    ui->profilePicInfo->setPixmap(roundedPic);
    ui->profilePicInfo->setStyleSheet("background-color: transparent;");


    if(user->getCurrentRole() == "مدیر"){

        // Users Manager
        ui->usersTable->setRowCount(allUsers.size() - 1);

        int row = 0;
        for(User u : allUsers){
            if(u.getUsername() == user->getUsername())
                continue;
            QTableWidgetItem *itemUsername = new QTableWidgetItem(u.getUsername());
            ui->usersTable->setItem(row, 0, itemUsername);

            QTableWidgetItem *itemFullName = new QTableWidgetItem(u.getFullName());
            itemFullName->setToolTip(u.getFullName());
            ui->usersTable->setItem(row, 1, itemFullName);

            QComboBox *role = new QComboBox();
            if(u.isAdmin)
                role->addItem("مدیر");
            if(u.isExpert)
                role->addItem("کارشناس");
            if(u.isClient)
                role->addItem("متقاضی");
            ui->usersTable->setCellWidget(row, 2, role);

            QComboBox *status = new QComboBox();
            status->addItem("تایید نشده");
            status->addItem("تایید شده");
            if(u.getStatus())
                status->setCurrentIndex(1);
            ui->usersTable->setCellWidget(row, 3, status);

            QPushButton *editUsersBtn = new QPushButton();
            editUsersBtn->setText("ویرایش");
            editUsersBtn->setCursor(QCursor(Qt::OpenHandCursor));
            ui->usersTable->setCellWidget(row, 4, editUsersBtn);

            row++;

            connect(status, &QComboBox::currentIndexChanged, this, &Dashboard::changeStatusInComboBox);
            connect(editUsersBtn, &QPushButton::clicked, this, [this, row](){
                EditUsersInfo *pop = new EditUsersInfo(allUsers[row]);
                pop->exec();
                this->extractUsersData();
                this->makePages();
            });
        }

        // Hotel Manager
        ui->hotelTable->setRowCount(allHotels.size());
        ui->hotelTable->setColumnWidth(0, 150);

        for(int i = 0; i < allHotels.size(); i++){

            QTableWidgetItem *itemHotelId = new QTableWidgetItem(QString::number(allHotels[i].getHotelId()));
            ui->hotelTable->setItem(i, 0, itemHotelId);

            QTableWidgetItem *itemHotelName = new QTableWidgetItem(allHotels[i].getHotelName());
            ui->hotelTable->setItem(i, 1, itemHotelName);

            QPushButton *editHotelsBtn = new QPushButton();
            editHotelsBtn->setText("ویرایش");
            editHotelsBtn->setCursor(QCursor(Qt::OpenHandCursor));

            QWidget *container = new QWidget();
            QHBoxLayout *layout = new QHBoxLayout(container);
            layout->addWidget(editHotelsBtn);
            // layout->setAlignment(Qt::AlignCenter);
            ui->hotelTable->setCellWidget(i, 2, container);

            connect(editHotelsBtn, &QPushButton::clicked, this, [this, i](){

                EditHotelsInfo *pop = new EditHotelsInfo(allHotels[i]);
                pop->exec();

                this->extractHotelsData();
                this->extractRequests();
                this->makePages();

            });
        }

    }else if(user->getCurrentRole() == "متقاضی"){

        ui->reserveHotelTable->setRowCount(allHotels.size());

        // Hotel name
        ui->reserveHotelTable->setColumnWidth(0, 275);
        // Free rooms
        ui->reserveHotelTable->setColumnWidth(1, 100);
        // Date limit
        ui->reserveHotelTable->setColumnWidth(2, 275);
        // Reserve btn
        ui->reserveHotelTable->setColumnWidth(3, 100);

        for(int i = 0; i < allHotels.size(); i++){

            QTableWidgetItem *itemHotelName = new QTableWidgetItem(allHotels[i].getHotelName());
            ui->reserveHotelTable->setItem(i, 0, itemHotelName);

            QTableWidgetItem *itemFreeRoomsCount = new QTableWidgetItem(QString::number(allHotels[i].getFreeRoomsCount()));
            ui->reserveHotelTable->setItem(i, 1, itemFreeRoomsCount);

            QDate startDate = QDate::fromString(QString::number(allHotels[i].getStartDateLimit()), "yyyyMMdd");
            QDate endDate = QDate::fromString(QString::number(allHotels[i].getEndDateLimit()), "yyyyMMdd");
            QString dateRangeText = startDate.toString("yyyy/MM/dd") + " - " + endDate.toString("yyyy/MM/dd");
            QTableWidgetItem *itemDateLimit = new QTableWidgetItem(dateRangeText);
            ui->reserveHotelTable->setItem(i, 2, itemDateLimit);


            QPushButton *reserveBtn = new QPushButton();
            reserveBtn->setText("رزرو");
            reserveBtn->setCursor(QCursor(Qt::OpenHandCursor));

            // Check if user already make reserve request
            bool isUserAlreadyHaveReserveRequest = false;
            for(int j = 0; j < allHotels[i].waitRequests->size(); j++)
                if((*allHotels[i].waitRequests)[j].getClientUsername() == user->getUsername()){
                    isUserAlreadyHaveReserveRequest = true;
                    break;
                }

            if(allHotels[i].getIsAccepting() == false || (allHotels[i].getFreeRoomsCount() == 0) || (startDate > QDate::currentDate() || QDate::currentDate() > endDate) || isUserAlreadyHaveReserveRequest)
                reserveBtn->setStyleSheet("background-color: rgb(101, 0, 2); text-align: center;");
            else
                reserveBtn->setStyleSheet("background-color: green; text-align: center;");

            reserveBtn->setCursor(QCursor(Qt::OpenHandCursor));
            ui->reserveHotelTable->setCellWidget(i, 3, reserveBtn);

            connect(reserveBtn, &QPushButton::clicked, this, [this, i, startDate, endDate, isUserAlreadyHaveReserveRequest](){
                if((allHotels[i].getIsAccepting() == false)){
                    QMessageBox::warning(this, "Hotel accept", "در حال حاضر پذیرش مهمانسرا بسته شده است.");
                }else if(allHotels[i].getFreeRoomsCount() == 0)
                    QMessageBox::warning(this, "Hotel free rooms", "اتاق های مهمانسرا پر شده است.");
                else if(startDate > QDate::currentDate() || QDate::currentDate() > endDate)
                    QMessageBox::warning(this, "Hotel date limit", "مهلت ثبت درخواست به پایان رسیده است یا هنوز شروع نشده است.");
                else if(isUserAlreadyHaveReserveRequest)
                    QMessageBox::warning(this, "User already have reserve request", "شما قبلا درخواست داده اید.");
                else{
                    ReserveHotelPop *r = new ReserveHotelPop(allHotels[i], allUsers, user->getUsername());
                    r->exec();
                    this->extractRequests("waitroom");
                    this->makePages();
                }
            });
        }
    }

    // Request Manager
    int rowCount = 0;
    for(int i = 0; i < allHotels.size(); i++)
        if(user->getCurrentRole() == "متقاضی"){
            for(int j = 0; j < allHotels[i].waitRequests->size(); j++)
                if((*allHotels[i].waitRequests)[j].getClientUsername() == user->getUsername())
                    rowCount++;
        }else
            rowCount += allHotels[i].waitRequests->size();

    ui->requestManagerTable->setRowCount(rowCount);

    ui->requestManagerTable->setColumnWidth(0, 175);
    ui->requestManagerTable->setColumnWidth(1, 100);
    ui->requestManagerTable->setColumnWidth(2, 275);
    ui->requestManagerTable->setColumnWidth(3, 200);


    int row = 0;
    for(int i = 0; i < allHotels.size(); i++)
        for(int j = 0; j < allHotels[i].waitRequests->size(); j++){
            if(user->getCurrentRole() == "متقاضی")
                if(user->getUsername() != (*allHotels[i].waitRequests)[j].getClientUsername())
                    continue;

            QTableWidgetItem *hotelName = new QTableWidgetItem(allHotels[i].getHotelName());
            ui->requestManagerTable->setItem(row, 0, hotelName);

            QTableWidgetItem *username = new QTableWidgetItem((*allHotels[i].waitRequests)[j].getClientUsername());
            ui->requestManagerTable->setItem(row, 1, username);

            QDate s_d = QDate::fromString(QString::number((*allHotels[i].waitRequests)[j].getReserveDate()), "yyyyMMdd");
            QDate e_d = s_d.addDays((*allHotels[i].waitRequests)[j].getDayCount()-1);

            QTableWidgetItem *date = new QTableWidgetItem(s_d.toString("yyyy/MM/dd") + "-" + e_d.toString("yyyy/MM/dd"));
            ui->requestManagerTable->setItem(row, 2, date);

            QWidget *btnWidget = new QWidget();
            QHBoxLayout *layout = new QHBoxLayout(btnWidget);
            layout->setContentsMargins(0, 0, 0, 0);
            layout->setSpacing(5);

            if(user->getCurrentRole() != "متقاضی"){
                QPushButton *accept = new QPushButton("تایید");
                QPushButton *reject = new QPushButton("رد");

                connect(accept, &QPushButton::clicked, this, [this, i, j](){
                    if(allHotels[i].getFreeRoomsCount() > 0){

                        HotelClients c = (*allHotels[i].waitRequests)[j];

                        vector<string> linesAccept;
                        vector<string> lines;
                        ifstream waitReq("../../request-waitroom.csv");
                        if(waitReq.is_open()){

                            string line;
                            while(getline(waitReq, line)){

                                int indexId = line.find(';');
                                int indexHotelName = line.find(';', indexId + 1);
                                string username;
                                for(int k = indexHotelName + 1; k < line.find(';', indexHotelName + 1); k++)
                                    username += line[k];

                                if(c.getClientUsername() != username)
                                    lines.push_back(line);
                                else
                                    linesAccept.push_back(line);
                            }
                        }


                        ofstream acceptReq("../../request-acceptedroom.csv", ios::app);
                        if(acceptReq.is_open()){

                            for(int i = 0; i < linesAccept.size(); i++)
                                acceptReq << linesAccept[i] << "\n";
                            acceptReq.close();
                        }

                        ofstream waitRequest("../../request-waitroom.csv", ios::trunc);
                        if(waitRequest.is_open())
                            for(int k = 0; k < lines.size(); k++)
                                waitRequest << lines[k] << "\n";
                        waitRequest.close();

                        allHotels[i].allHotelClients->push_back(c);
                        allHotels[i].waitRequests->erase(allHotels[i].waitRequests->begin() + j);

                        allHotels[i].setFreeRoomsCount(allHotels[i].getFreeRoomsCount() - 1);
                        allHotels[i].updateFile();

                        for(int z = 0; z < allUsers.size(); z++)
                            if(c.getClientUsername() == allUsers[z].getUsername()){
                                QString note = "درخواست رزرو مهمانسرای - " + allHotels[i].getHotelName() + " - تایید شد.";
                                this->sendNotification(note, "C", allUsers[z]);
                                break;
                            }

                        this->extractRequests("waitroom");
                        this->makePages();
                    }else
                        QMessageBox::warning(this, "Free room count", "ظرفیت مهمانسرا تکمیل شده است.");
                });

                connect(reject, &QPushButton::clicked, this, [this, i, j](){
                    HotelClients c = (*allHotels[i].waitRequests)[j];

                    vector<string> linesReject;
                    vector<string> lines;
                    ifstream waitReq("../../request-waitroom.csv");
                    if(waitReq.is_open()){

                        string line;
                        while(getline(waitReq, line)){

                            int indexId = line.find(';');
                            int indexHotelName = line.find(';', indexId + 1);
                            string username;
                            for(int k = indexHotelName + 1; k < line.find(';', indexHotelName + 1); k++)
                                username += line[k];

                            if(c.getClientUsername() != username)
                                lines.push_back(line);
                            else
                                linesReject.push_back(line);
                        }
                    }


                    ofstream rejReq("../../request-rejectedroom.csv", ios::app);
                    if(rejReq.is_open()){

                        for(int i = 0; i < linesReject.size(); i++)
                            rejReq << linesReject[i] << "\n";
                        rejReq.close();
                    }

                    ofstream waitRequest("../../request-waitroom.csv", ios::trunc);
                    if(waitRequest.is_open())
                        for(int k = 0; k < lines.size(); k++)
                            waitRequest << lines[k] << "\n";
                    waitRequest.close();

                    allHotels[i].rejectRequests->push_back(c);
                    allHotels[i].waitRequests->erase(allHotels[i].waitRequests->begin() + j);

                    for(int z = 0; z < allUsers.size(); z++)
                        if((*allHotels[i].rejectRequests)[j].getClientUsername() == allUsers[z].getUsername()){
                            QString note = "درخواست رزرو مهمانسرای - " + allHotels[i].getHotelName() + " - رد شد.";
                            this->sendNotification(note, "C", allUsers[z]);
                            break;
                        }

                    this->extractRequests("waitroom");
                    this->makePages();

                });

                accept->setCursor(Qt::OpenHandCursor);
                reject->setCursor(Qt::OpenHandCursor);

                accept->setStyleSheet("background-color: rgb(21, 89, 0); text-align: center;");
                reject->setStyleSheet("background-color: rgb(101, 0, 2); text-align: center;");


                layout->addWidget(accept);
                layout->addWidget(reject);

            }

            QPushButton *detail = new QPushButton("جزییات");

            connect(detail, &QPushButton::clicked, this, [this, i, j](){
                ReserveRequestDetail *p = new ReserveRequestDetail(allHotels[i], (*allHotels[i].waitRequests)[j], "wait");
                p->exec();
            });

            detail->setCursor(Qt::OpenHandCursor);

            layout->addWidget(detail);

            ui->requestManagerTable->setCellWidget(row  , 3, btnWidget);

            row++;
        }

    // Accepted Requests
    int rowCount_ac = 0;
    for(int i = 0; i < allHotels.size(); i++)
        if(user->getCurrentRole() == "متقاضی"){
            for(int j = 0; j < allHotels[i].allHotelClients->size(); j++)
                if((*allHotels[i].allHotelClients)[j].getClientUsername() == user->getUsername())
                    rowCount_ac++;
        }else
            rowCount_ac += allHotels[i].allHotelClients->size();

    ui->acceptedRequestTable->setRowCount(rowCount_ac);

    ui->acceptedRequestTable->setColumnWidth(0, 175);
    ui->acceptedRequestTable->setColumnWidth(1, 100);
    ui->acceptedRequestTable->setColumnWidth(2, 275);
    ui->acceptedRequestTable->setColumnWidth(3, 200);


    int row_ac = 0;
    for(int i = 0; i < allHotels.size(); i++)
        for(int j = 0; j < allHotels[i].allHotelClients->size(); j++){
            if(user->getCurrentRole() == "متقاضی")
                if(user->getUsername() != (*allHotels[i].allHotelClients)[j].getClientUsername())
                    continue;


            QTableWidgetItem *hotelName = new QTableWidgetItem(allHotels[i].getHotelName());
            ui->acceptedRequestTable->setItem(row_ac, 0, hotelName);

            QTableWidgetItem *username = new QTableWidgetItem((*allHotels[i].allHotelClients)[j].getClientUsername());
            ui->acceptedRequestTable->setItem(row_ac, 1, username);

            QDate s_d = QDate::fromString(QString::number((*allHotels[i].allHotelClients)[j].getReserveDate()), "yyyyMMdd");
            QDate e_d = s_d.addDays((*allHotels[i].allHotelClients)[j].getDayCount()-1);

            QTableWidgetItem *date = new QTableWidgetItem(s_d.toString("yyyy/MM/dd") + "-" + e_d.toString("yyyy/MM/dd"));
            ui->acceptedRequestTable->setItem(row_ac, 2, date);

            QWidget *btnWidget = new QWidget();
            QHBoxLayout *layout = new QHBoxLayout(btnWidget);
            layout->setContentsMargins(0, 0, 0, 0);
            layout->setSpacing(5);

            QPushButton *detail = new QPushButton("جزییات");

            connect(detail, &QPushButton::clicked, this, [this, i, j](){
                ReserveRequestDetail *p = new ReserveRequestDetail(allHotels[i], (*allHotels[i].allHotelClients)[j], "accept");
                p->exec();
            });

            detail->setCursor(Qt::OpenHandCursor);

            layout->addWidget(detail);

            ui->acceptedRequestTable->setCellWidget(row_ac  , 3, btnWidget);

            row_ac++;
        }

    // Rejected Requests
    int rowCount_rej = 0;
    for(int i = 0; i < allHotels.size(); i++)
        if(user->getCurrentRole() == "متقاضی"){
            for(int j = 0; j < allHotels[i].rejectRequests->size(); j++)
                if((*allHotels[i].rejectRequests)[j].getClientUsername() == user->getUsername())
                    rowCount_rej++;
        }else
            rowCount_rej += allHotels[i].rejectRequests->size();

    ui->rejectedRequestTable->setRowCount(rowCount_rej);

    ui->rejectedRequestTable->setColumnWidth(0, 175);
    ui->rejectedRequestTable->setColumnWidth(1, 100);
    ui->rejectedRequestTable->setColumnWidth(2, 275);
    ui->rejectedRequestTable->setColumnWidth(3, 200);


    int row_rej = 0;
    for(int i = 0; i < allHotels.size(); i++)
        for(int j = 0; j < allHotels[i].rejectRequests->size(); j++){
            if(user->getCurrentRole() == "متقاضی")
                if(user->getUsername() != (*allHotels[i].rejectRequests)[j].getClientUsername())
                    continue;

            QTableWidgetItem *hotelName = new QTableWidgetItem(allHotels[i].getHotelName());
            ui->rejectedRequestTable->setItem(row_rej, 0, hotelName);

            QTableWidgetItem *username = new QTableWidgetItem((*allHotels[i].rejectRequests)[j].getClientUsername());
            ui->rejectedRequestTable->setItem(row_rej, 1, username);

            QDate s_d = QDate::fromString(QString::number((*allHotels[i].rejectRequests)[j].getReserveDate()), "yyyyMMdd");
            QDate e_d = s_d.addDays((*allHotels[i].rejectRequests)[j].getDayCount()-1);

            QTableWidgetItem *date = new QTableWidgetItem(s_d.toString("yyyy/MM/dd") + "-" + e_d.toString("yyyy/MM/dd"));
            ui->rejectedRequestTable->setItem(row_rej, 2, date);

            QWidget *btnWidget = new QWidget();
            QHBoxLayout *layout = new QHBoxLayout(btnWidget);
            layout->setContentsMargins(0, 0, 0, 0);
            layout->setSpacing(5);

            QPushButton *detail = new QPushButton("جزییات");

            connect(detail, &QPushButton::clicked, this, [this, i, j](){
                ReserveRequestDetail *p = new ReserveRequestDetail(allHotels[i], (*allHotels[i].rejectRequests)[j], "reject");
                p->exec();
            });

            detail->setCursor(Qt::OpenHandCursor);

            layout->addWidget(detail);

            ui->rejectedRequestTable->setCellWidget(row_rej  , 3, btnWidget);

            row_rej++;
        }
}

void Dashboard::changeStatusInComboBox(){
    QComboBox *combo = qobject_cast<QComboBox*>(sender());

    QMessageBox::information(this, "Status changed", "وضعیت کاربر تغییر کرد !");

    int row = -1;
    for(int i = 0; i < ui->usersTable->rowCount(); i++){
        if(ui->usersTable->cellWidget(i, 3) == combo){
            row = i;
            break;
        }
    }

    QString targetUsername = ui->usersTable->item(row, 0)->text();
    int index = findIdByUsername(targetUsername);

    bool newStatus = (combo->currentIndex() == 1);
    allUsers[index].setStatus(newStatus);
    allUsers[index].updateCred();
}

void Dashboard::createHotel(){

    Hotel h;

    srand(QTime::currentTime().msec() * 1000 + allHotels.size());
    int id = rand();
    h.setHotelId(id);

    this->allHotels.push_back(h);
    this->makePages();

    // add to hotel.csv file
    fstream hotel("../../hotel.csv", ios::app);

    if(hotel.is_open())
        hotel << h.getHotelId() << ";DISABLE;" << h.getHotelName().toStdString() << ";" << h.getOwner().toStdString() << ";" << h.getPeopleInHotelCount() << ";" << h.getReservedRoomsCount() << ";" << h.getFreeRoomsCount() << ";" << h.getAddress().toStdString() << ";" << h.getPhoneNumber().toStdString() << ";" << h.getStartDateLimit() << ";" << h.getEndDateLimit() << ";" << h.getPricePerRoom() << ";" << h.getHotelPicPath().toStdString() << ";\n";

    hotel.close();
}

void Dashboard::deleteHotel(){
    QString delHotelId = ui->deletedHotelRow->text();
    if(!delHotelId.isEmpty()){

        vector<string> lines;
        vector<string> fileName = {"-waitroom", "-acceptedroom", "-rejectedroom", "hotel"};
        if(delHotelId.toInt() > 0){

            bool isValidId = false;
            for(int i = 0; i < allHotels.size(); i++)
                if(allHotels[i].getHotelId() == delHotelId.toInt()){
                    isValidId = true;
                    break;
                }

            if(isValidId){
                for(string &f : fileName){
                    ifstream readFile("../../" + f + ".csv");

                    if(readFile.is_open()){

                        string line;
                        while(getline(readFile, line)){

                            int indexHotelId = line.find(';');
                            string id;
                            for(int j = 0; j < indexHotelId; j++)
                                id += line[j];

                            if(stoi(id) != delHotelId.toInt())
                                lines.push_back(line);
                        }
                    }
                    readFile.close();

                    ofstream file("../../" + f + ".csv");

                    if(file.is_open())
                        for(int z = 0; z < lines.size(); z++)
                            file << lines[z] << "\n";
                    file.close();

                    this->extractHotelsData();
                    this->extractRequests();
                    this->makePages();

                }

                QMessageBox::information(this, "Hotel deleted", "مهمانسرای انتخابی با موفقیت حذف شد.");
            }else
                QMessageBox::warning(this, "Hotel not found", "مهمانسرایی با این شناسه وجود ندارد.");
        }else
            QMessageBox::warning(this, "Invalid fileds", "لطفا شناسه معتبر وارد کنید.");
    }else
        QMessageBox::warning(this, "Empty fileds", "لطفا شناسه مهمانسرایی که میخواهید پاک بشود را وارد کنید .");

    ui->deletedHotelRow->setText("");
}

void Dashboard::extractHotelsData(){
    this->allHotels.clear();
    ifstream hotel("../../hotel.csv");

    if (hotel.is_open()){
        string line;
        while(getline(hotel, line)){
            Hotel h;

            // extract info from line
            int indexHotelId = line.find(';');
            int indexStatus = line.find(';', indexHotelId+1);
            int indexHotelName = line.find(';', indexStatus+1);
            int indexOwner = line.find(';', indexHotelName+1);
            int indexPeopleCount = line.find(';', indexOwner+1);
            int indexReservedRoomsCount = line.find(';', indexPeopleCount+1);
            int indexFreeRoomsCount = line.find(';', indexReservedRoomsCount+1);
            int indexAddress = line.find(';', indexFreeRoomsCount+1);
            int indexPhoneNumber = line.find(';', indexAddress+1);
            int indexStartDateLImit = line.find(';', indexPhoneNumber+1);
            int indexEndDateLImit = line.find(';', indexStartDateLImit+1);
            int indexPricePerRoom = line.find(';', indexEndDateLImit+1);
            int indexHotelPicPath = line.find(';', indexPricePerRoom+1);

            string hotelId, status, hotelName, owner, peopleCount, reservedRoomsCount, freeRoomsCount, address, phoneNumber, startDateLimit, endDateLimit, price, path;

            for (int i = 0; i < indexHotelId; i++)
                hotelId += line[i];

            for (int i = indexHotelId + 1; i < indexStatus; i++)
                status += line[i];

            for (int i = indexStatus + 1; i < indexHotelName; i++)
                hotelName += line[i];

            for (int i = indexHotelName + 1; i < indexOwner; i++)
                owner += line[i];

            for (int i = indexOwner + 1; i < indexPeopleCount; i++)
                peopleCount += line[i];

            for (int i = indexPeopleCount + 1; i < indexReservedRoomsCount; i++)
                reservedRoomsCount += line[i];

            for (int i = indexReservedRoomsCount + 1; i < indexFreeRoomsCount; i++)
                freeRoomsCount += line[i];

            for (int i = indexFreeRoomsCount + 1; i < indexAddress; i++)
                address += line[i];

            for (int i = indexAddress + 1; i < indexPhoneNumber; i++)
                phoneNumber += line[i];

            for (int i = indexPhoneNumber + 1; i < indexStartDateLImit; i++)
                startDateLimit += line[i];

            for (int i = indexStartDateLImit + 1; i < indexEndDateLImit; i++)
                endDateLimit += line[i];

            for (int i = indexEndDateLImit + 1; i < indexPricePerRoom; i++)
                price += line[i];

            for (int i = indexPricePerRoom + 1; i < indexHotelPicPath; i++)
                path += line[i];

            h.setHotelId(stoi(hotelId));
            h.setHotelName(QString::fromStdString(hotelName));
            h.setOwner(QString::fromStdString(owner));
            h.setPeopleInHotelCount(stoi(peopleCount));
            h.setReservedRoomsCount(stoi(reservedRoomsCount));
            h.setFreeRoomsCount(stoi(freeRoomsCount));
            h.setAddress(QString::fromStdString(address));
            h.setPhoneNumber(QString::fromStdString(phoneNumber));
            h.setPricePerRoom(stoi(price));
            h.setHotelPicPath(QString::fromStdString(path));

            int s_year = stoi(startDateLimit) / 10000;
            int s_month = (stoi(startDateLimit) / 100) % 100;
            int s_day = stoi(startDateLimit) % 100;

            int e_year = stoi(endDateLimit) / 10000;
            int e_month = (stoi(endDateLimit) / 100) % 100;
            int e_day = stoi(endDateLimit) % 100;

            h.setStartDateLimit(s_year, s_month, s_day);
            h.setEndDateLimit(e_year, e_month, e_day);

            if(status == "ENABLE")
                h.setIsAccepting(true);
            else
                h.setIsAccepting(false);

            this->allHotels.push_back(h);
        }
    }
    hotel.close();
}

void Dashboard::extractRequests(QString fileName){

    if(fileName != "ALL"){
        ifstream resFile("../../request-" + fileName.toStdString() + ".csv");
        if(resFile.is_open()){

            for(int i = 0; i < allHotels.size(); i++){
                if(fileName == "waitroom" && allHotels[i].waitRequests)
                    allHotels[i].waitRequests->clear();
                else if(fileName == "acceptedroom" && allHotels[i].allHotelClients)
                    allHotels[i].allHotelClients->clear();
                else if(fileName == "rejectedroom" && allHotels[i].rejectRequests)
                    allHotels[i].rejectRequests->clear();
            }

            string line;
            while(getline(resFile, line)){
                HotelClients *c;

                int indexHotelId = line.find(';');
                int indexHotelName = line.find(';', indexHotelId+1);
                int indexUsername = line.find(';', indexHotelName+1);
                int indexFinalPrice = line.find(';', indexUsername+1);
                int indexStartDate = line.find('-', indexFinalPrice+1);
                int indexDayCount = line.find(';', indexStartDate+1);
                int indexParticipatesCount = line.find(';', indexDayCount+1);
                int indexParticipates = line.find(';', indexParticipatesCount+1);
                int indexFullName = line.find(';', indexParticipates+1);
                int indexPhoneNumber = line.find(';', indexFullName+1);

                string hotelId, hotelName, username, finalPrice, startDate, dayCount, participatesCount, participates, fullName, phoneNumber;

                for (int i = 0; i < indexHotelId; i++)
                    hotelId += line[i];

                for (int i = indexHotelId + 1; i < indexHotelName; i++)
                    hotelName += line[i];

                for (int i = indexHotelName + 1; i < indexUsername; i++)
                    username += line[i];

                for (int i = indexUsername + 1; i < indexFinalPrice; i++)
                    finalPrice += line[i];

                for (int i = indexFinalPrice + 1; i < indexStartDate; i++)
                    startDate += line[i];

                for (int i = indexStartDate + 1; i < indexDayCount; i++)
                    dayCount += line[i];

                for (int i = indexDayCount + 1; i < indexParticipatesCount; i++)
                    participatesCount += line[i];

                for (int i = indexParticipatesCount + 1; i < indexParticipates; i++)
                    participates += line[i];

                for (int i = indexParticipates + 1; i < indexFullName; i++)
                    fullName += line[i];

                for (int i = indexFullName + 1; i < indexPhoneNumber; i++)
                    phoneNumber += line[i];

                c = new HotelClients(stoi(dayCount));
                c->setClientUsername(QString::fromStdString(username));
                c->setFinalPrice(stoi(finalPrice));
                c->setReserveDate(stoi(startDate) / 10000, (stoi(startDate) / 100) % 100, stoi(startDate) % 100);
                c->setParticipatesCount(stoi(participatesCount));
                c->setClientFullName(QString::fromStdString(fullName));
                c->setClientHotelName(QString::fromStdString(hotelName));
                c->setClientPhoneNumber(QString::fromStdString(phoneNumber));

                int indexComa = participates.find(',');
                int indexNext = 0;
                while(indexComa > 0){
                    string parti;
                    for(int i = indexNext; i < indexComa; i++){
                        parti += participates[i];
                        indexNext = i;
                    }
                    c->setParticipate(QString::fromStdString(parti));
                    indexNext += 2;
                    indexComa = participates.find(',', indexNext);
                }

                int targetHotelIndex = -1;
                for(int index = 0; index < allHotels.size(); index++)
                    if(allHotels[index].getHotelId() == stoi(hotelId)){
                        targetHotelIndex = index;
                        break;
                    }

                if(targetHotelIndex == -1) continue;

                if(fileName == "waitroom")
                    allHotels[targetHotelIndex].waitRequests->push_back(*c);
                else if(fileName == "acceptedroom")
                    allHotels[targetHotelIndex].allHotelClients->push_back(*c);
                else
                    allHotels[targetHotelIndex].rejectRequests->push_back(*c);
            }
        }
    }else{
        for(int i = 0; i < allHotels.size(); i++){
            if(allHotels[i].waitRequests) allHotels[i].waitRequests->clear();
            if(allHotels[i].allHotelClients) allHotels[i].allHotelClients->clear();
            if(allHotels[i].rejectRequests) allHotels[i].rejectRequests->clear();
        }
        string fileNames[] = {"waitroom", "acceptedroom", "rejectedroom"};

        for(string f : fileNames){
            ifstream allResFile("../../request-" + f + ".csv");
            if(allResFile.is_open()){

                string line;
                while(getline(allResFile, line)){
                    HotelClients *c;

                    int indexHotelId = line.find(';');
                    int indexHotelName = line.find(';', indexHotelId+1);
                    int indexUsername = line.find(';', indexHotelName+1);
                    int indexFinalPrice = line.find(';', indexUsername+1);
                    int indexStartDate = line.find('-', indexFinalPrice+1);
                    int indexDayCount = line.find(';', indexStartDate+1);
                    int indexParticipatesCount = line.find(';', indexDayCount+1);
                    int indexParticipates = line.find(';', indexParticipatesCount+1);
                    int indexFullName = line.find(';', indexParticipates+1);
                    int indexPhoneNumber = line.find(';', indexFullName+1);

                    string hotelId, hotelName, username, finalPrice, startDate, dayCount, participatesCount, participates, fullName, phoneNumber;

                    for (int i = 0; i < indexHotelId; i++)
                        hotelId += line[i];

                    for (int i = indexHotelId + 1; i < indexHotelName; i++)
                        hotelName += line[i];

                    for (int i = indexHotelName + 1; i < indexUsername; i++)
                        username += line[i];

                    for (int i = indexUsername + 1; i < indexFinalPrice; i++)
                        finalPrice += line[i];

                    for (int i = indexFinalPrice + 1; i < indexStartDate; i++)
                        startDate += line[i];

                    for (int i = indexStartDate + 1; i < indexDayCount; i++)
                        dayCount += line[i];

                    for (int i = indexDayCount + 1; i < indexParticipatesCount; i++)
                        participatesCount += line[i];

                    if (participatesCount == "")
                        participatesCount = "0";

                    for (int i = indexParticipatesCount + 1; i < indexParticipates; i++)
                        participates += line[i];

                    for (int i = indexParticipates + 1; i < indexFullName; i++)
                        fullName += line[i];

                    for (int i = indexFullName + 1; i < indexPhoneNumber; i++)
                        phoneNumber += line[i];

                    c = new HotelClients(stoi(dayCount));
                    c->setClientUsername(QString::fromStdString(username));
                    c->setFinalPrice(stoi(finalPrice));
                    c->setReserveDate(stoi(startDate) / 10000, (stoi(startDate) / 100) % 100, stoi(startDate) % 100);
                    c->setParticipatesCount(stoi(participatesCount));
                    c->setClientFullName(QString::fromStdString(fullName));
                    c->setClientHotelName(QString::fromStdString(hotelName));
                    c->setClientPhoneNumber(QString::fromStdString(phoneNumber));

                    int indexComa = participates.find(',');
                    int indexNext = 0;
                    while(indexComa > 0){
                        string parti;
                        for(int i = indexNext; i < indexComa; i++){
                            parti += participates[i];
                            indexNext = i;
                        }
                        c->setParticipate(QString::fromStdString(parti));
                        indexNext += 2;
                        indexComa = participates.find(',', indexNext);
                    }

                    int targetHotelIndex = -1;
                    for(int index = 0; index < allHotels.size(); index++)
                        if(allHotels[index].getHotelId() == stoi(hotelId)){
                            targetHotelIndex = index;
                            break;
                        }

                    if(targetHotelIndex == -1) continue;

                    if(f == "waitroom")
                        allHotels[targetHotelIndex].waitRequests->push_back(*c);
                    else if(f == "acceptedroom")
                        allHotels[targetHotelIndex].allHotelClients->push_back(*c);
                    else
                        allHotels[targetHotelIndex].rejectRequests->push_back(*c);

                }
                allResFile.close();
            }
        }
    }
}

void Dashboard::extractNotifs(){
    user->notifications.clear();

    vector<string> roleNames = {"Admin", "Expert", "Client"};
    for(string &role : roleNames){
        string fileName = "../../" + user->getUsername().toStdString() + "-" + role + "-notifs.csv";

        ifstream notifs(fileName);
        if(notifs.is_open()){
            string line;
            while(getline(notifs, line))
                if(!line.empty()){
                    string roleNamesInFile, note;
                    int indexRoleName = line.find(';');
                    int indexNote = line.find(";", indexRoleName+1);

                    for (int i = 0; i < indexRoleName; i++)
                        roleNamesInFile += line[i];

                    for (int i = indexRoleName + 1; i < indexNote; i++)
                        note += line[i];

                    user->sendNotif(QString::fromStdString(note), QString::fromStdString(roleNamesInFile));
                }

            notifs.close();
        }
    }
}

void Dashboard::sendNotification(QString note, QString noteRole, User reciver){
    reciver.sendNotif(note, noteRole);
    QString roles;

    if(noteRole == "C")
        roles = "Client";
    else if(noteRole == "A")
        roles = "Admin";
    else
        roles = "Expert";

    reciver.updateNotifs(roles);
}
