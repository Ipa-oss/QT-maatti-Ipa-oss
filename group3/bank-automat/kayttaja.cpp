#include "kayttaja.h"
#include "ui_kayttaja.h"

Kayttaja::Kayttaja(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Kayttaja)
{
    ui->setupUi(this);
}

Kayttaja::~Kayttaja()
{
    delete ui;
}

void Kayttaja::kayttajaButtonHandler()
{

}
