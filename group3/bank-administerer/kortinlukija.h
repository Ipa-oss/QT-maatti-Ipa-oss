#ifndef KORTINLUKIJA_H
#define KORTINLUKIJA_H

#include <QObject>
#include <QtSerialPort>
#include <QByteArray>

class Kortinlukija : public QObject
{
    Q_OBJECT
public:
    Kortinlukija(QObject * parent = nullptr);
    ~Kortinlukija();
    void readInfo();
    bool open();

signals:
    void sendSerialData(QByteArray);

private slots:
    void handleInterrupt();

private:
    QSerialPort * port;
    QString usedPort;
};

#endif // KORTINLUKIJA_H
