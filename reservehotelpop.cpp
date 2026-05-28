#include "reservehotelpop.h"
#include "ui_reservehotelpop.h"
#include "dashboard.h"
#include <QMessageBox>
#include <QVBoxLayout>
#include <QIntValidator>
#include <QCalendarWidget>
#include <algorithm>
#include <fstream>

using namespace std;


ReserveHotelPop::ReserveHotelPop(Hotel &hotel, vector<User> &allUser, QString username, QWidget *parent) : QDialog(parent), ui(new Ui::ReserveHotelPop)
{
    ui->setupUi(this);
    this->h = &hotel;

    int index;
    for(int i = 0; i < allUser.size(); i++)
        if(allUser[i].getUsername() == username){
            index = i;
            break;
        }

    this->allUsers = &allUser;

    this->u = &(allUser[index]);

    ui->dayCountPop->setText("0");
    ui->finalPricePop->setText(QString::number(ui->dayCountPop->text().toInt() * h->getPricePerRoom()));

    ui->startDateReserve->setMinimumDate(QDate::currentDate());

    QPixmap pic(h->getHotelPicPath());
    QPixmap roundedPic = Dashboard::makeRoundPixmap(pic, 530, "R");
    ui->hotelPicPop->setPixmap(roundedPic);

    connect(ui->startDateReserve, &QCalendarWidget::selectionChanged, this, [this](){
        if(ui->startDateReserve->dateTextFormat(ui->startDateReserve->selectedDate()).background().color() == Qt::yellow){

            QTextCharFormat normal;
            normal.setBackground(Qt::black);
            normal.setForeground(Qt::white);

            ui->startDateReserve->setDateTextFormat(ui->startDateReserve->selectedDate(), normal);
            ui->dayCountPop->setText(QString::number(--(this->dayCountTemp)));
            ui->finalPricePop->setText(QString::number(ui->dayCountPop->text().toInt() * h->getPricePerRoom()));

            int index = -1;
            for(int i = 0; i < allDates.size(); i++)
                if(allDates[i] == ui->startDateReserve->selectedDate()){
                    index = i;
                    break;
                }

            if(index != -1)
                allDates.erase(allDates.begin() + index);

        }else if(ui->startDateReserve->dateTextFormat(ui->startDateReserve->selectedDate()).background().color() != Qt::red){

            QTextCharFormat userSelect;
            userSelect.setBackground(Qt::yellow);
            userSelect.setForeground(Qt::black);

            ui->startDateReserve->setDateTextFormat(ui->startDateReserve->selectedDate(), userSelect);
            ui->dayCountPop->setText(QString::number(++(this->dayCountTemp)));
            ui->finalPricePop->setText(QString::number(ui->dayCountPop->text().toInt() * h->getPricePerRoom()));

            allDates.push_back(ui->startDateReserve->selectedDate());
        }
    });

    QTextCharFormat format;
    format.setBackground(Qt::red);
    format.setForeground(Qt::white);

    for(int i = 0; i < h->allHotelClients->size(); i++){
        QDate startDate = QDate::fromString(QString::number((*h->allHotelClients)[i].getReserveDate()), "yyyyMMdd");
        for(int j = 0; j < (*h->allHotelClients)[i].getDayCount(); j++){
            QDate currentDate = startDate.addDays(j);
            ui->startDateReserve->setDateTextFormat(currentDate, format);
        }
    }

    if(ui->scrollAreaWidgetContents->layout() == nullptr){
        QVBoxLayout *mainLayout = new QVBoxLayout(ui->scrollAreaWidgetContents);
        mainLayout->setAlignment(Qt::AlignTop);
        ui->scrollAreaWidgetContents->setLayout(mainLayout);
    }

    connect(ui->increaseUserParticipates, &QPushButton::clicked, this, [this](){
        QWidget *participateWidget = new QWidget();
        QVBoxLayout *layout = new QVBoxLayout(participateWidget);
        layout->addWidget(new QLabel("کد ملی همراه"));
        QLineEdit *nationalId = new QLineEdit();
        nationalId->setValidator(new QIntValidator(0, 9999999999, this));
        layout->addWidget(nationalId);

        ui->scrollAreaWidgetContents->layout()->addWidget(participateWidget);
    });
    connect(ui->decreaseUserParticipates, &QPushButton::clicked, this, [this](){
        QLayout *layout = ui->scrollAreaWidgetContents->layout();
        if(layout && layout->count() > 0){
            QWidget *lastWidget = layout->itemAt(layout->count() - 1)->widget();
            if(lastWidget){
                layout->removeWidget(lastWidget);
                delete lastWidget;
            }
        }else
            QMessageBox::warning(this, "Decrease Participate", "همراهی برای پاک شدن وجود ندارد.");
    });
    connect(ui->applyReserveRequestBtn, &QDialogButtonBox::accepted, this, [this, username](){
        if(ui->dayCountPop->text().toInt() > 0 && ui->startDateReserve->selectedDate() >= QDate::currentDate()){

            sort(allDates.begin(), allDates.end());

            bool isSequential = true;
            for(int i = 0; i < allDates.size() - 1; i++)
                if(allDates[i].addDays(1) != allDates[i+1]){
                    isSequential = false;
                    break;
                }

            if(isSequential)
                this->makeReserveRequest(username);
            else
                QMessageBox::warning(this, "Invalid selection", "روزهای انتخابی باید متوالی باشند.");

        }else if(ui->startDateReserve->selectedDate() < QDate::currentDate())
            QMessageBox::warning(this, "Invalid date", "تاریخ انتخابی گذشته است . لطفا تاریخ معتبری انتخاب کنید.");
        else
            QMessageBox::warning(this, "Day count", "نمیتوانید مهمانسرا را برای کمتر از یک روز رزرو کنید.");
    });

}

