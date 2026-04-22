#ifndef ADMINWINDOW_H
#define ADMINWINDOW_H

#include <QWidget>

namespace Ui {
class adminwindow;
}

class adminwindow : public QWidget
{
    Q_OBJECT

public:
    explicit adminwindow(QWidget *parent = nullptr);
    ~adminwindow();
public slots:
    QString setupAdmin(QString, QString);
private:
    Ui::adminwindow *ui;
};

#endif // ADMINWINDOW_H
