#include "tili.h"
#include "ui_tili.h"
#include <QDebug>

tili::tili(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::tili)
{
    pRestApi = new RestApi();
    ui->setupUi(this);
    connect(ui->lisaaTili,&QPushButton::clicked,this,&tili::lisaaTiliButtonHandler);
    connect(ui->takaisin,&QPushButton::clicked,this,&tili::takaisinButtonHandler);
}

tili::~tili()
{
    delete ui;
}

void tili::setToken(QString recievedToken)
{
    token=recievedToken;
}

void tili::lisaaTiliButtonHandler()
{
    QString luotto = ui->luotto->text();
    int intLuotto = luotto.toInt();
    QString saldo = ui->saldo->text();
    int intSaldo = saldo.toInt();
    qDebug()<< "luotto: " << intLuotto;
    qDebug()<< "saldo: " << intSaldo;
    if(luotto == ""){
        if (saldo == "" || intSaldo < 0){
            ui->ylaLabel->setText("Saldo ei voi olla tyhjä.");
        }
        else{
            ui->ylaLabel->setText("Tili luotu.");
            intLuotto = 0;
            //pRestApi->createTili(idAsiakas, intSaldo, intLuotto, token);
        }
    }
    else{
        if (intLuotto <= 0){
            ui->ylaLabel->setText("Luottoraja ei voi olla 0.");
        }
        else if (saldo == "" || intSaldo < 0){
            ui->ylaLabel->setText("Saldo ei voi olla tyhjä.");
        }
        else{
            ui->ylaLabel->setText("Tili luotu.");
            //pRestApi->createTili(idAsiakas, intSaldo, intLuotto, token);
        }
    }
}

void tili::takaisinButtonHandler()
{
    this->hide();
}