ReserveHotelPop::~ReserveHotelPop() { delete ui; }

void ReserveHotelPop::makeReserveRequest(QString username){

    QVector<QLineEdit*> allParticipate = ui->scrollAreaWidgetContents->findChildren<QLineEdit*>();

    HotelClients c(ui->dayCountPop->text().toInt());
    c.setClientUsername(username);
    c.setFinalPrice(stol(ui->finalPricePop->text().toStdString()));
    c.setReserveDate(allDates[0].year(), allDates[0].month(), allDates[0].day());
    c.setClientFullName(u->getFullName());
    c.setClientPhoneNumber(u->getPhoneNumber());
    c.setClientHotelName(h->getHotelName());

    int validCount = 0;
    string strAllParticipate;
    for(int i = 0; i < allParticipate.size(); i++)
        if(allParticipate[i]->text() != ""){
            c.setParticipate(allParticipate[i]->text());
            strAllParticipate += allParticipate[i]->text().toStdString() + ",";
            validCount++;
        }


    c.setParticipatesCount(validCount);

    ofstream reqFile("../../request-waitroom.csv", ios::app);

    if(reqFile.is_open()){
        reqFile << h->getHotelId() << ";" << c.getClientHotelName().toStdString() << ";" << c.getClientUsername().toStdString() << ";" << c.getFinalPrice() << ";" << c.getReserveDate() << "-" << c.getDayCount() << ";" << c.getParticipatesCount() << ";" << strAllParticipate << ";" << c.getClientFullName().toStdString() << ";" << c.getClientPhoneNumber().toStdString() << ";\n";
        reqFile.close();


        for(int i = 0; i < this->allUsers->size(); i++){
            QString note = "درخواستی برای مهمانسرای - " + h->getHotelName() + " - از طرف - " + u->getUsername() + " - ارسال شد.";

            if((*allUsers)[i].isAdmin && (*allUsers)[i].isExpert){
                Dashboard::sendNotification(note, "A", (*allUsers)[i]);
                Dashboard::sendNotification(note, "E", (*allUsers)[i]);
            }else if((*allUsers)[i].isAdmin)
                Dashboard::sendNotification(note, "A", (*allUsers)[i]);
            else if((*allUsers)[i].isExpert)
                Dashboard::sendNotification(note, "E", (*allUsers)[i]);
        }
        QMessageBox::information(this, "Reserve request", "درخواست رزرو مهانسرا توسط شما برای کارشناس مربوطه ارسال شد.");
    }
}

