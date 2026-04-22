#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "restapi.h"
#include "menu.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;
private slots:
    void mainWindowLogin();
private:
    Ui::MainWindow *ui;
    RestApi *pRestAPI = nullptr;
    Menu *pMenu = nullptr;
};
#endif // MAINWINDOW_H
