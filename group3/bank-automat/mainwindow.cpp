#include "mainwindow.h"
#include "ui_mainwindow.h"
//#include "restapi.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    pKortinlukija = new Kortinlukija(this);
    pPin = new Pin();
    pKortinlukija->readInfo();
    connect(pKortinlukija,&Kortinlukija::sendSerialData,this,&MainWindow::handleCardNumber);
    connect(pKortinlukija,&Kortinlukija::sendSerialData,pPin,&Pin::handleCardNumber);
    pKortinlukija->open();
    //Debuggaamista varten:
    //pPin = new Pin();
    //pPin->show();
    /*RestApi http;
    QString temp = http.get_saldo("1213", "Saldo");
    bool temp = http.put_saldo("2", 50);
    QString temp = http.kortti("1212", "idKortti");
    qDebug() << temp;*/
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::handleCardNumber(QByteArray cardNumber)
{
    QString card = QString::fromUtf8(cardNumber);
    pPin->show();
    this->hide();
    qDebug()<<"mainwindow handleCardNumber = "<<card;
}
