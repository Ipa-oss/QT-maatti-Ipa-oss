#ifndef ASIAKAS_H
#define ASIAKAS_H

#include <QWidget>
#include "restapi.h"

namespace Ui {
class Asiakas;
}

class Asiakas : public QWidget
{
    Q_OBJECT

public:
    explicit Asiakas(QWidget *parent = nullptr);
    ~Asiakas();
public slots:
    void setupAsiakas(QString,QString);
private slots:
    void asiakasButtonHandler();
    void asiakasInfoHandler();
private:
    Ui::Asiakas *ui;
    QString token = "";
    RestApi *pRestAPI = nullptr;
};

#endif // ASIAKAS_H
