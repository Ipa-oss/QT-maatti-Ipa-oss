#ifndef TILI_H
#define TILI_H

#include <QWidget>
#include "restapi.h"

namespace Ui {
class tili;
}

class tili : public QWidget
{
    Q_OBJECT

public:
    explicit tili(QWidget *parent = nullptr);
    ~tili();
public slots:
    void setToken(QString);
private slots:
    void lisaaTiliButtonHandler();
    void takaisinButtonHandler();
private:
    Ui::tili *ui;
    RestApi * pRestApi;
    QString token = "";
};

#endif // TILI_H
