#include "restapi.h"

RestApi::RestApi() {
    manager = new QNetworkAccessManager();
    QHttpHeaders headers;
}

RestApi::~RestApi()
{
    delete manager;
    manager = nullptr;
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

QString RestApi::asiakkaat_by_id(int id, QString method, QString token)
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

QString RestApi::kortti(QString method, QString token)
{
    site_url = "http://localhost:3000/api/kortti";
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

        if(method == "SecCode" || method == "idAsiakas" || method == "Lukittu"){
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

void RestApi::get_tilitiedot(QString method, QString token)
{
    site_url = "http://localhost:3000/api/tilit/kortti/";
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);
    QNetworkReply *reply = manager->get(request);

    QObject::connect(reply, &QNetworkReply::finished, [reply, this, method]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            return;
        }

        QByteArray response_data = reply->readAll();
        QJsonDocument json_doc = QJsonDocument::fromJson(response_data);
        QJsonArray json_array = json_doc.array();

        QString returnValue1;
        QString returnValue2;
        returnValue1 = QString::number(json_array.at(0)[method].toInt());
        returnValue2 = QString::number(json_array.at(1)[method].toInt());
        emit korttiChecker(method, returnValue1, returnValue2);

        reply->deleteLater();
    });
}

QString RestApi::tili_tapahtumat(int order, QString token)
{
    site_url = "http://localhost:3000/api/kortti/tilitapahtumat";
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);

    QNetworkReply *reply = manager->get(request);

    QEventLoop loop;
    QString returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue, &order, &loop]() {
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

        returnValue = json_array.at(order)["Tapahtuma"].toString();
        returnValue.append(": ");
        returnValue.append(QString::number(json_array.at(order)["Summa"].toInt()));
        returnValue.append("€, Aika: ");
        returnValue.append(json_array.at(order)["Aika"].toString());

        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    return returnValue;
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