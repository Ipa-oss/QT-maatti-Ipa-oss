#ifndef MENU_H
#define MENU_H

#include <QWidget>
#include "kortti.h"
#include "tili.h"
#include "asiakas.h"
#include "adminwindow.h"

namespace Ui {
class Menu;
}

class Menu : public QWidget
{
    Q_OBJECT

public:
    explicit Menu(QWidget *parent = nullptr);
    ~Menu();
public slots:
    void setToken(QString);
private slots:
    void menuButtonHandler();
private:
    Ui::Menu *ui;
    QString menuToken = "";
    Kortti *pKortti = nullptr;
    tili *pTili = nullptr;
    Asiakas *pAsiakas = nullptr;
    adminwindow *pAdmin = nullptr;
};

#endif // MENU_H
