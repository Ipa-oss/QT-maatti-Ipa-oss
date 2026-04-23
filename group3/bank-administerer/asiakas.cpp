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

void Asiakas::setupAsiakas(QString recievedToken, QString operation)
{
    token=recievedToken;
    if(operation == "cAsiakas"){
        this->setWindowTitle("Luo uusi asiakas");
    }else if(operation == "dAsiakas"){
        this->setWindowTitle("Poista asiakas");
    }else if(operation == "eAsiakas"){
        this->setWindowTitle("Muokkaa asiakkaan tietoja");
    }else if(operation == "sAsiakas"){
        this->setWindowTitle("Etsi asiakas");
    }
}
