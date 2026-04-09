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
public slots:
    void KayttajaHandleCardNumber(QString,QString);
private slots:
    void kayttajaButtonHandler();
    void saldoFetchHandler(QString,QString,QString);
    void recheckSaldo();
private:
    Ui::Kayttaja *ui;
    Tilitapahtumat* pTilitapahtumat = nullptr;
    SaldoUi* pSaldoUi = nullptr;
    NostoUi* pNostoUi = nullptr;
    RestApi* pRestAPI = nullptr;
    QString etunimi = "Etunimi";
    QString sukunimi = "Sukunimi";
    int asiakasID = 0;
    QString kayttajaToken = "";
    QString tilinSaldo = "";
    QString luottoraja = "";
    QString luottotilinSaldo = "";
    int luottotiliIndex = 0;
    bool yksiTili = false;
    QString KayttajaCardNumber = "";
    QString nostoTiliId="";
    QString luottoTiliId="";
};

#endif // KAYTTAJA_H
