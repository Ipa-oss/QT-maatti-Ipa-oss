#ifndef SALDOUI_H
#define SALDOUI_H

#include <QWidget>

namespace Ui {
class SaldoUi;
}

class SaldoUi : public QWidget
{
    Q_OBJECT

public:
    explicit SaldoUi(QWidget *parent = nullptr);
    ~SaldoUi();
private slots:
    void saldoButtonHandler();
private:
    Ui::SaldoUi *ui;
};

#endif // SALDOUI_H
