#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    pKortinlukija = new Kortinlukija(this);
    pPin = new Pin(this);
    pPin->hide();
    pKortinlukija->readInfo();
    connect(pKortinlukija,&Kortinlukija::sendSerialData,this,&MainWindow::handleCardNumber);
    connect(pKortinlukija,&Kortinlukija::sendSerialData,pPin,&Pin::handleCardNumber);
    connect(pPin,&Pin::korttiLukittu,this,&MainWindow::KorttiLukossa);
    pKortinlukija->open();
    //Debuggaamista varten:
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
    pPin->show();
}

void MainWindow::KorttiLukossa()
{
    ui->label->setText("Kortti lukittu");
}
