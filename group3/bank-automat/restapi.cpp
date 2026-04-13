#include "restapi.h"

RestApi::RestApi() {
    manager = new QNetworkAccessManager();
    QHttpHeaders headers;
}

QString RestApi::login(QString kortin_numero, QString pin)
{
    site_url = "http://localhost:3000/api/login";
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    request.setHeaders(headers);

    QJsonObject tiedot;
    tiedot.insert("idKortti", kortin_numero); // Request body
    tiedot.insert("pin", pin);
    QJsonDocument doc(tiedot);
    QByteArray data = doc.toJson();

    QNetworkReply *reply = manager->post(request, data);

    QEventLoop loop;
    QString returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue, &loop]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            QByteArray response_data = reply->readAll();
            QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
            QJsonObject json_object = json_doc.object();
            if(json_object["locked"].toBool()){
                returnValue = "lukittu";
                reply->deleteLater();
                loop.quit();
                return returnValue;
            }
            else{
                reply->deleteLater();
                loop.quit();
                return returnValue;
            }
        }

        QByteArray response_data = reply->readAll();
        QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
        QJsonObject json_object = json_doc.object();

        returnValue = json_object["token"].toString(); // Katsotaan oliko saldon muuttaminen true/false.

        reply->deleteLater();

        loop.quit();
        return returnValue;
    });

    loop.exec();
    return returnValue;
}

QString RestApi::kaikki_asiakkaat(int id, QString method, QString token)
{
    site_url = "http://localhost:3000/api/asiakkaat/";
    site_url += QString::number(id);
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);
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

QString RestApi::kortti(QString id, QString method, QString token)
{
    site_url = "http://localhost:3000/api/kortti/";
    site_url += id;
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);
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

bool RestApi::put_saldo(QString tili, int saldo, QString token)
{
    site_url = "http://localhost:3000/api/tilit/";
    site_url += tili;
    site_url += "/saldo";
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);

    QJsonObject tiedot;
    tiedot.insert("saldo", saldo); // Request body
    QJsonDocument doc(tiedot);
    QByteArray data = doc.toJson();

    QNetworkReply *reply = manager->put(request, data);

    QEventLoop loop;
    bool returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue, &loop]() {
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

        returnValue = json_object["ok"].toBool(false); // Katsotaan oliko saldon muuttaminen true/false.

        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    return returnValue;
}

void RestApi::get_saldo(QString kortin_numero, QString method, QString token)
{
    site_url = "http://localhost:3000/api/tilit/kortti/";
    site_url += kortin_numero;
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);
    QNetworkReply *reply = manager->get(request);

    QString returnValue[2];
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, method, &returnValue]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            return;
        }

        QByteArray response_data = reply->readAll();
        QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
        QJsonArray json_array = json_doc.array();

        returnValue[0] = QString::number(json_array.at(0)[method].toInt());
        emit korttiChecker(returnValue[0]);

        returnValue[1] = QString::number(json_array.at(1)[method].toInt());
        emit korttiChecker(returnValue[1]);

        reply->deleteLater();

    });
}

bool RestApi::lukitseKortti(QString kortti, bool lukittu)
{
    site_url = "http://localhost:3000/api/kortti/";
    site_url += kortti;
    site_url += "/lock";
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    request.setHeaders(headers);

    QJsonObject tiedot;
    tiedot.insert("lukittu", lukittu); // Request body
    QJsonDocument doc(tiedot);
    QByteArray data = doc.toJson();

    QNetworkReply *reply = manager->put(request, data);

    QEventLoop loop;
    bool returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue, &loop]() {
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
        qDebug()<< "Vastaus"<< json_object;

        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    return returnValue;
}