#include "entry.h"
#include "ui_entry.h"
#include "dashboard.h"
#include <fstream>
#include <QDebug>
#include <QIntValidator>
#include <QMessageBox>
#include <vector>

using namespace std;

Entry::Entry(QWidget *parent) : QWidget(parent), ui(new Ui::Entry)
{
    ui->setupUi(this);
    connect(ui->loginBtn, &QPushButton::clicked, this, &Entry::onLoginButtonClicked);
    connect(ui->registerBtn, &QPushButton::clicked, this, &Entry::onRegisterButtonClicked);

    // Sign up validator
    ui->usernameInputRegister->setValidator(new QIntValidator(0, 9999999999, this));
}

Entry::~Entry() { delete ui; }

void Entry::onLoginButtonClicked()
{

    QString username = ui->usernameInputLogin->text();
    QString password = ui->passwordInputLogin->text();

    bool semiColonInText = (ui->passwordInputLogin->text().toStdString().find(';') != string::npos);
    if(!semiColonInText){
        ifstream cred("../../credential.csv");
        if (cred.is_open())
        {
            string line, fullName;
            bool isLogin = false;
            bool isEnable = false;

            while (getline(cred, line))
            {
                string realUsername = "";
                string realPassword = "";
                string status = "";


                int indexUsername = line.find(';');
                int indexPassword = line.find(';', indexUsername+1);
                int indexStatus = line.find(';', indexPassword+1);
                int indexFullName = line.find(';', indexStatus+1);

                for (int i = 0; i < indexUsername; i++)
                    realUsername += line[i];
                for (int i = indexUsername + 1; i < indexPassword; i++)
                    realPassword += line[i];
                for(int i = indexPassword + 1; i < indexStatus; i++)
                    status += line[i];


                if(status == "ENABLE")
                    isEnable = true;
                else
                    isEnable = false;

                if(realUsername == username && realPassword == password){
                    isLogin = true;

                    for(int i = indexStatus + 1; i < indexFullName; i++)
                        fullName += line[i];

                    break;
                }
            }
            cred.close();

            if(!isLogin){
                ifstream credAdmin("../../main-admin-cred.csv");
                if(credAdmin.is_open()){
                    string lineAdmin, fullNameAdmin;

                    while (getline(credAdmin, lineAdmin))
                    {
                        string realUsernameAdmin = "";
                        string realPasswordAdmin = "";
                        string statusAdmin = "";


                        int indexUsername = lineAdmin.find(';');
                        int indexPassword = lineAdmin.find(';', indexUsername+1);
                        int indexStatus = lineAdmin.find(';', indexPassword+1);
                        int indexFullName = lineAdmin.find(';', indexStatus+1);

                        for (int i = 0; i < indexUsername; i++)
                            realUsernameAdmin += lineAdmin[i];
                        for (int i = indexUsername + 1; i < indexPassword; i++)
                            realPasswordAdmin += lineAdmin[i];
                        for(int i = indexPassword + 1; i < indexStatus; i++)
                            statusAdmin += lineAdmin[i];


                        if(statusAdmin == "ENABLE")
                            isEnable = true;
                        else
                            isEnable = false;

                        if(realUsernameAdmin == username && realPasswordAdmin == password){
                            isLogin = true;

                            for(int i = indexStatus + 1; i < indexFullName; i++)
                                fullNameAdmin += lineAdmin[i];

                            fullName = fullNameAdmin;
                            break;
                        }
                    }
                    credAdmin.close();
                }
            }


            if (isLogin && isEnable){
                QString message = QString::fromStdString(fullName) + " عزیز !\n" +"خوش آمدید.";
                QMessageBox::information(this, "login", message);

                dashboard = new Dashboard(username);
                dashboard->show();
                this->close();
            }
            else if(!isEnable && isLogin)
                QMessageBox::warning(this, "login", "اکانت شما توسط مدیر تایید نشده است! لطفا منتظر بمانید.");
            else
                QMessageBox::warning(this, "login", "نام کاربری یا رمز عبور اشتباه است.");

        }
    }else if(semiColonInText)
        QMessageBox::warning(this, "Semicolon error", "در ورودی های وارد شده نباید از ';' استفاده کنید.");
}

void Entry::onRegisterButtonClicked(){

    QString username = ui->usernameInputRegister->text();
    QString password = ui->passwordInputRegister->text();
    QString fullName = ui->fullNameInput->text();

    if(!username.isEmpty() && !password.isEmpty() && !fullName.isEmpty()){
        bool semiColonInText = (fullName.toStdString().find(';') != string::npos || password.toStdString().find(';') != string::npos);
        if(!semiColonInText){
            fstream cred("../../credential.csv", ios::app | ios::in);

            bool isExist = false;
            if(cred.is_open()){
                string line;
                while(getline(cred, line)){
                    string realUsername = "";
                    int indexUsername = line.find(';');

                    for (int i = 0; i < indexUsername; i++)
                        realUsername += line[i];

                    if(realUsername == username ){
                        isExist = true;
                        break;
                    }
                }

                if(!isExist){
                    cred.clear();
                    cred << username.toStdString() << ";" << password.toStdString() << ";DISABLE;" << fullName.toStdString() << ";C;;;:/assets/profiles/profile-default.png;" << endl;
                    QMessageBox::information(this, "Register", "اطلاعات ثبت شد . در انتظار تایید توسط مدیر ");

                    ui->usernameInputRegister->clear();
                    ui->passwordInputRegister->clear();
                    ui->fullNameInput->clear();
                }else
                    QMessageBox::warning(this, "Register", "این نام کاربری قبلا در سامانه ثبت شده است.");
            }
        }else if(semiColonInText)
            QMessageBox::warning(this, "Semicolon error", "در ورودی های وارد شده نباید از ';' استفاده کنید.");
    }else
        QMessageBox::warning(this, "Empty inputs", "تمام ورودی ها باید پر شود.");
}

