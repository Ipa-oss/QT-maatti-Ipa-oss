#include "restapi.h"

RestApi::RestApi() {
    //QNetworkRequest request(site_url);
   // request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    manager = new QNetworkAccessManager();
}

QString RestApi::kaikki_asiakkaat(int id, QString method)
{
    qDebug()<<asiakas_url;
    asiakas_url += QString::number(id);
    qDebug()<<asiakas_url;
    QNetworkRequest request(asiakas_url);
    QNetworkReply *reply = manager->get(request);

    QEventLoop loop;
    QString returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, method, &returnValue, &loop]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            loop.quit();
            return;
        }

        QByteArray response_data = reply->readAll();
        // Käsittele vastaus tässä

        QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
        QJsonArray json_array = json_doc.array();

        qDebug() << "Reply: " << json_doc;
        //returnValue = json_array.at(0)[method].toString();
        qDebug() << json_array;
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    return returnValue;
}
