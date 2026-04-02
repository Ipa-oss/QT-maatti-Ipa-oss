#include "kayttaja.h"
#include "ui_kayttaja.h"
#include <QDebug>

Kayttaja::Kayttaja(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Kayttaja)
{
    ui->setupUi(this);
    /*pRestAPI = new RestAPI();
     * etunimi = pRestAPI->getEtunimi(cardNumber);
     * sukunimi = pRestAPI->getSukunimi(cardNumber);*/
    ui->enimi->setText(etunimi);
    ui->snimi->setText(sukunimi);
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
    this->hide();
    if (button->objectName()=="nappiLuotto"){ //Very cool if else hell here since switches can't handle non-integers. We could do fuckery to make the names into numbers without this, but I'm unsure if it would even increase performance.
        pNostoUi = new NostoUi(nullptr,true);
        pNostoUi->show();
        this->show(); //Ei toimi.
    }else if (button->objectName()=="nappiNosto"){
        pNostoUi = new NostoUi(nullptr,false);
        pNostoUi->show();
        this->show();
    }else if (button->objectName()=="nappiSaldo"){
        pSaldoUi = new SaldoUi();
        pSaldoUi->show();
        this->show();
    }else if (button->objectName()=="nappiTilitapahtumat"){
        pTilitapahtumat = new Tilitapahtumat();
        pTilitapahtumat->show();
        this->show();
    }else if (button->objectName()=="nappiUlos"){ //Separate if?
        delete this; //ABSOLUTE CINEMA
    }else{
        qCritical()<<"ERROR: Button not found by buttonHandler.";
        this->show();
    }
}

void Kayttaja::KayttajaHandleCardNumber(QString cardNumber)
{
    this->KayttajaCardNumber = cardNumber;
    qDebug()<<"kayttaja handleCardNumber"<<KayttajaCardNumber;
}
