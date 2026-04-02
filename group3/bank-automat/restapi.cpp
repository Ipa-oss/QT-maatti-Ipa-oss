#include "restapi.h"

RestApi::RestApi() {
    manager = new QNetworkAccessManager();
}

QString RestApi::kaikki_asiakkaat(int id, QString method)
{
    site_url = "http://localhost:3000/api/asiakkaat/";
    site_url += QString::number(id);
    QNetworkRequest request(site_url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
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
        QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
        QJsonObject json_object = json_doc.object();

        if(method == "idAsiakas"){
            returnValue = QString::number(json_object[method].toInt());
        }else{
            returnValue = json_object[method].toString();
        }
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    return returnValue;
}

QString RestApi::kortti(QString id, QString method)
{
    site_url = "http://localhost:3000/api/kortti/";
    site_url += id;
    QNetworkRequest request(site_url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    QNetworkReply *reply = manager->get(request);

    QEventLoop loop;
    QString returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, id, method, &returnValue, &loop]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            loop.quit();
            return;
        }

        QByteArray response_data = reply->readAll();
        QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
        QJsonObject json_object = json_doc.object();

        if(method == "SecCode" || method == "idAsiakas"){
            returnValue = QString::number(json_object[method].toInt()); // Täytyy tehdä näin koska tablessa on INT ja String valueita.
        }else{
            returnValue = json_object[method].toString(); // idKortti, Exp ja Pin on stringejä, joten pitää tehdä näin erikseen.
        }
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    return returnValue;
}

bool RestApi::post_saldo(QString tili, int saldo)
{
    site_url = "http://localhost:3000/api/tilit/";
    site_url += tili;
    site_url += "/saldo";
    QNetworkRequest request(site_url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QJsonObject tiedot;
    tiedot.insert("saldo", saldo);
    QJsonDocument doc(tiedot);
    qDebug() << doc;
    QByteArray data = doc.toJson(); // Tämä body näyttää tältä: {\n    \"saldo\": 50\n}\n". Tämä varmaan aiheuttaa ongelmija, joten testailen lisää ja katson mikä homma myöhemmin.
    qDebug() << data;

    QNetworkReply *reply = manager->post(request, data);

    //QEventLoop loop;
    bool returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            //loop.quit();
            return;
        }

        QByteArray response_data = reply->readAll();
        QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
        QJsonObject json_object = json_doc.object();
        qDebug() << json_doc;
        qDebug() << json_object;
        //returnValue = json_object[]
        reply->deleteLater();

        //loop.quit();
    });

    //loop.exec();
    return returnValue;
}

QString RestApi::get_saldo(QString kortin_numero, QString method)
{
    site_url = "http://localhost:3000/api/tilit/kortti/";
    site_url += kortin_numero;
    QNetworkRequest request(site_url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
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
        QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
        QJsonArray json_array = json_doc.array();

        returnValue = QString::number(json_array.at(0)[method].toInt());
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
