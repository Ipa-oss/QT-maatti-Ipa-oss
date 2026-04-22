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
    connect(ui->dAccount,&QPushButton::clicked,this,&Menu::menuButtonHandler);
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
    QString buttonName=button->objectName();
    if(buttonName == "logOut"){ //Y'all ain't ready for this hell
        delete this;
    }else if(buttonName == "cCard" || buttonName == "dCard" || buttonName == "eCard" || buttonName == "sCard"){
        pKortti = new Kortti(this); //Perintä tekee elämästä helpompaa esim, jos käyttäjä forcequittaa. Vaihtoehtoisesti luodaan pointterit mainwindowissa ja välitetään tänne.
        pKortti->setWindowFlag(Qt::Window); //Varmistetaan, että ikkuna oikeasti on erillinen ikkuna.
        pKortti->show();
    }else if(buttonName == "cAccount" || buttonName == "dAccount" || buttonName == "eAccount" || buttonName == "sAccount"){
        pTili = new tili(this);
        pTili->setWindowFlag(Qt::Window);
        pTili->setupTili(menuToken,buttonName);
        pTili->show();
    }else if(buttonName == "cAsiakas" || buttonName == "dAsiakas" || buttonName == "eAsiakas" || buttonName == "sAsiakas"){
        pAsiakasSearch = new AsiakasSearch(this);
        pAsiakasSearch->setWindowFlag(Qt::Window);
        pAsiakasSearch->show();
    }else if(buttonName == "cAdmin" || buttonName == "dAdmin" || buttonName == "changePass"){
        /*pAdmin = new AdminWindow(this);
        pAdmin->setWindowFlag(Qt::Window);
        pAdmin->setupAdmin(menuToken,buttonName);
        pAdmin->show();*/
    }
}