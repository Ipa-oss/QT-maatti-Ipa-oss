#include "nostoui.h"
#include "ui_nostoui.h"
#include <QDebug>

NostoUi::NostoUi(QWidget *parent,bool luottoNosto) //luottoNosto=Type of account we withdraw from. False=Debit. True=Credit. Provided by kayttaja.cpp. This might be a non OOP way.
    : QWidget(parent)
    , ui(new Ui::NostoUi)
{
    ui->setupUi(this);
    nostoTyyppi=luottoNosto;
    connect(ui->nappi20,&QPushButton::clicked,this,&NostoUi::nostoButtonHandler);
    connect(ui->nappi50,&QPushButton::clicked,this,&NostoUi::nostoButtonHandler);
    connect(ui->nappiNollaa,&QPushButton::clicked,this,&NostoUi::nostoButtonHandler);
    connect(ui->nappiOK,&QPushButton::clicked,this,&NostoUi::nostoButtonHandler);
    connect(ui->nappiPeru,&QPushButton::clicked,this,&NostoUi::nostoButtonHandler);
}

NostoUi::~NostoUi()
{
    delete ui;
}

void NostoUi::nostoButtonHandler()
{
    QPushButton* button=qobject_cast<QPushButton*>(sender());
    bool deleteflag = false;
    if (button->objectName()=="nappi20"){
        nostoSumma+=20;
    }else if (button->objectName()=="nappi50"){
        nostoSumma+=50;
    }else if (button->objectName()=="nappiNollaa"){
        nostoSumma=0;
    }else if (button->objectName()=="nappiOK"){ //Tää ei oo valmis, mutta kutsutaan restapia täällä
        /*if (nostoTyyppi==true){
        }else if (nostoTyyppi==false){
        }else{
            qCritical()<<"ERROR: Account type detection failed.";
        }*/
    }else if (button->objectName()=="nappiPeru"){this->show();
        deleteflag=true;
    }else{
        qCritical()<<"ERROR: Button not found by buttonHandler.";
    }
    stringNostoSumma = QString::number(nostoSumma);
    stringNostoSumma.append("€");
    ui->lineEdit->setText(stringNostoSumma);
    if (deleteflag==true){ //Delete tehdään flagillä, että clang ei valita että "possible use-after-free" ja ei tuu hirveesti toistoa.
        delete this;
    }
}
