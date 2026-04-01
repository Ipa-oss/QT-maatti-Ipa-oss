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

static QString site_url = "http://localhost:3000/api/ping";
static QString asiakas_url = "http://localhost:3000/api/asiakkaat/";
static QString kortti_url = "http://localhost:3000/api/kortti/";

class RestApi : public QObject
{
    Q_OBJECT
public:
    RestApi();
    void kortinPin(QString,QString);
public slots:
    QString kaikki_asiakkaat(int, QString);
    QString kortti(QString, QString);
signals:
    void pinChecked(bool);
private:
    QNetworkAccessManager *manager;
};

#endif // RESTAPI_H
