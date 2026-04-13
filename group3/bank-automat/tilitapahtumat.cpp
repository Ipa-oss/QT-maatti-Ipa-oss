#include "tilitapahtumat.h"
#include "ui_tilitapahtumat.h"

Tilitapahtumat::Tilitapahtumat(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Tilitapahtumat)
{
    ui->setupUi(this);
    connect(ui->palaa,&QPushButton::clicked,this,&Tilitapahtumat::tilitapahtumatButtonHandler);
    connect(ui->tapahtumatEdel,&QPushButton::clicked,this,&Tilitapahtumat::tilitapahtumatButtonHandler);
    connect(ui->tapahtumatSeur,&QPushButton::clicked,this,&Tilitapahtumat::tilitapahtumatButtonHandler);
    //Debug
    tilitapahtumatList.append("1");
    tilitapahtumatList.append("2");
    tilitapahtumatList.append("3");
    tilitapahtumatList.append("4");
    tilitapahtumatList.append("5");
    tilitapahtumatList.append("6");
    tilitapahtumatList.append("7");
    tilitapahtumatList.append("8");
    tilitapahtumatList.append("9");
    tilitapahtumatList.append("10");
    ui->tilitapahtumat->addItems(tilitapahtumatList);
}

Tilitapahtumat::~Tilitapahtumat()
{
    delete ui;
}

void Tilitapahtumat::tilitapahtumatButtonHandler()
{
    QPushButton* button=qobject_cast<QPushButton*>(sender());
    if (button->objectName()=="palaa"){
        delete this;
    }else if (button->objectName()=="tapahtumatEdel"){ //Näiden nimiä pitää ehkä muuttaa.
        qDebug()<<"Näytä edelliset 10 tilitapahtumaa.";
        //ui->tilitapahtumat->dosomething //No clue how qlistview works
    }else if (button->objectName()=="tapahtumatSeur"){
        qDebug()<<"Näytä seuraavat 10 tilitapahtumaa.";
    }else{
        qCritical()<<"ERROR: Button not found by buttonHandler.";
    }
}
