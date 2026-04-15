#ifndef KORTTI_H
#define KORTTI_H

#include <QWidget>
#include <QByteArray>
#include "kortinlukija.h"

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
    void handleCardNumber(QByteArray);
private slots:
    void kortiButtonHandler();
private:
    Ui::Kortti *ui;
    Kortinlukija * pKortinlukija;
    QString card;
};

#endif // KORTTI_H
