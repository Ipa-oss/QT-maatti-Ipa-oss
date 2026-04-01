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

void SaldoUi::saldoButtonHandler() //Tää on sinänsä vähän tyhmä kun tuossa on yks nappi vaan.
{
    qDebug()<<"SaldoUi.hide();";
    //Nollataan muuttujat, ehkä.
}
