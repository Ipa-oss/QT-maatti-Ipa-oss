#ifndef RESTAPI_H
#define RESTAPI_H

#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <Qstring>
#include <QObject>

QString site_url = "http://localhost";

class RestApi
{
    Q_OBJECT
public:
    RestApi();
private slots:
    void buttonClickHandler();
private:
    QNetworkAccessManager *manager;
};

#endif // RESTAPI_H
