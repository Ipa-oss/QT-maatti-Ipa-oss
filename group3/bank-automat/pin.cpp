#include "pin.h"
#include "ui_pin.h"
#include <QDebug>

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
        qDebug()<<"ok nappi painettu";
        pRestApi = new RestApi();
        qDebug()<<"kortti:" << card;
        pRestApi->kortinPin(card,pinNumber);
        connect(pRestApi, &RestApi::pinChecked,[&](bool oikeaPin){ //vastaanottaa signaalin.
            if(oikeaPin == true){
                qDebug()<<"oikea pin";
                pKayttaja = new Kayttaja(this);
                connect(pKayttaja,&Kayttaja::destroyed,this,&Pin::hide); //Tähän oma funktio joka piilottaa pin uin ja nollaa muuttujat pin uin manuaalisesti
                pKayttaja->show();
                connect(this, &Pin::sendCardNumber,pKayttaja,&Kayttaja::KayttajaHandleCardNumber);
                emit sendCardNumber(card);
            }
            else{
                loginKerrat++;
                qDebug()<<"login kerrat: "<<loginKerrat;
                ui->label->setText("Väärä pin");
                pinNumber.clear();
                pinLength.clear();
                ui->pinNaytto->clear();
                if(loginKerrat >= 4){
                    qDebug()<<"kortti lukossa";
                    delete this;
                }
            }
        });
        //Lähetä pin RestAPIin.
        /*pRestAPI = new RestAPI(this);
        hash = pRestAPI->calculateHash(pinNumber);
        correctHash = pRestAPI->getHash(cardNumber);*/
        /*if (hash==""){
            qCritical()<<"ERROR: Password hashing failed.";
        }else if (correctHash==""){
            qCritical()<<"ERROR: Failed to get hash from RestAPI.";
        }else if (hash==correctHash){
            pKayttaja = new Kayttaja();
            this->hide();
            pKayttaja->show();
        }else{
            pinNumber.clear();
            pinLength.clear();
            ui->pinNaytto->setText("Väärä Pin.");
        }*/
    }else{
        qCritical()<<"ERROR: Button not found by buttonHandler."; //QErrorMessage luokalla voidaan tehdä error popup.
    }
}
