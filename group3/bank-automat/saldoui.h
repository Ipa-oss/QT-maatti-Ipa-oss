#ifndef SALDOUI_H
#define SALDOUI_H

#include <QWidget>
#include "restapi.h"

namespace Ui {
class SaldoUi;
}

class SaldoUi : public QWidget
{
    Q_OBJECT

public:
    explicit SaldoUi(QWidget *parent = nullptr);
    ~SaldoUi();
public slots:
    void saldoUiSetTexts(QString,QString,QString);
private slots:
    void saldoButtonHandler();
private:
    Ui::SaldoUi *ui;
};

#endif // SALDOUI_H
