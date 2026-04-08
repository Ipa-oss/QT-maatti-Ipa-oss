#ifndef RESTAPI_H
#define RESTAPI_H

#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QString>
#include <QObject>
#include <qeventloop.h>
#include <QHttpHeaders>

static QString site_url = "http://localhost:3000/api/";

class RestApi : public QObject
{
    Q_OBJECT
public:
    RestApi();
    QHttpHeaders headers;
    void kortinPin(QString,QString);
public slots:
    QString kaikki_asiakkaat(int, QString, QString);
    QString kortti(QString, QString, QString);
    bool put_saldo(QString, int, QString);
    void get_saldo(QString, QString, QString);
    QString login(QString, QString);
signals:
    void pinChecked(bool);
    void korttiChecker(QString,QString,QString);
private:
    QNetworkAccessManager *manager;
};

#endif // RESTAPI_H
