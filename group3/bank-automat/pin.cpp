#include "pin.h"
#include "ui_pin.h"

Pin::Pin(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Pin)
{
    ui->setupUi(this);
    connect(ui->nappi0,&QPushButton::clicked,this,&Pin::pinNumberButtonHandler);
    connect(ui->nappi1,&QPushButton::clicked,this,&Pin::pinNumberButtonHandler);
    connect(ui->nappi2,&QPushButton::clicked,this,&Pin::pinNumberButtonHandler);
    connect(ui->nappi3,&QPushButton::clicked,this,&Pin::pinNumberButtonHandler);
    connect(ui->nappi4,&QPushButton::clicked,this,&Pin::pinNumberButtonHandler);
    connect(ui->nappi5,&QPushButton::clicked,this,&Pin::pinNumberButtonHandler);
    connect(ui->nappi6,&QPushButton::clicked,this,&Pin::pinNumberButtonHandler);
    connect(ui->nappi7,&QPushButton::clicked,this,&Pin::pinNumberButtonHandler);
    connect(ui->nappi8,&QPushButton::clicked,this,&Pin::pinNumberButtonHandler);
    connect(ui->nappi9,&QPushButton::clicked,this,&Pin::pinNumberButtonHandler);
    connect(ui->nappiOK,&QPushButton::clicked,this,&Pin::pinOperationButtonHandler);
    connect(ui->backSpace,&QPushButton::clicked,this,&Pin::pinOperationButtonHandler);
}

Pin::~Pin()
{
    delete ui;
}

void Pin::pinNumberButtonHandler()
{
    QPushButton* button=qobject_cast<QPushButton*>(sender());
    pinNumber.append(button->text());
    pinLength.append("*");
    ui->pinNaytto->setText(pinLength);
    qDebug()<<pinNumber;
    //Tähän pin-rajaus neljään numeroon if-lausella, jos sellainen tarvitaan.
}

void Pin::pinOperationButtonHandler()
{
    QPushButton* button=qobject_cast<QPushButton*>(sender());
    if (button->objectName()=="backSpace"){
        pinNumber.removeLast();
        pinLength.removeLast();
        ui->pinNaytto->setText(pinLength);
    }else if (button->objectName()=="nappiOK"){
        //Lähetä pin RestAPIin.
        qDebug()<<"OK-nappia painettu.";
    }else{
        qCritical()<<"ERROR: Button not found by buttonHandler."; //QErrorMessage luokalla voidaan tehdä error popup.
    }
}
