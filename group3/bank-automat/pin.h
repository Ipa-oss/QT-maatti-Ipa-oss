#ifndef PIN_H
#define PIN_H

#include <QWidget>
#include <QByteArray>
#include <QTimer>
#include "kayttaja.h"
#include "restapi.h"

namespace Ui {
class Pin;
}

class Pin : public QWidget
{
    Q_OBJECT

public:
    explicit Pin(QWidget *parent = nullptr);
    ~Pin();
signals:
    void sendCardNumber(QString);
    void sendToken(QString);
    void korttiLukittu();
public slots:
    void handleCardNumber(QByteArray);
    void pinTimeout();
    void Phide();
private slots:
    void pinNumberButtonHandler();
    void pinOperationButtonHandler();
    void pinTimer();
    //void Phide();
private:
    Ui::Pin *ui;
    QString pinNumber=""; //Tähän tallennetaan pin-koodi.
    QString pinLength=""; //Tähän tallennetaan pin-koodin pituus *-merkkeinä line-edittiä varten.
    Kayttaja* pKayttaja = nullptr;
    RestApi *pRestApi;
    QString card;
    //Debug code
    //QString card = "06000640F7";
    int loginKerrat;
    short pinTime;
    QTimer *pPinQTimer;
};

#endif // PIN_H
