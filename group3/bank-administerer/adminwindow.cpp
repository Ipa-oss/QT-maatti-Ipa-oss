#include "adminwindow.h"
#include "ui_adminwindow.h"

adminwindow::adminwindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::adminwindow)
{
    ui->setupUi(this);
}

adminwindow::~adminwindow()
{
    delete ui;
}

void adminwindow::setupAdmin(QString recievedToken, QString button)
{
    token=recievedToken;
    if(button == "dAdmin"){
        this->setWindowTitle("Poista admin-tili");
    }else if(button == "cAdmin"){
        this->setWindowTitle("Luo uusi admin-tili");
    }else if(button == "changePass"){
        this->setWindowTitle("Vaihda admin-tilin salasanaa");
    }
}
