#ifndef TILITAPAHTUMAT_H
#define TILITAPAHTUMAT_H

#include <QWidget>
#include <QStringList>
#include "restapi.h"

namespace Ui {
class Tilitapahtumat;
}

class Tilitapahtumat : public QWidget
{
    Q_OBJECT

public:
    explicit Tilitapahtumat(QWidget *parent = nullptr);
    ~Tilitapahtumat();
signals:
    void tilitapahtumatResetTimer();
public slots:
    void tilitapahtumatSetToken(QString);
private slots:
    void tilitapahtumatButtonHandler();
    void tilitapahtumatFetch();
private:
    Ui::Tilitapahtumat *ui;
    QString token="";
    QStringList tilitapahtumatList;
    RestApi* pRestAPI=nullptr;
    int tilitapahtumaIndex=10;
    bool endReached=false;
};

#endif // TILITAPAHTUMAT_H
