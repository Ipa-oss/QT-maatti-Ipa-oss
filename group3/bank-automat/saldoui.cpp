#include "saldoui.h"
#include "ui_saldoui.h"

saldoui::saldoui(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::saldoui)
{
    ui->setupUi(this);
    connect(ui->palaa,&QPushButton::clicked,this,&saldoui::saldoButtonHandler);
}

saldoui::~saldoui()
{
    delete ui;
}

void saldoui::saldoButtonHandler() //Tää on sinänsä vähän tyhmä kun tuossa on yks nappi vaan.
{
    qDebug()<<"saldoui.hide();";
    //Nollataan muuttujat, ehkä.
}
