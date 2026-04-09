#include "nostoui.h"
#include "ui_nostoui.h"
#include <QDebug>

NostoUi::NostoUi(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::NostoUi)
{
    ui->setupUi(this);
    pRestAPI = new RestApi();
    connect(ui->nappi20,&QPushButton::clicked,this,&NostoUi::nostoButtonHandler);
    connect(ui->nappi50,&QPushButton::clicked,this,&NostoUi::nostoButtonHandler);
    connect(ui->nappiNollaa,&QPushButton::clicked,this,&NostoUi::nostoButtonHandler);
    connect(ui->nappiOK,&QPushButton::clicked,this,&NostoUi::nostoButtonHandler);
    connect(ui->nappiPeru,&QPushButton::clicked,this,&NostoUi::nostoButtonHandler);
}

NostoUi::~NostoUi()
{
    delete pRestAPI;
    pRestAPI=nullptr;
    delete ui;
}

void NostoUi::setupNosto(QString tilinumero, QString saldo, QString nostoLuottoraja, QString recievedToken) //bool=Type of account we withdraw from. False=Debit. True=Credit. Provided by kayttaja.cpp. This might be a non OOP way.
{
    nostoUIToken=recievedToken;
    accountId=tilinumero;
    tilinSaldo=saldo.toInt();
    if (nostoLuottoraja==""){
        nostoTyyppi=false;
    }else{
        nostoTyyppi=true;
        raja=nostoLuottoraja;
    }
}

void NostoUi::nostoButtonHandler()
{
    QPushButton* button=qobject_cast<QPushButton*>(sender());
    bool deleteflag = false;
    if (button->objectName()=="nappi20"){
        nostoSumma+=20;
        stringNostoSumma = QString::number(nostoSumma);
        stringNostoSumma.append("€");
        ui->lineEdit->setText(stringNostoSumma);
    }else if (button->objectName()=="nappi50"){
        nostoSumma+=50;
        stringNostoSumma = QString::number(nostoSumma);
        stringNostoSumma.append("€");
        ui->lineEdit->setText(stringNostoSumma);
    }else if (button->objectName()=="nappiNollaa"){
        nostoSumma=0;
        stringNostoSumma = QString::number(nostoSumma);
        stringNostoSumma.append("€");
        ui->lineEdit->setText(stringNostoSumma);
    }else if (button->objectName()=="nappiOK"){ //Tää ei oo valmis, mutta kutsutaan restapia täällä
        if (nostoTyyppi==true){
            if(tilinSaldo+nostoSumma > raja.toInt()){
                ui->lineEdit->setText("Nosto ylittää luottorajan.");
            }else{
                tilinSaldo+=nostoSumma;
                pRestAPI->put_saldo(accountId,tilinSaldo,nostoUIToken);
                ui->lineEdit->setText("Nosto onnistui.");
            }
            nostoSumma=0;
        }else if (nostoTyyppi==false){
            if(int(tilinSaldo-nostoSumma) < 0){
                ui->lineEdit->setText("Tilin saldo on liian pieni nostoa varten.");
            }else{
                tilinSaldo-=nostoSumma;
                pRestAPI->put_saldo(accountId,tilinSaldo,nostoUIToken);
                ui->lineEdit->setText("Nosto onnistui.");
            }
            nostoSumma=0;
        }else{
            qCritical()<<"ERROR: Account type detection failed.";
        }
    }else if (button->objectName()=="nappiPeru"){
        deleteflag=true;
    }else{
        qCritical()<<"ERROR: Button not found by buttonHandler.";
    }
    if (deleteflag==true){ //Delete tehdään flagillä, että clang ei valita että "possible use-after-free" ja ei tuu hirveesti toistoa.
        delete this;
    }
}
