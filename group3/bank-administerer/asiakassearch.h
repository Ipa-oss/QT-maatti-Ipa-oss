#ifndef ASIAKASSEARCH_H
#define ASIAKASSEARCH_H

#include <QWidget>

namespace Ui {
class AsiakasSearch;
}

class AsiakasSearch : public QWidget
{
    Q_OBJECT

public:
    explicit AsiakasSearch(QWidget *parent = nullptr);
    ~AsiakasSearch();

private:
    Ui::AsiakasSearch *ui;
};

#endif // ASIAKASSEARCH_H
