#include "kayttaja.h"
#include "ui_kayttaja.h"
#include <QDebug>

Kayttaja::Kayttaja(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Kayttaja)
{
    ui->setupUi(this);
    pRestAPI = new RestApi();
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
    bool deleteFlag = false;
    if (button->objectName()=="nappiLuotto"){ //Very cool if else hell here since switches can't handle non-integers. We could do fuckery to make the names into numbers without this, but I'm unsure if it would even increase performance.
        pNostoUi = new NostoUi(this,true);
        pNostoUi->show();
    }else if (button->objectName()=="nappiNosto"){
        pNostoUi = new NostoUi(this,false);
        pNostoUi->show();
    }else if (button->objectName()=="nappiSaldo"){
        pSaldoUi = new SaldoUi(this);
        pSaldoUi->show();
    }else if (button->objectName()=="nappiTilitapahtumat"){
        pTilitapahtumat = new Tilitapahtumat(this);
        pTilitapahtumat->show();
    }else if (button->objectName()=="nappiUlos"){
        delete this;
    }else{
        qCritical()<<"ERROR: Button not found by buttonHandler.";
    }
    //Process events might be good to implement a really simple timer.
}

void Kayttaja::KayttajaHandleCardNumber(QString cardNumber)
{
    this->KayttajaCardNumber = cardNumber;
    qDebug()<<"kayttaja handleCardNumber"<<KayttajaCardNumber;
}

void Kayttaja::kayttajaHandleAsiakas(QString token)
{
    QString stringAsiakasID = pRestAPI->kortti(KayttajaCardNumber,"idAsiakas", token);
    asiakasID = stringAsiakasID.toInt();
    etunimi = pRestAPI->kaikki_asiakkaat(asiakasID,"Etunimi", token);
    sukunimi = pRestAPI->kaikki_asiakkaat(asiakasID,"Sukunimi", token);
    if (etunimi != "" && sukunimi != ""){
        ui->enimi->setText(etunimi);
        ui->snimi->setText(sukunimi);
    }
}
