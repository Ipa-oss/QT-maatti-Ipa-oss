#include "nostoui.h"
#include "ui_nostoui.h"

NostoUi::NostoUi(QWidget *parent,bool luottoNosto)
    : QWidget(parent)
    , ui(new Ui::NostoUi)
{
    ui->setupUi(this);
    nostoTyyppi=luottoNosto;
}

NostoUi::~NostoUi()
{
    delete ui;
}

void NostoUi::nostoButtonHandler()
{

}
