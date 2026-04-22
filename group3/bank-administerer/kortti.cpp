#include "kortti.h"
#include "ui_kortti.h"
#include <QDebug>

Kortti::Kortti(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Kortti)
{
    ui->setupUi(this);
    pKortinlukija = new Kortinlukija(this);
    pKortinlukija->readInfo();
    connect(pKortinlukija,&Kortinlukija::sendSerialData,this,&Kortti::handleCardNumber);
    pKortinlukija->open();
    connect(ui->lisaaKortti,&QPushButton::clicked,this,&Kortti::kortiButtonHandler);
    connect(ui->takasin,&QPushButton::clicked,this,&::Kortti::takasinButtonHandler);
    pRestApi = new RestApi();
    ui->comboBox->addItem("Credit 1");
    ui->comboBox->addItem("Debit 1");
}

Kortti::~Kortti()
{
    delete ui;
}

void Kortti::setToken(QString recievedToken)
{
    token=recievedToken;
}

void Kortti::handleCardNumber(QByteArray cardNumber)
{
    card = QString::fromUtf8(cardNumber);
    ui->korttiNumero->setText(card);
}

void Kortti::kortiButtonHandler()
{
    qDebug()<< "Valittu tili: " << ui->comboBox->currentText();
    QString tili = ui->comboBox->currentText();
    int tiliNumero = tili.toInt();
    QString secCode = ui->secCodeLineEdit->text();
    int intSecCode = secCode.toInt();
    QString pin = ui->pinLineEdit->text();
    int intPin = pin.toInt();
    qDebug()<< "secCode: "<< intSecCode;
    qDebug()<< "Pin: " << intPin;
    //pRestApi->createKorttin(card, idAsiakas, intSecCode, tiliNumero, intPin, token);
}

void Kortti::takasinButtonHandler()
{
    this->hide();
}
