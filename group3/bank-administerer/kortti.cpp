#include "kortti.h"
#include "ui_kortti.h"
#include <QDebug>

Kortti::Kortti(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Kortti)
{
    ui->setupUi(this);
    pKortinlukija = new Kortinlukija(this);
    pKortinlukija->readInfo();
    connect(pKortinlukija,&Kortinlukija::sendSerialData,this,&Kortti::handleCardNumber);
    pKortinlukija->open();
    connect(ui->lisaaKortti,&QPushButton::clicked,this,&Kortti::kortiButtonHandler);
    connect(ui->takasin,&QPushButton::clicked,this,&Kortti::takasinButtonHandler);
    connect(ui->poistaKortti,&QPushButton::clicked,this,&Kortti::poistaKorttiButtonHandler);
    connect(ui->kortinLukitus,&QPushButton::clicked,this,&Kortti::poistaLukitusButtonHandler);
    connect(ui->pinPaivitys,&QPushButton::clicked,this,&Kortti::paivitaPinButtonHandler);
    connect(ui->asiakas,&QPushButton::clicked,this,&Kortti::asiakasIdButtonHandler);
    connect(ui->liitaKortti,&QPushButton::clicked,this,&Kortti::liitaKorttiButtonHandler);
    pRestApi = new RestApi();
}

Kortti::~Kortti()
{
    delete pRestApi;
    pRestApi = nullptr;
    delete ui;
}

void Kortti::setupKortti(QString recievedToken,QString operation)
{
    token=recievedToken;
    if(operation == "cCard"){
        this->setWindowTitle("Luo uusi kortti");
        ui->kortinLukitus->hide();
        ui->pinPaivitys->hide();
        ui->poistaKortti->hide();
        ui->liitaKortti->hide();
    }else if(operation == "dCard"){
        this->setWindowTitle("Poista kortti");
        ui->label_4->hide(); //AsiakasId label
        ui->asiakasId->hide(); //lineEdit
        ui->asiakas->hide(); //asiakas nappi
        ui->label->hide(); //valitse tili label
        ui->comboBox->hide();
        ui->pinLineEdit->hide();
        ui->label_2->hide(); //pin label
        ui->label_3->hide(); //secCode label
        ui->secCodeLineEdit->hide();
        ui->lisaaKortti->hide();
        ui->kortinLukitus->hide();
        ui->pinPaivitys->hide();
        ui->liitaKortti->hide();
    }else if(operation == "eCard"){
        this->setWindowTitle("Muokkaa kortin tietoja");
        ui->ylaLabel->setText("Muokkaa kortin tietoja");
        ui->label_4->hide(); //AsiakasId label
        ui->asiakasId->hide(); //lineEdit
        ui->asiakas->hide(); //asiakas nappi
        ui->label->hide(); //valitse tili label
        ui->comboBox->hide();
        ui->label_3->hide(); //secCode label
        ui->secCodeLineEdit->hide();
        ui->lisaaKortti->hide();
        ui->poistaKortti->hide();
        ui->liitaKortti->hide();
    }else if(operation == "sCard"){
        this->setWindowTitle("Valitse tili johon kortti liitetään");
        ui->ylaLabel->setText("Valitse tili johon kortti liitetään");
        ui->pinLineEdit->hide();
        ui->label_2->hide(); //pin label
        ui->label_3->hide(); //secCode label
        ui->secCodeLineEdit->hide();
        ui->lisaaKortti->hide();
        ui->poistaKortti->hide();
        ui->pinPaivitys->hide();
        ui->kortinLukitus->hide();
    }
}

void Kortti::handleCardNumber(QByteArray cardNumber)
{
    card = QString::fromUtf8(cardNumber);
    ui->korttiNumero->setText(card);
}

void Kortti::kortiButtonHandler()
{
    QString tili = ui->comboBox->currentText();
    int tiliNumero = tili.toInt();
    QString secCode = ui->secCodeLineEdit->text();
    QString pin = ui->pinLineEdit->text();
    if(card == ""){
        ui->ylaLabel->setText("Korttia ei luettu.");
    }
    else if (pin == ""){
        ui->ylaLabel->setText("Anna pin.");
    }
    else if (secCode == ""){
        ui->ylaLabel->setText("Anna secCode.");
    }
    else if (idAsiakas <= 0){
        ui->ylaLabel->setText("Valitse asiakas.");
    }
    else{
        pRestApi->createKortti(card, idAsiakas, secCode, tiliNumero, pin, token);
        ui->ylaLabel->setText("Kortti luotu.");
    }
}

void Kortti::takasinButtonHandler()
{
    delete this;
}

void Kortti::poistaKorttiButtonHandler()
{
    if(card == ""){
        ui->ylaLabel->setText("Lue kortti");
    }else{
        pRestApi->deleteKortti(card, token);
        ui->ylaLabel->setText("Kortti poistettu.");
    }
}

void Kortti::poistaLukitusButtonHandler()
{
    if(card == ""){
        ui->ylaLabel->setText("Lue kortti");
    }else{
        pRestApi->lockKortti(card, false);
        ui->ylaLabel->setText("Kortti avattu");
    }
}

void Kortti::paivitaPinButtonHandler()
{
    QString pin = ui->pinLineEdit->text();
    if(pin == ""){
        ui->ylaLabel->setText("Anna pin.");
    }else if(card == ""){
        ui->ylaLabel->setText("Lue kortti");
    }
    else{
        pRestApi->changePin(card, pin, token);
        ui->ylaLabel->setText("Pin päivitetty.");
    }
}

void Kortti::asiakasIdButtonHandler()
{
    ui->comboBox->clear();
    QString id = ui->asiakasId->text();
    if(id == ""){
        ui->ylaLabel->setText("Anna asiakasId.");
        return;
    }
    idAsiakas = id.toInt();
    if(idAsiakas <= 0){
        ui->ylaLabel->setText("Kelvoton asiakasId.");
        return;
    }
    QStringList tilit = pRestApi->getTiliByAsiakasId(idAsiakas,token);
    for (int i = 0; i < tilit.size(); i++){
        ui->comboBox->addItem(tilit.at(i));
    }
}

void Kortti::liitaKorttiButtonHandler()
{
    QString tili = ui->comboBox->currentText();
    int tiliNumero = tili.toInt();
    if(tili == ""){
        ui->ylaLabel->setText("Valitse tili");
    }
    else if(card == ""){
        ui->ylaLabel->setText("Lue kortti");
    }
    else{
        pRestApi->linkKortti(card,tiliNumero,token);
        ui->ylaLabel->setText("Kortti liitetty tiliin");
    }
}
