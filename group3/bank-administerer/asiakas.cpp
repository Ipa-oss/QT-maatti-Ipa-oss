#include "asiakas.h"
#include "ui_asiakas.h"

#include <QDebug>

Asiakas::Asiakas(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Asiakas)
{
    ui->setupUi(this);
    pRestAPI = new RestApi();
    connect(ui->cAsiakasNappi,&QPushButton::clicked,this,&Asiakas::asiakasButtonHandler);
    connect(ui->dAsiakasNappi,&QPushButton::clicked,this,&Asiakas::asiakasButtonHandler);
    connect(ui->eAsiakasNappi,&QPushButton::clicked,this,&Asiakas::asiakasButtonHandler);
    connect(ui->sAsiakasNappi,&QPushButton::clicked,this,&Asiakas::asiakasButtonHandler);
    connect(ui->takaisinNappi,&QPushButton::clicked,this,&Asiakas::asiakasButtonHandler);
    connect(ui->comboBox,&QComboBox::currentTextChanged,this,&Asiakas::asiakasInfoHandler);
}

Asiakas::~Asiakas()
{
    delete pRestAPI;
    pRestAPI = nullptr;
    delete ui;
}

void Asiakas::setupAsiakas(QString recievedToken, QString operation)
{
    token=recievedToken;
    if(operation == "cAsiakas"){
        this->setWindowTitle("Luo uusi asiakas");
        ui->title->setText("Syöta asiakkaan tiedot ja paina nappia.");
        ui->dAsiakasNappi->hide();
        ui->eAsiakasNappi->hide();
        ui->sAsiakasNappi->hide();
        ui->idLabel->hide();
        ui->idLineEdit->hide();
        ui->comboBox->hide();
    }else if(operation == "dAsiakas"){
        this->setWindowTitle("Poista asiakas");
        ui->title->setText("Syötä asiakkaan id ja paina nappia.");
        ui->cAsiakasNappi->hide();
        ui->eAsiakasNappi->hide();
        ui->sAsiakasNappi->hide();
        ui->comboBox->hide();
        ui->enimi->hide();
        ui->enimiLabel->hide();
        ui->snimi->hide();
        ui->snimiLabel->hide();
        ui->osoite->hide();
        ui->osoiteLabel->hide();
        ui->puhnro->hide();
        ui->puhLabel->hide();
    }else if(operation == "eAsiakas"){
        this->setWindowTitle("Muokkaa asiakkaan tietoja");
        ui->title->setText("Syötä asiakkaan id ja paina nappia. Tee sitten muutokset ja paina nappia uudelleen.");
        ui->eAsiakasNappi->setText("Hae tiedot");
        ui->cAsiakasNappi->hide();
        ui->dAsiakasNappi->hide();
        ui->sAsiakasNappi->hide();
        ui->comboBox->hide();
    }else if(operation == "sAsiakas"){
        this->setWindowTitle("Etsi asiakas");
        ui->title->setText("Syöta asiakkaan etu- ja/tai sukunimi ja paina nappia.");
        ui->cAsiakasNappi->hide();
        ui->dAsiakasNappi->hide();
        ui->eAsiakasNappi->hide();
        ui->idLineEdit->hide();
    }
}

void Asiakas::asiakasButtonHandler()
{
    QPushButton* button=qobject_cast<QPushButton*>(sender());
    if(button->text() == "Takaisin"){
        delete this;
    }else if(button->text() == "Luo asiakas"){
        QString sentENimi = ui->enimi->text();
        QString sentSNimi = ui->snimi->text();
        QString sentOsoite = ui->osoite->text();
        QString sentPuhNro = ui->puhnro->text();
        QString errorcode = pRestAPI->createAsiakas(sentENimi,sentSNimi,sentOsoite,sentPuhNro,token);
        if(errorcode == "201"){
            ui->title->setText("Asiakkaan luominen onnistui.");
        }else{
            ui->title->setText("Yritä uudelleen.");
        }
    }else if(button->text() == "Poista asiakas"){
        QString stringAsiakasId = ui->idLineEdit->text();
        int asiakasId = stringAsiakasId.toInt();
        QString errorcode = pRestAPI->deleteAsiakas(asiakasId,token);
        if(errorcode == "200"){
            ui->title->setText("Asiakkaan poisto onnistui.");
        }else{
            ui->title->setText("Yritä uudelleen.");
        }
    }else if(button->text() == "Hae asiakkaan tiedot"){
        ui->comboBox->clear();
        QString sentENimi = ui->enimi->text();
        QString sentSNimi = ui->snimi->text();
        bool exitFlag = false;
        int i = 0;
        while(exitFlag == false){
            qDebug()<<sentENimi<<sentSNimi,i;
            QString asiakasIdTemp = pRestAPI->asiakasIdByName(sentENimi,sentSNimi,token,i);
            qDebug()<<asiakasIdTemp<<" IDDebug";
            if(asiakasIdTemp == "0" || asiakasIdTemp == ""){
                exitFlag = true;
            }else{
                ui->comboBox->addItem(asiakasIdTemp);
                i++;
            }
        }
        QString titleTextAfterSearch = QString::number(i);
        titleTextAfterSearch.append(" Asiakas(ta) löytyi.");
        ui->title->setText(titleTextAfterSearch);
        asiakasInfoHandler();
    }else if(button->text() == "Muokkaa asiakkaan tietoja"){
        QString stringAsiakasId = ui->idLineEdit->text();
        int asiakasId = stringAsiakasId.toInt();
        QString sentENimi = ui->enimi->text();
        QString sentSNimi = ui->snimi->text();
        QString sentOsoite = ui->osoite->text();
        QString sentPuhNro = ui->puhnro->text();
        QString errorcode = pRestAPI->editAsiakas(asiakasId,sentENimi,sentSNimi,sentOsoite,sentPuhNro,token); //Nyt on kyllä juu.
        if(errorcode == "200"){
            ui->title->setText("Asiakkaan muokkaus onnistui.");
        }else{
            ui->title->setText("Yritä uudelleen.");
        }
    }else if(button->text() == "Hae tiedot"){ //Osa muokkausta. Vähän hämäävä, mutta käyttäjälle selkeämpi.
        QString stringAsiakasId = ui->idLineEdit->text();
        int asiakasId = stringAsiakasId.toInt();
        ui->enimi->setText(pRestAPI->asiakasById(asiakasId,"Etunimi",token));
        ui->snimi->setText(pRestAPI->asiakasById(asiakasId,"Sukunimi",token));
        ui->osoite->setText(pRestAPI->asiakasById(asiakasId,"Osoite",token));
        ui->puhnro->setText(pRestAPI->asiakasById(asiakasId,"Puhelinnumero",token));
        ui->eAsiakasNappi->setText("Muokkaa asiakkaan tietoja");
    }
}

void Asiakas::asiakasInfoHandler()
{
    QString stringAsiakasId = ui->comboBox->currentText();
    if(stringAsiakasId != "0" && stringAsiakasId != ""){ //optimization, technically doesn't do anything
        int asiakasId = stringAsiakasId.toInt();
        ui->enimi->setText(pRestAPI->asiakasById(asiakasId,"Etunimi",token));
        ui->snimi->setText(pRestAPI->asiakasById(asiakasId,"Sukunimi",token));
        ui->osoite->setText(pRestAPI->asiakasById(asiakasId,"Osoite",token));
        ui->puhnro->setText(pRestAPI->asiakasById(asiakasId,"Puhelinnumero",token));
    }
}
