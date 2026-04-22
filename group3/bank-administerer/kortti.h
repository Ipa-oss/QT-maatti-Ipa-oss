#ifndef KORTTI_H
#define KORTTI_H

#include <QWidget>
#include <QByteArray>
#include "kortinlukija.h"
#include "restapi.h"

namespace Ui {
class Kortti;
}

class Kortti : public QWidget
{
    Q_OBJECT

public:
    explicit Kortti(QWidget *parent = nullptr);
    ~Kortti();
public slots:
    void setToken(QString);
    void handleCardNumber(QByteArray);
private slots:
    void kortiButtonHandler();
    void takasinButtonHandler();
private:
    Ui::Kortti *ui;
    Kortinlukija * pKortinlukija;
    QString card;
    RestApi * pRestApi;
    QString token = "";
};

#endif // KORTTI_H
