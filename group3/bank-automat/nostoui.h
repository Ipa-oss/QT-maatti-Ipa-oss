#ifndef NOSTOUI_H
#define NOSTOUI_H

#include <QWidget>

namespace Ui {
class NostoUi;
}

class NostoUi : public QWidget
{
    Q_OBJECT

public:
    explicit NostoUi(QWidget *parent = nullptr,bool luottoNosto = false);
    ~NostoUi();
private slots:
    void nostoButtonHandler();
private:
    Ui::NostoUi *ui;
    bool nostoTyyppi=false;
    uint nostoSumma=0;
    QString stringNostoSumma="";
    QString token="";
};

#endif // NOSTOUI_H
