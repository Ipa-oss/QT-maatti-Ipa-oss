#ifndef KAYTTAJA_H
#define KAYTTAJA_H

#include <QWidget>
#include <QEventLoop>
#include "tilitapahtumat.h"
#include "saldoui.h"
#include "nostoui.h"
#include "restapi.h"

namespace Ui {
class Kayttaja;
}

class Kayttaja : public QWidget
{
    Q_OBJECT

public:
    explicit Kayttaja(QWidget *parent = nullptr);
    ~Kayttaja();
private slots:
    void kayttajaButtonHandler();
private:
    Ui::Kayttaja *ui;
    Tilitapahtumat* pTilitapahtumat = nullptr;
    SaldoUi* pSaldoUi = nullptr;
    NostoUi* pNostoUi = nullptr;
    RestApi* pRestAPI = nullptr;
    QString etunimi = "Etunimi";
    QString sukunimi = "Sukunimi";
    int asiakasID = 1; //Tämä voisi olla myös public ja pin.uissa voitaisiin silloin asettaa tälle arvo.
};

#endif // KAYTTAJA_H
