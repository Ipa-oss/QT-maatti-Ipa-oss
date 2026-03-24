#ifndef SALDOUI_H
#define SALDOUI_H

#include <QWidget>

namespace Ui {
class saldoui;
}

class saldoui : public QWidget
{
    Q_OBJECT

public:
    explicit saldoui(QWidget *parent = nullptr);
    ~saldoui();
private slots:
    void saldoButtonHandler();
private:
    Ui::saldoui *ui;
};

#endif // SALDOUI_H
