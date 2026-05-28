#include "reserverequestdetail.h"
#include "ui_reserverequestdetail.h"
#include "dashboard.h"
#include <QVBoxLayout>

ReserveRequestDetail::ReserveRequestDetail(Hotel &h, HotelClients &hc, QString mode, QWidget *parent) : QDialog(parent), ui(new Ui::ReserveRequestDetail)
{
    ui->setupUi(this);

    ui->HotelNamePop->setText(hc.getClientHotelName());
    ui->fullNameInfoPop->setText(hc.getClientFullName());
    ui->usernameInfoPop->setText(hc.getClientUsername());
    ui->phoneNumberInfoPop->setText(hc.getClientPhoneNumber());
    ui->dayCountPop->display(hc.getDayCount());
    ui->finalPricePop->setText(QString::number(hc.getFinalPrice()));


    QPixmap pic(h.getHotelPicPath());
    QPixmap roundedPic = Dashboard::makeRoundPixmap(pic, 530, "R");
    ui->hotelPicPop->setPixmap(roundedPic);


    if(ui->scrollAreaWidgetContents->layout() == nullptr){
        QVBoxLayout *mainLayout = new QVBoxLayout(ui->scrollAreaWidgetContents);
        mainLayout->setAlignment(Qt::AlignTop);
        ui->scrollAreaWidgetContents->setLayout(mainLayout);
    }

    for(int i = 0; i < hc.getParticipatesCount(); i++){
        QWidget *participateWidget = new QWidget();
        QVBoxLayout *layout = new QVBoxLayout(participateWidget);
        layout->addWidget(new QLabel("کد ملی همراه"));
        QLineEdit *nationalId = new QLineEdit(hc.getParticipate(i));
        nationalId->setReadOnly(true);
        layout->addWidget(nationalId);
        ui->scrollAreaWidgetContents->layout()->addWidget(participateWidget);
    }


    QDate startDate = QDate::fromString(QString::number(hc.getReserveDate()), "yyyyMMdd");
    QTextCharFormat highlightFormat;
    if(mode == "accept")
        highlightFormat.setBackground(Qt::green);
    else if(mode == "reject")
        highlightFormat.setBackground(Qt::red);
    else
        highlightFormat.setBackground(Qt::yellow);

    highlightFormat.setForeground(Qt::black);

    for(int i = 0; i < hc.getDayCount(); i++){
        QDate currentDate = startDate.addDays(i);
        ui->calenderRequestPop->setDateTextFormat(currentDate, highlightFormat);
    }

    ui->calenderRequestPop->setCurrentPage(QDate::fromString(QString::number(hc.getReserveDate()), "yyyyMMdd").year(), QDate::fromString(QString::number(hc.getReserveDate()), "yyyyMMdd").month());

}

ReserveRequestDetail::~ReserveRequestDetail() { delete ui; }
