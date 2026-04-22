#ifndef ASIAKAS_H
#define ASIAKAS_H

#include <QWidget>

namespace Ui {
class Asiakas;
}

class Asiakas : public QWidget
{
    Q_OBJECT

public:
    explicit Asiakas(QWidget *parent = nullptr);
    ~Asiakas();

private:
    Ui::Asiakas *ui;
};

#endif // ASIAKAS_H
