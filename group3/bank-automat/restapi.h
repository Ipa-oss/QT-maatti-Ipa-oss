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
    QString asiakkaat_by_id(int, QString, QString);
    QString kortti(QString, QString);
    bool put_saldo(QString, int, QString);
    void get_tilitiedot(QString, QString);
    QString login(QString, QString);
    bool lukitseKortti(QString,bool);
    QString tili_tapahtumat(int, QString);
signals:
    void korttiChecker(QString, QString, QString);
private:
    QNetworkAccessManager *manager;
};

#endif // RESTAPI_H
