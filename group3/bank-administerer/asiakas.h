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
public slots:
    void setupAsiakas(QString,QString);
private:
    Ui::Asiakas *ui;
    QString token = "";
};

#endif // ASIAKAS_H
