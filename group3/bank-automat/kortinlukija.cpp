#include "kortinlukija.h"
#include <QDebug>


Kortinlukija::Kortinlukija(QObject *parent):QObject(parent)
{
    qDebug("Reader luotu");
    port = new QSerialPort(this);
}

Kortinlukija::~Kortinlukija()
{

}

void Kortinlukija::readInfo()
{
    const auto serialPortInfos = QSerialPortInfo::availablePorts();
    for (const QSerialPortInfo &portInfo : serialPortInfos) {
        usedPort = portInfo.portName();
    }
}

bool Kortinlukija::open()
{
    bool returnValue = false;
    port->setPortName(usedPort);
    returnValue = port->open(QIODeviceBase::ReadOnly);
    if (returnValue == true){
        connect(port,&QSerialPort::readyRead,this,&Kortinlukija::handleInterrupt);
    }
    return returnValue;
}

void Kortinlukija::handleInterrupt()
{
    static QByteArray buffer;
    QByteArray luettu = port->readAll();

    buffer.append(luettu);
    if(buffer.contains('\n')){
        buffer.replace("\r","");
        buffer.replace("\n","");
        buffer.replace("-","");
        buffer.replace(">","");
        emit sendSerialData(buffer);
        buffer = "";
    }
}
