#include "adminwindow.h"
#include "ui_adminwindow.h"

adminwindow::adminwindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::adminwindow)
{
    ui->setupUi(this);
    connect(ui->lisaaAdmin,&QPushButton::clicked,this,&adminwindow::lisaaAdminButtonHandler);
    connect(ui->poistaAdmin,&QPushButton::clicked,this,&adminwindow::poistaAdminButtonHandler);
    connect(ui->vaihdaAdminSala,&QPushButton::clicked,this,&adminwindow::vaihdaSalasanaButtonHandler);
    connect(ui->takaisinAdmin,&QPushButton::clicked,this,&adminwindow::takasinButtonHandler);
    pRestApi = new RestApi();
}

adminwindow::~adminwindow()
{
    delete pRestApi;
    pRestApi = nullptr;
    delete ui;
}

void adminwindow::setupAdmin(QString recievedToken, QString button)
{
    token=recievedToken;
    if(button == "dAdmin"){
        this->setWindowTitle("Poista admin-tili");
        ui->lisaaAdmin->hide();
        ui->vaihdaAdminSala->hide();
        ui->label_2->hide();
        ui->password->hide();
        ui->label_3->hide();
        ui->vaihsalasana->hide();
    }else if(button == "cAdmin"){
        this->setWindowTitle("Luo uusi admin-tili");
        ui->vaihdaAdminSala->hide();
        ui->poistaAdmin->hide();
        ui->label_3->hide();
        ui->vaihsalasana->hide();
    }else if(button == "changePass"){
        this->setWindowTitle("Vaihda admin-tilin salasanaa");
        ui->lisaaAdmin->hide();
        ui->poistaAdmin->hide();
        ui->label_2->hide();
        ui->password->hide();
    }
}

void adminwindow::lisaaAdminButtonHandler()
{
    QString nimi = ui->kayttajanimi->text();
    QString password = ui->password->text();
    if(nimi == ""){

    }
    else if(password == ""){

    }
    else{
        pRestApi->createAdmin(nimi,password);
    }
}

void adminwindow::poistaAdminButtonHandler()
{
    QString nimi = ui->kayttajanimi->text();
    QString id = pRestApi->getAdminIdByName(nimi,token);
    int intId = id.toInt();
    pRestApi->deleteAdmin(intId,token);
}

void adminwindow::vaihdaSalasanaButtonHandler()
{
    QString nimi = ui->kayttajanimi->text();
    QString id = pRestApi->getAdminIdByName(nimi,token);
    int intId = id.toInt();
    QString password = ui->vaihsalasana->text();
    if(password == ""){

    }
    else{
        pRestApi->changeAdminPass(intId,password,token);
    }
}

void adminwindow::takasinButtonHandler()
{
    delete this;
}
