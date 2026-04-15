#ifndef NOSTOUI_H
#define NOSTOUI_H

#include <QWidget>
#include "restapi.h"

namespace Ui {
class NostoUi;
}

class NostoUi : public QWidget
{
    Q_OBJECT

public:
    explicit NostoUi(QWidget *parent = nullptr);
    ~NostoUi();
signals:
    void nostoResetTimer();
public slots:
    void setupNosto(QString,QString,QString,QString); //What a function/method.
private slots:
    void nostoButtonHandler();
private:
    Ui::NostoUi *ui;
    uint nostoSumma=0;
    QString stringNostoSumma="";
    uint tilinSaldo=0;
    bool nostoTyyppi=false;
    QString nostoUIToken="";
    QString accountId="";
    QString raja="";
    RestApi* pRestAPI=nullptr;
};

#endif // NOSTOUI_H
