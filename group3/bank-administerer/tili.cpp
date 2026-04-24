#include "tili.h"
#include "ui_tili.h"
#include <QDebug>

tili::tili(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::tili)
{
    pRestApi = new RestApi();
    ui->setupUi(this);
    connect(ui->lisaaTili,&QPushButton::clicked,this,&tili::lisaaTiliButtonHandler);
    connect(ui->takaisin,&QPushButton::clicked,this,&tili::takaisinButtonHandler);
    connect(ui->poistaTili,&QPushButton::clicked,this,&tili::poistaTiliButtonHandler);
    connect(ui->paivitaLuotto,&QPushButton::clicked,this,&tili::paivitaLuottoButtonHandler);
    connect(ui->asiakas,&QPushButton::clicked,this,&tili::asiakasIdButtonHandler);
}

tili::~tili()
{
    delete pRestApi;
    pRestApi = nullptr;
    delete ui;
}

void tili::setupTili(QString recievedToken,QString operation)
{
    token=recievedToken;
    if(operation == "cAccount"){
        this->setWindowTitle("Luo uusi tili");
        ui->asiakas->hide(); //asiakas nappi
        ui->poistoLabel->hide();
        ui->comboBox->hide();
        ui->luottotiliLabel->hide();
        ui->comboBoxLuotto->hide();
        ui->nLuottorajaLabel->hide();
        ui->uusiLuotto->hide();
        ui->poistaTili->hide();
        ui->paivitaLuotto->hide();
        poistaTili = false;
    }else if(operation == "dAccount"){
        this->setWindowTitle("Poista tili");
        ui->ylaLabel->setText("Poista tili");
        ui->saldoLabel->hide();
        ui->saldo->hide();
        ui->luottorajaLabel->hide();
        ui->luotto->hide();
        ui->luottotiliLabel->hide();
        ui->comboBoxLuotto->hide();
        ui->nLuottorajaLabel->hide();
        ui->uusiLuotto->hide();
        ui->lisaaTili->hide();
        ui->paivitaLuotto->hide();
        poistaTili = true;
    }else if(operation == "eAccount"){
        this->setWindowTitle("Muokkaa tilin tietoja");
        ui->ylaLabel->setText("Muokkaa tilin tietoja");
        ui->saldoLabel->hide();
        ui->saldo->hide();
        ui->luottorajaLabel->hide();
        ui->luotto->hide();
        ui->poistoLabel->hide();
        ui->comboBox->hide();
        ui->lisaaTili->hide();
        ui->poistaTili->hide();
        poistaTili = false;
    }else if(operation == "sAccount"){
        this->setWindowTitle("Etsi tili");
        ui->ylaLabel->setText("Valitse asiakas");
        ui->poistoLabel->setText("Katso tilit");
        ui->saldoLabel->hide();
        ui->saldo->hide();
        ui->luottorajaLabel->hide();
        ui->luotto->hide();
        ui->lisaaTili->hide();
        ui->poistaTili->hide();
        ui->luottotiliLabel->hide();
        ui->comboBoxLuotto->hide();
        ui->nLuottorajaLabel->hide();
        ui->uusiLuotto->hide();
        ui->paivitaLuotto->hide();
        poistaTili = false;
    }
}

void tili::lisaaTiliButtonHandler()
{
    QString id = ui->idAsiakas->text();
    if(id == ""){
        ui->ylaLabel->setText("Anna asiakasId.");
        return;
    }
    idAsiakas = id.toInt();
    if(idAsiakas <= 0){
        ui->ylaLabel->setText("Kelvoton asiakasId.");
        return;
    }
    QString luotto = ui->luotto->text();
    int intLuotto = luotto.toInt();
    QString saldo = ui->saldo->text();
    int intSaldo = saldo.toInt();
    if(luotto == ""){
        if (saldo == "" || intSaldo < 0){
            ui->ylaLabel->setText("Saldo ei voi olla tyhjä.");
        }
        else{
            ui->ylaLabel->setText("Tili luotu.");
            intLuotto = 0;
            pRestApi->createTili(idAsiakas, intSaldo, intLuotto, token);
        }
    }
    else{
        if (intLuotto <= 0){
            ui->ylaLabel->setText("Luottoraja ei voi olla 0.");
        }
        else if (saldo == "" || intSaldo < 0){
            ui->ylaLabel->setText("Saldo ei voi olla tyhjä.");
        }
        else{
            ui->ylaLabel->setText("Tili luotu.");
            pRestApi->createTili(idAsiakas, intSaldo, intLuotto, token);
        }
    }
}

void tili::takaisinButtonHandler()
{
    delete this;
}

void tili::poistaTiliButtonHandler()
{
    QString tili = ui->comboBox->currentText();
    qDebug()<< tili;
    if (tili == "Valitse tili."){

    }
    else{
        int intTili = tili.toInt();
        qDebug()<< intTili;
        pRestApi->deleteTili(intTili, token);
        ui->ylaLabel->setText("Tili poistettu.");
    }
}

void tili::paivitaLuottoButtonHandler()
{
    QString tili = ui->comboBoxLuotto->currentText();
    QString uusiLuotto = ui->uusiLuotto->text();
    int intUusiLuotto = uusiLuotto.toInt();
    if (tili == "Valitse tili."){

    }
    else if (uusiLuotto == ""  || intUusiLuotto < 0){
        ui->ylaLabel->setText("Luottoraja ei voi olla 0.");
    }
    else{
        int intTili = tili.toInt();
        pRestApi->editLuotto(intTili, intUusiLuotto, token);
        ui->ylaLabel->setText("Luottoraja päivitetty.");
    }
}

void tili::asiakasIdButtonHandler()
{
    ui->comboBox->clear();
    ui->comboBoxLuotto->clear();
    QString id = ui->idAsiakas->text();
    if(id == ""){
        ui->ylaLabel->setText("Anna asiakasId.");
        return;
    }
    idAsiakas = id.toInt();
    if(idAsiakas <= 0){
        ui->ylaLabel->setText("Kelvoton asiakasId.");
        return;
    }
    QStringList luottoTilit = pRestApi->getLuottoTili(idAsiakas,token);
    ui->comboBoxLuotto->addItem("Valitse tili.");
    for (int i = 0; i < luottoTilit.size(); i++){
        ui->comboBoxLuotto->addItem(luottoTilit.at(i));
    }
    if (poistaTili == false){
        QStringList tilit = pRestApi->getTiliTiedotByAsiakasId(idAsiakas,token);
        ui->comboBox->addItem("Valitse tili.");
        for (int i = 0; i < tilit.size(); i++){
            ui->comboBox->addItem(tilit.at(i));
        }
    }
    if (poistaTili == true){
        QStringList tilit = pRestApi->getTiliByAsiakasId(idAsiakas,token);
        qDebug() << tilit;
        ui->comboBox->addItem("Valitse tili.");
        for (int i = 0; i < tilit.size(); i++){
            ui->comboBox->addItem(tilit.at(i));
        }
    }
}
