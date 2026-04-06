#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QByteArray>
#include "kortinlukija.h"
#include "pin.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void handleCardNumber(QByteArray);
    void KorttiLukossa();
private:
    Ui::MainWindow *ui;
    Kortinlukija * pKortinlukija;
    Pin* pPin = nullptr;
};
#endif // MAINWINDOW_H
