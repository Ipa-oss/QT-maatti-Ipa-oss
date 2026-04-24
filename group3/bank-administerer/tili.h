#ifndef TILI_H
#define TILI_H

#include <QWidget>
#include "restapi.h"

namespace Ui {
class tili;
}

class tili : public QWidget
{
    Q_OBJECT

public:
    explicit tili(QWidget *parent = nullptr);
    ~tili();
public slots:
    void setupTili(QString,QString);
private slots:
    void lisaaTiliButtonHandler();
    void takaisinButtonHandler();
    void poistaTiliButtonHandler();
    void paivitaLuottoButtonHandler();
    void asiakasIdButtonHandler();
private:
    Ui::tili *ui;
    RestApi * pRestApi;
    int idAsiakas;
    QString token = "";
    bool poistaTili;
};

#endif // TILI_H
