#include "nostoui.h"
#include "ui_nostoui.h"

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

void NostoUi::setupNosto(QString tilinumero, QString saldo, QString nostoLuottoraja, QString recievedToken)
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
    emit nostoResetTimer();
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
    }else if (button->objectName()=="nappiOK"){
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
        delete this;
    }else{
        qCritical()<<"ERROR: Button not found by buttonHandler.";
    }
}
