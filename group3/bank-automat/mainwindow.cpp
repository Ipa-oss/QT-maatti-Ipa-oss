#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    pKortinlukija = new Kortinlukija(this);
    pPin = new Pin(this);
    pKortinlukija->readInfo();
    connect(pKortinlukija,&Kortinlukija::sendSerialData,this,&MainWindow::handleCardNumber);
    connect(pKortinlukija,&Kortinlukija::sendSerialData,pPin,&Pin::handleCardNumber);
    pKortinlukija->open();
    //Debuggaamista varten:
    //pPin = new Pin();
    //pPin->show();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::handleCardNumber(QByteArray cardNumber)
{
    pPin->show();
    this->hide();
}
