#ifndef PIN_H
#define PIN_H

#include <QWidget>

namespace Ui {
class Pin;
}

class Pin : public QWidget
{
    Q_OBJECT

public:
    explicit Pin(QWidget *parent = nullptr);
    ~Pin();
private slots:
    void pinNumberButtonHandler();
    void pinOperationButtonHandler();
private:
    Ui::Pin *ui;
    QString pinNumber; //We save actual inputted pin here.
    QString pinLength; //We will use this one to display the length of the inputted pin in the line-edit.
};

#endif // PIN_H
