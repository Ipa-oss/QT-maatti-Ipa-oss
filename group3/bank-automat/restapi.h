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

static QString site_url = "http://localhost:3000/api/ping";

class RestApi : public QObject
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
