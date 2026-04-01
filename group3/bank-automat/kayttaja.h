#ifndef KAYTTAJA_H
#define KAYTTAJA_H

#include <QWidget>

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
};

#endif // KAYTTAJA_H
