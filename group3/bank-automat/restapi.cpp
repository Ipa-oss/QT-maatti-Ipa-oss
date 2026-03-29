#include "restapi.h"

RestApi::RestApi() {
    QNetworkRequest request(site_url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    manager = new QNetworkAccessManager();
}

void RestApi::http()
{
    QNetworkRequest request(site_url);
    QNetworkReply *reply = manager->get(request);
    QObject::connect(reply, &QNetworkReply::finished, [reply, this]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            return;
        }

        QByteArray response_data = reply->readAll();
        // Käsittele vastaus tässä

        qDebug() << "Reply: " << response_data;
        reply->deleteLater();
    });
}

QString RestApi::kaikki_asiakkaat(int id, QString method)
{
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
        returnValue = json_array.at(0)[method].toString();
        qDebug() << returnValue;
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    return returnValue;
}

void RestApi::kortinPin(QString cardNumber, QString pin)
{
    QString kortinPin_url = "http://localhost:3000/api/kortti/check-pin";
    QNetworkRequest request(kortinPin_url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject tiedot;
    tiedot.insert("idKortti", cardNumber);
    tiedot.insert("pin", pin);
    QJsonDocument doc(tiedot);
    QByteArray data = doc.toJson();

    QNetworkReply *reply = manager->post(request, data);

    QObject::connect(reply, &QNetworkReply::finished, [reply, this]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            return;
        }

        QByteArray response_data = reply->readAll();
        QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
        QJsonObject vastaus = json_doc.object();
        qDebug()<<vastaus; //jos pin oikea saadaan QJsonObject({"valid":true})

        bool oikeaPin = vastaus["valid"].toBool(false); //jos oikea pin muutetaan oikeaPin = true
        emit pinChecked(oikeaPin); //lähettää signaalin
        reply->deleteLater();
    });
}