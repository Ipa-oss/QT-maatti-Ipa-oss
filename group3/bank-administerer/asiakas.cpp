#include "asiakas.h"
#include "ui_asiakas.h"

Asiakas::Asiakas(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Asiakas)
{
    ui->setupUi(this);
}

Asiakas::~Asiakas()
{
    delete ui;
}
