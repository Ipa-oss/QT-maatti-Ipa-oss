#include "pin.h"
#include "ui_pin.h"
#include <QDebug>

Pin::Pin(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Pin)
{
    ui->setupUi(this);
    pPinQTimer = new QTimer(this);
    connect(pPinQTimer, &QTimer::timeout, this, &Pin::pinTimer);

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
    //Debuggaamista varten
    //pKayttaja = new Kayttaja(this);
    //pKayttaja->show();
}

Pin::~Pin()
{
    delete ui;
}

void Pin::handleCardNumber(QByteArray cardNumber)
{
    loginKerrat = 0;
    this->card = QString::fromUtf8(cardNumber);
    qDebug()<<"pin handleCardNumber " << card;
    pinTime = 10;
    pPinQTimer->start(1000);
}

void Pin::pinTimeout()
{
    if(pinTime == 0){
        pPinQTimer->stop();
        this->hide();
    }
}

void Pin::pinTimer()
{
    pinTime--;
    pinTimeout();
    qDebug()<<"pin timer:" << pinTime;
}

void Pin::Phide()
{
    pPinQTimer->stop();
    pinTime = 10;
    qDebug()<<"pinTime: "<<pinTime;
    loginKerrat = 0;
    qDebug()<<"loginKerrat: "<<loginKerrat;
    pinNumber.clear();
    pinLength.clear();
    ui->pinNaytto->clear();
}

void Pin::pinNumberButtonHandler()
{
    QPushButton* button=qobject_cast<QPushButton*>(sender());
    if (ui->pinNaytto->text()=="Väärä Pin."){
        ui->pinNaytto->clear();
    }
    pinNumber.append(button->text());
    pinLength.append("*");
    ui->pinNaytto->setText(pinLength);
    pinTime = 10;
    qDebug()<<pinNumber;
    //Tähän pin-rajaus neljään numeroon if-lausella, jos sellainen tarvitaan.
}

void Pin::pinOperationButtonHandler()
{
    QPushButton* button=qobject_cast<QPushButton*>(sender());
    if (button->objectName()=="backSpace"){
        pinNumber.removeLast();
        pinLength.removeLast();
        pinTime = 10;
        ui->pinNaytto->setText(pinLength);
    }else if (button->objectName()=="nappiOK"){
        pinTime = 10;
        qDebug()<<"ok nappi painettu";
        pRestApi = new RestApi();
        qDebug()<<"kortti:" << card;
        QString token = pRestApi->login(card,pinNumber);
        qDebug()<<"token: "<<token;
        if (token == ""){
            loginKerrat++;
            qDebug()<<"login kerrat: "<<loginKerrat;
            ui->label->setText("Väärä pin");
            pinNumber.clear();
            pinLength.clear();
            ui->pinNaytto->clear();
            if(loginKerrat >= 4){
                Pin::Phide(); //Tähän kans kutsu samaan custom hide funktioon.
                emit korttiLukittu();
                this->hide();
                qDebug()<<"kortti lukossa";
            }
        }
        else{
            qDebug()<<"oikea pin";
            pKayttaja = new Kayttaja(this);
            Pin::Phide();
            //connect(pKayttaja,&Kayttaja::destroyed,this,&Pin::Phide); //Tähän oma funktio joka piilottaa pin uin ja nollaa pin uin muuttujat manuaalisesti
            connect(this, &Pin::sendToken,pKayttaja,&Kayttaja::kayttajaHandleAsiakas);
            connect(this, &Pin::sendCardNumber,pKayttaja,&Kayttaja::KayttajaHandleCardNumber);
            emit sendCardNumber(card);
            emit sendToken(token);
            pKayttaja->show();
            //connect(pKayttaja,&Kayttaja::destroyed,this,&Pin::Phide);
        }
        /*pRestApi->kortinPin(card,pinNumber);
        connect(pRestApi, &RestApi::pinChecked,[&](bool oikeaPin){ //vastaanottaa signaalin.
            if(oikeaPin == true){
                qDebug()<<"oikea pin";
                pKayttaja = new Kayttaja(this);
                connect(pKayttaja,&Kayttaja::destroyed,this,&Pin::Phide); //Tähän oma funktio joka piilottaa pin uin ja nollaa pin uin muuttujat manuaalisesti
                connect(this, &Pin::sendCardNumber,pKayttaja,&Kayttaja::KayttajaHandleCardNumber);
                emit sendCardNumber(card);
                pKayttaja->show();
            }
            else{
                loginKerrat++;
                qDebug()<<"login kerrat: "<<loginKerrat;
                ui->label->setText("Väärä pin");
                pinNumber.clear();
                pinLength.clear();
                ui->pinNaytto->clear();
                if(loginKerrat >= 4){
                    Pin::Phide(); //Tähän kans kutsu samaan custom hide funktioon.
                    //pPinQTimer->stop();
                    qDebug()<<"kortti lukossa";
                }
            }
        });*/
    }else{
        qCritical()<<"ERROR: Button not found by buttonHandler."; //QErrorMessage luokalla voidaan tehdä error popup.
    }
}
