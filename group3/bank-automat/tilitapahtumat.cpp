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
}

Tilitapahtumat::~Tilitapahtumat()
{
    delete ui;
}

void Tilitapahtumat::tilitapahtumatButtonHandler()
{
    QPushButton* button=qobject_cast<QPushButton*>(sender());
    if (button->objectName()=="palaa"){
        qDebug()<<"tilitapahtumat.hide();";
    }else if (button->objectName()=="tapahtumatEdel"){ //Näiden nimiä pitää ehkä muuttaa.
        qDebug()<<"Näytä edelliset 10 tilitapahtumaa.";
    }else if (button->objectName()=="tapahtumatSeur"){
        qDebug()<<"Näytä seuraavat 10 tilitapahtumaa.";
    }else{
        qCritical()<<"ERROR: Button not found by buttonHandler.";
    }
}
