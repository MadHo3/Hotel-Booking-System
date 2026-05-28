#include "edithotelspop.h"
#include "ui_edithotelspop.h"
#include <QMessageBox>
#include <QCalendarWidget>
#include <QPixmap>
#include <QFileDialog>
#include "dashboard.h"

using namespace std;

EditHotelsInfo::EditHotelsInfo(Hotel &hotel,QWidget *parent) : QDialog(parent), ui(new Ui::EditHotelsInfo)
{
    ui->setupUi(this);

    this->h = &hotel;

    if(h->getIsAccepting()){
        ui->openStatusRecepHotelPop->setChecked(true);
        ui->closeStausRecepHotelPop->setChecked(false);
    } else {
        ui->openStatusRecepHotelPop->setChecked(false);
        ui->closeStausRecepHotelPop->setChecked(true);
    }
    ui->addressHotelPop->setText(h->getAddress());
    ui->phoneNumberHotelPop->setText(h->getPhoneNumber());
    ui->hotelNamePop->setText(h->getHotelName());
    ui->ownerPop->setText(h->getOwner());
    ui->roomsPricePop->setText(QString::number(h->getPricePerRoom()));

    QPixmap pic(h->getHotelPicPath());
    QPixmap roundedPic = Dashboard::makeRoundPixmap(pic, 530, "R");
    ui->hotelPicPop->setPixmap(roundedPic);
    ui->hotelPicPop->setStyleSheet("background-color: transparent;");


    // Validator
    ui->roomsPricePop->setValidator(new QIntValidator(0, 999999999, this));

    // Date return from getStart/EndDateLimit format => (20260123)
    int s_year = h->getStartDateLimit() / 10000;
    int s_month = (h->getStartDateLimit() / 100) % 100;
    int s_day = h->getStartDateLimit() % 100;

    int e_year = h->getEndDateLimit() / 10000;
    int e_month = (h->getEndDateLimit() / 100) % 100;
    int e_day = h->getEndDateLimit() % 100;


    ui->startDateLimit->setDate(QDate(s_year, s_month, s_day));
    ui->endDateLimit->setDate(QDate(e_year, e_month, e_day));

    ui->roomsCountPop->setText(QString::number(h->getAllRoomsCount()));
    this->roomsCountTemp = h->getAllRoomsCount();

    connect(ui->editHotelsPopApplyBtn, &QDialogButtonBox::accepted, this, &EditHotelsInfo::updateHotelsInfoPop);
    connect(ui->increaseHotelRoomsBtn, &QPushButton::clicked, this, [this](){
        this->roomsCountTemp += 1;
        ui->roomsCountPop->setText(QString::number(this->roomsCountTemp));
            });
    connect(ui->decreaseHotelRoomsBtn, &QPushButton::clicked, this, [this](){
        if(this->roomsCountTemp - 1 < 0)
            QMessageBox::warning(this, "Rooms count", "اتاق در دسترسی برای حذف شدن وجود ندارد.");
        else{
            this->roomsCountTemp -= 1;
            ui->roomsCountPop->setText(QString::number(this->roomsCountTemp));
        }
    });
    connect(ui->uploadHotelPic, &QPushButton::clicked, this, [this](){
        QString fileName = QFileDialog::getOpenFileName(this, "انتخاب عکس", "", "Images (*.png *.jpg *.jpeg)");

        if(!fileName.isEmpty()) {
            QPixmap pic(fileName);
            if(!pic.isNull()) {
                QString savePath = "../../assets/hotels-pics/" + QString::number(h->getHotelId()) + ".png";
                pic.save(savePath, "PNG");
                h->setHotelPicPath(savePath);
                h->updateFile();
                ui->hotelPicPop->setPixmap(Dashboard::makeRoundPixmap(pic, 520, "R"));
                ui->hotelPicPop->setStyleSheet("background-color: transparent;");
            }
        }
    });
    connect(ui->deleteHotelPic, &QPushButton::clicked, this, [this](){
        h->setHotelPicPath("../../assets/hotels-pics/hotel-default.png");
        h->updateFile();
        QPixmap pic(h->getHotelPicPath());
        QPixmap roundedPic = Dashboard::makeRoundPixmap(pic, 520, "R");
        ui->hotelPicPop->setPixmap(roundedPic);
        ui->hotelPicPop->setStyleSheet("background-color: transparent;");
    });

}

EditHotelsInfo::~EditHotelsInfo() { delete ui; }


void EditHotelsInfo::updateHotelsInfoPop(){
    bool semiColonInText = (ui->hotelNamePop->text().toStdString().find(';') != string::npos) || (ui->addressHotelPop->text().toStdString().find(';') != string::npos) || (ui->ownerPop->text().toStdString().find(';') != string::npos) || (ui->phoneNumberHotelPop->text().toStdString().find(';') != string::npos);
    if(!semiColonInText){
        if(ui->startDateLimit->date() <= ui->endDateLimit->date()){

            if(ui->openStatusRecepHotelPop->isChecked())
                h->setIsAccepting(true);
            else
                h->setIsAccepting(false);

            h->setHotelName(ui->hotelNamePop->text());
            h->setOwner(ui->ownerPop->text());
            h->setPhoneNumber(ui->phoneNumberHotelPop->text());
            h->setAddress(ui->addressHotelPop->text());
            h->setAllRoomsCount(this->roomsCountTemp);
            h->setStartDateLimit(ui->startDateLimit->date().year(), ui->startDateLimit->date().month(), ui->startDateLimit->date().day());
            h->setEndDateLimit(ui->endDateLimit->date().year(), ui->endDateLimit->date().month(), ui->endDateLimit->date().day());
            h->setPricePerRoom(ui->roomsPricePop->text().toInt());

            QMessageBox::information(this, "Fine fileds", "اطلاعات با موفقیت ثبت شد.");

            h->updateFile();
            this->accept();
        }else
            QMessageBox::warning(this, "Date error", "تاریخ شروع باید کوچک تر از تاریخ پایان باشد.");
    }else
        QMessageBox::warning(this, "Semicolon error", "در ورودی های وارد شده نباید از ';' استفاده کنید.");
}

