#include "edituserspop.h"
#include "ui_edituserspop.h"
#include <fstream>
#include <QDebug>
#include <QMessageBox>
#include <QString>
#include <QIntValidator>


using namespace std;

EditUsersInfo::EditUsersInfo(User &user, QWidget *parent) : QDialog(parent), ui(new Ui::EditUsersInfo)
{
    ui->setupUi(this);
    this->u = &user;

    ui->adminRoleCheckBox->setChecked(u->isAdmin);
    ui->expertRoleCheckBox->setChecked(u->isExpert);
    ui->clientRoleCheckBox->setChecked(u->isClient);
    ui->addressInfoPop->setText(u->getAddress());
    ui->phoneNumberInfoPop->setText(u->getPhoneNumber());
    ui->fullNameInfoPop->setText(u->getFullName());
    ui->usernameInfoPop->setText(u->getUsername());
    ui->password1InfoPop->setText(u->getPassword());

    connect(ui->editUsersPopApplyBtn, &QDialogButtonBox::accepted, this,
                &EditUsersInfo::updateUsersInfoPop);
    connect(ui->deleteUserPop, &QPushButton::clicked, this, [this](){
        u->deleteUser();
        this->accept();
            });

}

EditUsersInfo::~EditUsersInfo() { delete ui; }

void EditUsersInfo::updateUsersInfoPop(){

    bool semiColonInText = (ui->password1InfoPop->text().toStdString().find(';') != string::npos) || (ui->addressInfoPop->text().toStdString().find(';') != string::npos) || (ui->fullNameInfoPop->text().toStdString().find(';') != string::npos) || (ui->phoneNumberInfoPop->text().toStdString().find(';') != string::npos);
    if(!semiColonInText){

        // check if username exist
        ifstream cred("../../credential.csv");

        bool isExist = false;
        if(cred.is_open()){
            string line;
            while(getline(cred, line)){
                string realUsername = "";
                int indexUsername = line.find(';');

                for (int i = 0; i < indexUsername; i++)
                    realUsername += line[i];

                if(realUsername == ui->usernameInfoPop->text() && realUsername != u->getUsername()){
                    isExist = true;
                    break;
                }
            }

            if(!isExist){

                if(ui->adminRoleCheckBox->isChecked() || ui->expertRoleCheckBox->isChecked() || ui->clientRoleCheckBox->isChecked()){
                    if(ui->adminRoleCheckBox->isChecked() && !(u->isAdmin)){
                        u->isAdmin = true;
                        u->setAllRoles(u->getAllRoles() + 'A');
                    }else if(!ui->adminRoleCheckBox->isChecked() && u->isAdmin){
                        string role = u->getAllRoles().toStdString();
                        string newRole;
                        for(char ch : role){
                            if(ch == 'A')
                                continue;
                            newRole += ch;
                        }
                        u->setAllRoles(QString::fromStdString(newRole));
                        u->isAdmin = false;
                    }

                    if(ui->expertRoleCheckBox->isChecked() && !(u->isExpert)){
                        u->isExpert = true;
                        u->setAllRoles(u->getAllRoles() + 'E');
                    }else if(!ui->expertRoleCheckBox->isChecked() && u->isExpert){
                        string role = u->getAllRoles().toStdString();
                        string newRole;
                        for(char ch : role){
                            if(ch == 'E')
                                continue;
                            newRole += ch;
                        }
                        u->setAllRoles(QString::fromStdString(newRole));
                        u->isExpert = false;
                    }

                    if(ui->clientRoleCheckBox->isChecked() && !(u->isClient)){
                        u->isClient = true;
                        u->setAllRoles(u->getAllRoles() + 'C');
                    }else if(!ui->clientRoleCheckBox->isChecked() && u->isClient){
                        string role = u->getAllRoles().toStdString();
                        string newRole;
                        for(char ch : role){
                            if(ch == 'C')
                                continue;
                            newRole += ch;
                        }
                        u->setAllRoles(QString::fromStdString(newRole));
                        u->isClient = false;
                    }

                    u->setFullName(ui->fullNameInfoPop->text());

                    u->setUsername(ui->usernameInfoPop->text());
                    u->setPassword(ui->password1InfoPop->text());
                    u->setPhoneNumber(ui->phoneNumberInfoPop->text());
                    u->setAddress(ui->addressInfoPop->text());

                    QMessageBox::information(this, "Fine fileds", "اطلاعات با موفقیت ثبت شد.");

                    u->updateCred();
                    this->accept();
                }else
                    QMessageBox::warning(this, "User role", "کاربر باید حداقل یک نقش داشته باشد.");
            }else
                QMessageBox::warning(this, "Register", "این نام کاربری قبلا در سامانه ثبت شده است.");
        }
    }else
        QMessageBox::warning(this, "Semicolon error", "در ورودی های وارد شده نباید از ';' استفاده کنید.");
}

