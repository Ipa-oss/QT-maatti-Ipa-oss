#include "asiakassearch.h"
#include "ui_asiakassearch.h"

AsiakasSearch::AsiakasSearch(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::AsiakasSearch)
{
    ui->setupUi(this);
}

AsiakasSearch::~AsiakasSearch()
{
    delete ui;
}
