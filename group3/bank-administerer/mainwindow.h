#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "kortti.h"
#include "restapi.h"
#include "tili.h"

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
    Kortti *pKortti;
    RestApi *pRestAPI = nullptr;
    tili *pTili;
};
#endif // MAINWINDOW_H
