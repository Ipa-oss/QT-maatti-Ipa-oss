#ifndef PIN_H
#define PIN_H

#include <QWidget>
#include <QByteArray>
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
public slots:
    void handleCardNumber(QByteArray);
private slots:
    void pinNumberButtonHandler();
    void pinOperationButtonHandler();
private:
    Ui::Pin *ui;
    QString pinNumber; //Tähän tallennetaan pin-koodi.
    QString pinLength; //Tähän tallennetaan pin-koodin pituus *-merkkeinä line-edittiä varten.
    QString hash = "0000"; //Tähän tallennetaan RestAPI:n hashaama pin-koodi. Alustettu 0000 debuggausta varten.
    QString correctHash = "0000"; //Tähän tallennetaan tietokannasta haettu pin-koodi. -//-
    Kayttaja* pKayttaja = nullptr;
    RestApi *pRestApi;
    QString card;
    int loginKerrat;
};

#endif // PIN_H
