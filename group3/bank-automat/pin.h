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
    void pinButtonHandler();
private:
    Ui::Pin *ui;
};

#endif // PIN_H
