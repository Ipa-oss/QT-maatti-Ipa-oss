#include "kayttaja.h"
#include "ui_kayttaja.h"
#include <QDebug>

Kayttaja::Kayttaja(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Kayttaja)
{
    ui->setupUi(this);
    connect(ui->nappiLuotto,&QPushButton::clicked,this,&Kayttaja::kayttajaButtonHandler);
    connect(ui->nappiNosto,&QPushButton::clicked,this,&Kayttaja::kayttajaButtonHandler);
    connect(ui->nappiSaldo,&QPushButton::clicked,this,&Kayttaja::kayttajaButtonHandler);
    connect(ui->nappiTilitapahtumat,&QPushButton::clicked,this,&Kayttaja::kayttajaButtonHandler);
    connect(ui->nappiUlos,&QPushButton::clicked,this,&Kayttaja::kayttajaButtonHandler);
}

Kayttaja::~Kayttaja()
{
    delete ui;
}

void Kayttaja::kayttajaButtonHandler()
{
    QPushButton* button=qobject_cast<QPushButton*>(sender());
    if (button->objectName()=="nappiLuotto"){ //Very cool if else hell here since switches can't handle non-integers. We could do fuckery to make the names into numbers without this, but I'm unsure if it would even increase performance.
        qDebug()<<"nappiLuotto";
    }else if (button->objectName()=="nappiNosto"){
        qDebug()<<"nappiNosto";
    }else if (button->objectName()=="nappiSaldo"){
        qDebug()<<"nappiSaldo";
    }else if (button->objectName()=="nappiTilitapahtumat"){
        qDebug()<<"nappiTilitapahtumat";
    }else if (button->objectName()=="nappiUlos"){
        qDebug()<<"nappiUlos";
    }else{
        qCritical()<<"ERROR: Button not found by buttonHandler.";
    }
}

void Kayttaja::KayttajaHandleCardNumber(QString cardNumber)
{
    this->KayttajaCardNumber = cardNumber;
    qDebug()<<"kayttaja handleCardNumber"<<KayttajaCardNumber;
}
