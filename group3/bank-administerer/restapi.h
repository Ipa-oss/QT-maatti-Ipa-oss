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
    ~RestApi();
    QHttpHeaders headers;
public slots:
    QString login(QString, QString);
    QString createAsiakas(QString, QString, QString, QString, QString);
    QString deleteAsiakas(int, QString);
    QString editAsiakas(int, QString, QString, QString, QString, QString);
    QString createTili(int, int, int, QString);
    QString deleteTili(int, QString);
    QString editLuotto(int, int, QString);
    QString createKortti(QString, int, QString, int, QString, QString);
    QString deleteKortti(QString, QString);
    QString changePin(QString, QString, QString);
    QString lockKortti(QString, bool, QString);
    QString linkKortti(QString, int, QString);
private:
    QNetworkAccessManager *manager;
};

#endif // RESTAPI_H
