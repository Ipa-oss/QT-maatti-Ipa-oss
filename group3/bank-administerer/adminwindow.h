#ifndef ADMINWINDOW_H
#define ADMINWINDOW_H

#include <QWidget>
#include "restapi.h"

namespace Ui {
class adminwindow;
}

class adminwindow : public QWidget
{
    Q_OBJECT

public:
    explicit adminwindow(QWidget *parent = nullptr);
    ~adminwindow();
public slots:
    void setupAdmin(QString, QString);
    void lisaaAdminButtonHandler();
    void poistaAdminButtonHandler();
    void vaihdaSalasanaButtonHandler();
    void takasinButtonHandler();
private:
    Ui::adminwindow *ui;
    QString token = "";
    RestApi *pRestApi;
};

#endif // ADMINWINDOW_H
