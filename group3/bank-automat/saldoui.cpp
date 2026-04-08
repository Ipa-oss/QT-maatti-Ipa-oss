#include "saldoui.h"
#include "ui_saldoui.h"

SaldoUi::SaldoUi(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::SaldoUi)
{
    ui->setupUi(this);
    connect(ui->palaa,&QPushButton::clicked,this,&SaldoUi::saldoButtonHandler);
}

SaldoUi::~SaldoUi()
{
    delete ui;
}

void SaldoUi::saldoUiSetTexts(QString saldo, QString luotto, QString luottoraja)
{
    if (luottoraja==""){
        ui->luotto->hide();
        ui->luottoLabel->hide();
        ui->luottoraja->hide();
        ui->luottorajaLabel->hide();
    }else if (saldo==""){
        ui->saldo->hide();
        ui->saldoLabel->hide();
    }
    saldo.append("€");
    luotto.append("€");
    luottoraja.append("€");
    ui->luottoraja->setText(luottoraja);
    ui->luotto->setText(luotto);
    ui->saldo->setText(saldo);
}

void SaldoUi::saldoButtonHandler() //Tää on sinänsä vähän tyhmä kun tuossa on yks nappi vaan.
{
    delete this;
}