#include "nostoui.h"
#include "ui_nostoui.h"
#include <QDebug>

NostoUi::NostoUi(QWidget *parent,bool luottoNosto) //luottoNosto=Type of account we withdraw from. False=Debit. True=Credit. Provided by kayttaja.cpp.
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
    if (nostoTyyppi==true){ //The more I look at this, the more disqusting it gets.
        if (button->objectName()=="nappi20"){
            qDebug()<<"nappi20";
        }else if (button->objectName()=="nappi50"){
            qDebug()<<"nappi50";
        }else if (button->objectName()=="nappiNollaa"){
            qDebug()<<"nappiNollaa";
        }else if (button->objectName()=="nappiOK"){
            qDebug()<<"nappiOK";
        }else if (button->objectName()=="nappiPeru"){
            qDebug()<<"nappiPeru";
        }else{
            qCritical()<<"ERROR: Button not found by buttonHandler.";
        }
    }else if (nostoTyyppi==false){
        if (button->objectName()=="nappi20"){
            qDebug()<<"nappi20";
        }else if (button->objectName()=="nappi50"){
            qDebug()<<"nappi50";
        }else if (button->objectName()=="nappiNollaa"){
            qDebug()<<"nappiNollaa";
        }else if (button->objectName()=="nappiOK"){
            qDebug()<<"nappiOK";
        }else if (button->objectName()=="nappiPeru"){
            qDebug()<<"nappiPeru";
        }else{
            qCritical()<<"ERROR: Button not found by buttonHandler.";
        }
    }else{
        qCritical()<<"ERROR: Account type detection failed.";
    }
}
