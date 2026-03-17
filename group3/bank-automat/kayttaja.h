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
private slots:
    void kayttajaButtonHandler();
private:
    Ui::Kayttaja *ui;
};

#endif // KAYTTAJA_H
