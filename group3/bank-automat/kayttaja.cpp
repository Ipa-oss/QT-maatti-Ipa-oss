#include "kayttaja.h"
#include "ui_kayttaja.h"
#include <QDebug>

Kayttaja::Kayttaja(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Kayttaja)
{
    ui->setupUi(this);
    pRestAPI = new RestApi();
    pKayttajaQTimer = new QTimer(this);
    ui->enimi->setText(etunimi);
    ui->snimi->setText(sukunimi);
    connect(ui->nappiLuotto,&QPushButton::clicked,this,&Kayttaja::kayttajaButtonHandler);
    connect(ui->nappiNosto,&QPushButton::clicked,this,&Kayttaja::kayttajaButtonHandler);
    connect(ui->nappiSaldo,&QPushButton::clicked,this,&Kayttaja::kayttajaButtonHandler);
    connect(ui->nappiTilitapahtumat,&QPushButton::clicked,this,&Kayttaja::kayttajaButtonHandler);
    connect(ui->nappiUlos,&QPushButton::clicked,this,&Kayttaja::kayttajaButtonHandler);
    connect(pRestAPI,&RestApi::korttiChecker,this,&Kayttaja::saldoFetchHandler);
    connect(pKayttajaQTimer,&QTimer::timeout,this,&Kayttaja::kayttajaTimeout);
}

Kayttaja::~Kayttaja()
{
    delete pRestAPI;
    pRestAPI=nullptr;
    delete ui;
}

void Kayttaja::kayttajaButtonHandler()
{
    QPushButton* button=qobject_cast<QPushButton*>(sender());
    resetKayttajaTimer();
    if (button->objectName()=="nappiLuotto"){ //Very cool if else hell here since switches can't handle non-integers. We could do fuckery to make the names into numbers without this, but I'm unsure if it would even increase performance.
        pNostoUi = new NostoUi(this);
        connect(pNostoUi,&NostoUi::destroyed,this,&Kayttaja::recheckSaldo);
        connect(pNostoUi,&NostoUi::nostoResetTimer,this,&Kayttaja::resetKayttajaTimer);
        pNostoUi->setupNosto(luottoTiliId,luottotilinSaldo,luottoraja,kayttajaToken);
        pNostoUi->show();
    }else if (button->objectName()=="nappiNosto"){
        pNostoUi = new NostoUi(this);
        connect(pNostoUi,&NostoUi::destroyed,this,&Kayttaja::recheckSaldo);
        connect(pNostoUi,&NostoUi::nostoResetTimer,this,&Kayttaja::resetKayttajaTimer);
        pNostoUi->setupNosto(nostoTiliId,tilinSaldo,"",kayttajaToken);
        pNostoUi->show();
    }else if (button->objectName()=="nappiSaldo"){
        pSaldoUi = new SaldoUi(this);
        connect(pSaldoUi,&SaldoUi::destroyed,this,&Kayttaja::resetKayttajaTimer);
        if (yksiTili==true && luottoraja!=""){
            pSaldoUi->saldoUiSetTexts("",luottotilinSaldo,luottoraja);
        }else{
            pSaldoUi->saldoUiSetTexts(tilinSaldo,luottotilinSaldo,luottoraja);
        }
        pSaldoUi->show();
    }else if (button->objectName()=="nappiTilitapahtumat"){
        pTilitapahtumat = new Tilitapahtumat(this);
        connect(pTilitapahtumat,&Tilitapahtumat::tilitapahtumatResetTimer,this,&Kayttaja::resetKayttajaTimer);
        pTilitapahtumat->tilitapahtumatSetToken(kayttajaToken);
        pTilitapahtumat->show();
    }else if (button->objectName()=="nappiUlos"){
        delete this; //ABSOLUTE CINEMA
    }else{
        qCritical()<<"ERROR: Button not found by buttonHandler.";
    }
}

void Kayttaja::kayttajaSetup(QString token)
{
    kayttajaToken=token;
    QString stringAsiakasID = pRestAPI->kortti("idAsiakas",kayttajaToken);
    asiakasID = stringAsiakasID.toInt();
    etunimi = pRestAPI->asiakkaat_by_id(asiakasID,"Etunimi",kayttajaToken);
    sukunimi = pRestAPI->asiakkaat_by_id(asiakasID,"Sukunimi",kayttajaToken);
    if (etunimi != "" && sukunimi != ""){
        ui->enimi->setText(etunimi);
        ui->snimi->setText(sukunimi);
    }
    if (etunimi.length()>15 || sukunimi.length()>15){
        QFont enimifont = ui->enimi->font();
        QFont snimifont = ui->snimi->font();
        enimifont.setPointSize(13);
        snimifont.setPointSize(13);
        ui->enimi->setFont(enimifont);
        ui->snimi->setFont(snimifont);
    }
    pRestAPI->get_tilitiedot("Tilinumero",kayttajaToken);
    pRestAPI->get_tilitiedot("Luottoraja",kayttajaToken);
    pRestAPI->get_tilitiedot("Saldo",kayttajaToken);
    this->show();
    pKayttajaQTimer->start(1000);
}

void Kayttaja::kayttajaTimeout()
{
    kayttajaTime--;
    if (kayttajaTime==0){
        pKayttajaQTimer->stop();
        delete this;
    }
}

void Kayttaja::resetKayttajaTimer()
{
    kayttajaTime=30;
}

void Kayttaja::saldoFetchHandler(QString column,QString value1,QString value2)
{
    qDebug()<<value1<<value2;
    if (column == "Luottoraja"){
        if (value1!="0"){
            luottoraja=value1;
            luottotiliIndex=1;
        }else if (value2!="0"){
            luottoraja=value2;
            luottotiliIndex=2;
        }
    }else if (column == "Saldo"){
        switch (luottotiliIndex){
            case 0:
                qDebug()<<"luotto";
                ui->nappiLuotto->setDisabled(true);
                tilinSaldo=value1;
                break;
            case 1:
                luottotilinSaldo=value1;
                tilinSaldo=value2;
                if (idSwapped==false){
                    luottoTiliId.swap(nostoTiliId); //Genious, thx Qt.
                    idSwapped=true;
                }
                break;
            case 2:
                luottotilinSaldo=value2;
                tilinSaldo=value1;
                break;
            default:
                break;
        }
        if (yksiTili==true && luottotiliIndex==1){
            ui->nappiNosto->setDisabled(true);
        }
        qDebug()<<nostoTiliId<<luottoTiliId;
    }else if (column == "Tilinumero"){
        nostoTiliId=value1;
        if (value1 == "0" || value2 == "0"){
            yksiTili=true;
        }else{
            luottoTiliId=value2;
        }
        qDebug()<<nostoTiliId<<luottoTiliId;
    }
}

void Kayttaja::recheckSaldo()
{
    pRestAPI->get_tilitiedot("Saldo",kayttajaToken);
}
