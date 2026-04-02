#ifndef KAYTTAJA_H
#define KAYTTAJA_H

#include <QWidget>
#include "tilitapahtumat.h"
#include "saldoui.h"
#include "nostoui.h"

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
    void KayttajaHandleCardNumber(QString);
private slots:
    void kayttajaButtonHandler();
private:
    Ui::Kayttaja *ui;
    QString KayttajaCardNumber;
    Tilitapahtumat* pTilitapahtumat = nullptr;
    SaldoUi* pSaldoUi = nullptr;
    NostoUi* pNostoUi = nullptr;
    QString etunimi = "Etunimi";
    QString sukunimi = "Sukunimi";
};

#endif // KAYTTAJA_H
