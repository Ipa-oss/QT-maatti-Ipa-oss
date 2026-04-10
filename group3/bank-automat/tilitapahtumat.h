#ifndef TILITAPAHTUMAT_H
#define TILITAPAHTUMAT_H

#include <QWidget>
#include <QStringList>
#include <QStringListModel>

namespace Ui {
class Tilitapahtumat;
}

class Tilitapahtumat : public QWidget
{
    Q_OBJECT

public:
    explicit Tilitapahtumat(QWidget *parent = nullptr);
    ~Tilitapahtumat();
private slots:
    void tilitapahtumatButtonHandler();
private:
    Ui::Tilitapahtumat *ui;
    QString token="";
    QStringList tilitapahtumatList;
};

#endif // TILITAPAHTUMAT_H
