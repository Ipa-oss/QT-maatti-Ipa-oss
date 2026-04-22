#include "menu.h"
#include "ui_menu.h"

Menu::Menu(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Menu)
{
    ui->setupUi(this);
    connect(ui->logOut,&QPushButton::clicked,this,&Menu::menuButtonHandler);
    connect(ui->cCard,&QPushButton::clicked,this,&Menu::menuButtonHandler);
    connect(ui->cAccount,&QPushButton::clicked,this,&Menu::menuButtonHandler);
}

Menu::~Menu()
{
    delete ui;
}

void Menu::setToken(QString recievedToken)
{
    menuToken = recievedToken;
}

void Menu::menuButtonHandler()
{
    QPushButton* button=qobject_cast<QPushButton*>(sender());
    if(button->objectName() == "logOut"){ //Y'all ain't ready for this hell
        delete this;
    }else if(button->objectName() == "cCard"){
        pKortti = new Kortti(this); //Perintä tekee elämästä helpompaa esim, jos käyttäjä forcequittaa. Vaihtoehtoisesti luodaan pointterit mainwindowissa ja välitetään tänne.
        pKortti->setWindowFlag(Qt::Window); //Varmistetaan, että ikkuna oikeasti on erillinen ikkuna.
        pKortti->show();
    }else if(button->objectName() == "cAccount"){
        pTili = new tili(this);
        pTili->setWindowFlag(Qt::Window);
        pTili->setupTili(menuToken,"cAccount");
        pTili->show();
    }else if(button->objectName() == "dAccount"){
        pTili = new tili(this);
        pTili->setWindowFlag(Qt::Window);
        pTili->show();
    }else if(button->objectName() == "sAsiakas"){
        pAsiakasSearch = new AsiakasSearch(this);
        pAsiakasSearch->setWindowFlag(Qt::Window);
        pAsiakasSearch->show();
    }
}