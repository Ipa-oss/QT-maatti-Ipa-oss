#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    pKortinlukija = new Kortinlukija(this);
    pPin = new Pin(this);
    //pPin->hide();
    pKortinlukija->readInfo();
    connect(pKortinlukija,&Kortinlukija::sendSerialData,this,&MainWindow::handleCardNumber);
    connect(pKortinlukija,&Kortinlukija::sendSerialData,pPin,&Pin::handleCardNumber);
    connect(pPin,&Pin::korttiLukittu,this,&MainWindow::KorttiLukossa);
    pKortinlukija->open();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::handleCardNumber(QByteArray cardNumber) //Eikö tää voi olla void(void)?
{
    pPin->show();
}

void MainWindow::KorttiLukossa()
{
    ui->label->setText("Kortti lukittu");
}
