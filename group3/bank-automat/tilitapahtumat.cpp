#include "tilitapahtumat.h"
#include "ui_tilitapahtumat.h"

Tilitapahtumat::Tilitapahtumat(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Tilitapahtumat)
{
    ui->setupUi(this);
    pRestAPI = new RestApi();
    connect(ui->palaa,&QPushButton::clicked,this,&Tilitapahtumat::tilitapahtumatButtonHandler);
    connect(ui->tapahtumatVanhat,&QPushButton::clicked,this,&Tilitapahtumat::tilitapahtumatButtonHandler);
    connect(ui->tapahtumatUudet,&QPushButton::clicked,this,&Tilitapahtumat::tilitapahtumatButtonHandler);
}

Tilitapahtumat::~Tilitapahtumat()
{
    delete pRestAPI;
    pRestAPI=nullptr;
    delete ui;
}

void Tilitapahtumat::tilitapahtumatButtonHandler()
{
    QPushButton* button=qobject_cast<QPushButton*>(sender());
    emit tilitapahtumatResetTimer();
    if (button->objectName()=="palaa"){
        delete this;
    }else if (button->objectName()=="tapahtumatUudet"){
        if (tilitapahtumaIndex>10){
            tilitapahtumaIndex-=10;
            endReached=false;
            tilitapahtumatFetch();
        }
    }else if (button->objectName()=="tapahtumatVanhat"){
        if (endReached!=true){
            tilitapahtumaIndex+=10;
            tilitapahtumatFetch();
        }
    }else{
        qCritical()<<"ERROR: Button not found by buttonHandler.";
    }
}

void Tilitapahtumat::tilitapahtumatFetch()
{
    tilitapahtumatList.clear();
    for(int i=tilitapahtumaIndex-10;i<tilitapahtumaIndex;i++){
        QString tapahtuma = pRestAPI->tili_tapahtumat(i,token);
        if (tapahtuma!=": 0€, Aika: "){
            tilitapahtumatList.append(tapahtuma);
        }
    }
    ui->tilitapahtumat->clear();
    ui->tilitapahtumat->addItems(tilitapahtumatList);
    if (pRestAPI->tili_tapahtumat(tilitapahtumaIndex+1,token)==": 0€, Aika: "){
        endReached=true;
    }
}

void Tilitapahtumat::tilitapahtumatSetToken(QString tokenIn)
{
    token=tokenIn;
    tilitapahtumatFetch();
}
