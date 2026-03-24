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
        qDebug() << "\n"
                 << "Port:" << portInfo.portName() << "\n"
                 << "Location:" << portInfo.systemLocation() << "\n"
                 << "Description:" << portInfo.description() << "\n"
                 << "Manufacturer:" << portInfo.manufacturer() << "\n"
                 << "Serial number:" << portInfo.serialNumber() << "\n"
                 << "Vendor Identifier:"
                 << (portInfo.hasVendorIdentifier()
                         ? QByteArray::number(portInfo.vendorIdentifier(), 16)
                         : QByteArray()) << "\n"
                 << "Product Identifier:"
                 << (portInfo.hasProductIdentifier()
                         ? QByteArray::number(portInfo.productIdentifier(), 16)
                         : QByteArray());
    }
}

bool Kortinlukija::open()
{
    bool returnValue = false;
    port->setPortName("COM3");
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
        qDebug()<<(QString::fromUtf8(buffer));
        emit sendSerialData(buffer);
        buffer = "";
    }
}
