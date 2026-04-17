#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "restapi.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    pKortti = new Kortti();
    pKortti->show();
    pTili = new tili();
    pTili->show();
    RestApi http;
    //QString token = "";
    //QString temp = http.adminLogin("admin", "pass");
    //QString temp = http.login("06006041F2", "1234");
    //QString temp = http.createAsiakas("juiseppi", "hutila", "katintie 12", "389210311", token);
    //QString temp = http.deleteAsiakas(5, token);
    //QString temp = http.editAsiakas(5, "muutettu/sama nimi", "muutettu/sama nimi", "muutettu/sama osoite", "muutettu/sama puh num", token);
    //QString temp = http.createTili(5, 500, 1500, token); // http.createTili(5, 500, 0, token) <- this enables us to create an account without any luottoraja.
    //QString temp = http.deleteTili(2, token);
    //QString temp = http.getTiliByAsiakasId(1, token);
    //QString temp = http.editLuotto(1, 1500, token);
    //QString temp = http.createKortti("7832823Y5", 5, "815", 5, "1234", token);
    //QString temp = http.deleteKortti("7832823Y1", token);
    //QString temp = http.changePin("7832823Y1", "1324", token);
    //QString temp = http.lockKortti("7832823Y1", true, token);
    //QString temp = http.linkKortti("7832823Y5", 4, token);
    //qDebug() << temp;
}

MainWindow::~MainWindow()
{
    delete ui;
}
