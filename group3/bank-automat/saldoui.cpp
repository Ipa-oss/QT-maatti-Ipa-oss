#include "saldoui.h"
#include "ui_saldoui.h"

saldoui::saldoui(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::saldoui)
{
    ui->setupUi(this);
}

saldoui::~saldoui()
{
    delete ui;
}
