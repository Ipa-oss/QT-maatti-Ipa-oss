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
        ui->title->setText("Anna käyttäjänimi ja paina nappia.");
        ui->lisaaAdmin->hide();
        ui->vaihdaAdminSala->hide();
        ui->label_2->hide();
        ui->password->hide();
        ui->label_3->hide();
        ui->vaihsalasana->hide();
    }else if(button == "cAdmin"){
        this->setWindowTitle("Luo uusi admin-tili");
        ui->title->setText("Täytä kentät ja paina nappia.");
        ui->vaihdaAdminSala->hide();
        ui->poistaAdmin->hide();
        ui->label_3->hide();
        ui->vaihsalasana->hide();
    }else if(button == "changePass"){
        this->setWindowTitle("Vaihda admin-tilin salasanaa");
        ui->title->setText("Täytä kentät ja paina nappia.");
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
    if(nimi == "" || password == ""){
        ui->title->setText("Älä jätä kenttiä tyhjäksi.");
    }
    else{
        pRestApi->createAdmin(nimi,password);
        ui->title->setText("Admin-käyttäjä luotu");
    }
}

void adminwindow::poistaAdminButtonHandler()
{
    QString nimi = ui->kayttajanimi->text();
    QString id = pRestApi->getAdminIdByName(nimi,token);
    int intId = id.toInt();
    if(nimi == ""){
        ui->title->setText("Anna käyttäjänimi.");
    }else{
        pRestApi->deleteAdmin(intId,token);
        ui->title->setText("Admin-käyttäjä poistettu");
    }
}

void adminwindow::vaihdaSalasanaButtonHandler()
{
    QString nimi = ui->kayttajanimi->text();
    QString id = pRestApi->getAdminIdByName(nimi,token);
    int intId = id.toInt();
    QString password = ui->vaihsalasana->text();
    if(password == "" || nimi == ""){
        ui->title->setText("Älä jätä kenttiä tyhjäksi.");
    }
    else{
        pRestApi->changeAdminPass(intId,password,token);
        ui->title->setText("Salasana vaihdettu");
    }
}

void adminwindow::takasinButtonHandler()
{
    delete this;
}
