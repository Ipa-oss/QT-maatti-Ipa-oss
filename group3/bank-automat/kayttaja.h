#ifndef KAYTTAJA_H
#define KAYTTAJA_H

#include <QWidget>
#include <QTimer>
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
    void kayttajaSetup(QString);
    void kayttajaTimeout();
    void resetKayttajaTimer();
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
    bool idSwapped = false;
    QString nostoTiliId = "";
    QString luottoTiliId = "";
    short kayttajaTime = 30;
    QTimer *pKayttajaQTimer = nullptr;
};

#endif // KAYTTAJA_H
