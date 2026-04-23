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

QString RestApi::adminLogin(QString username, QString password)
{
    site_url = "http://localhost:3000/api/admin/login";
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    request.setHeaders(headers);
    QJsonObject tiedot;
    tiedot.insert("username", username); // Request body
    tiedot.insert("password", password);
    QJsonDocument doc(tiedot);
    QByteArray data = doc.toJson();

    QNetworkReply *reply = manager->post(request, data);
    QEventLoop loop;
    QString returnValue;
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

        returnValue = json_object["token"].toString();
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    return returnValue;
}

QString RestApi::createAdmin(QString username, QString password)
{
    site_url = "http://localhost:3000/api/admin";
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    request.setHeaders(headers);

    QJsonObject tiedot;
    tiedot.insert("username", username); // Request body
    tiedot.insert("password", password);
    QJsonDocument doc(tiedot);
    QByteArray data = doc.toJson();

    QNetworkReply *reply = manager->post(request, data);
    QEventLoop loop;
    QString returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue, &loop]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            loop.quit();
            return;
        }

        loop.quit();
    });

    loop.exec();
    returnValue = QString::number(reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt()); // Used to return HTTP status codes instead of REST API messages.
    return returnValue;
}

QString RestApi::deleteAdmin(int id, QString token)
{
    site_url = "http://localhost:3000/api/admin/";
    site_url += QString::number(id);
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8()); // Auth header that we need to be able to use the token.
    request.setHeaders(headers);

    QNetworkReply *reply = manager->deleteResource(request);
    QEventLoop loop; // This is used to ensure that the lamda function finishes executing before this function returns anything.
    QString returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue, &loop]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            loop.quit();
            return;
        }
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    returnValue = QString::number(reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt());
    return returnValue;
}

QString RestApi::changeAdminPass(int id, QString password, QString token)
{
    site_url = "http://localhost:3000/api/admin/";
    site_url += QString::number(id);
    site_url += "/password";
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);

    QJsonObject tiedot;
    tiedot.insert("password", password); // Request body
    QJsonDocument doc(tiedot);
    QByteArray data = doc.toJson();
    QNetworkReply *reply = manager->put(request, data);
    QEventLoop loop;
    QString returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue, &loop]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            loop.quit();
            return;
        }
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    returnValue = QString::number(reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt());
    return returnValue;
}

QString RestApi::getAdminIdByName(QString username, QString token)
{
    site_url = "http://localhost:3000/api/admin/id/";
    site_url += username;
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);

    QNetworkReply *reply = manager->get(request);
    QEventLoop loop;
    QString returnValue;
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

        returnValue = QString::number(json_object["idAdmin"].toInt());
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    return returnValue;
}

QString RestApi::asiakasById(int id, QString method, QString token)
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

QString RestApi::createAsiakas(QString etunimi, QString sukunimi, QString osoite, QString puhelinnumero, QString token)
{
    site_url = "http://localhost:3000/api/asiakkaat";
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);

    QJsonObject tiedot;
    tiedot.insert("etunimi", etunimi); // Request body
    tiedot.insert("sukunimi", sukunimi);
    tiedot.insert("osoite", osoite);
    tiedot.insert("puhelinnumero", puhelinnumero);

    QJsonDocument doc(tiedot);
    QByteArray data = doc.toJson();
    QNetworkReply *reply = manager->post(request, data);
    QEventLoop loop;
    QString returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue, &loop]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            loop.quit();
            return;
        }
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    returnValue = QString::number(reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt());
    return returnValue;
}

QString RestApi::deleteAsiakas(int id, QString token)
{
    site_url = "http://localhost:3000/api/asiakkaat/";
    site_url += QString::number(id);
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);
    QNetworkReply *reply = manager->deleteResource(request);

    QEventLoop loop;
    QString returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue, &loop]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            loop.quit();
            return;
        }
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    returnValue = QString::number(reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt());
    return returnValue;
}

QString RestApi::editAsiakas(int id, QString etunimi, QString sukunimi, QString osoite, QString puhelinnumero, QString token)
{
    site_url = "http://localhost:3000/api/asiakkaat/";
    site_url += QString::number(id);
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);

    QJsonObject tiedot;
    tiedot.insert("etunimi", etunimi); // Request body
    tiedot.insert("sukunimi", sukunimi);
    tiedot.insert("osoite", osoite);
    tiedot.insert("puhelinnumero", puhelinnumero);

    QJsonDocument doc(tiedot);
    QByteArray data = doc.toJson();
    QNetworkReply *reply = manager->put(request, data);
    QEventLoop loop;
    QString returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue, &loop]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            loop.quit();
            return;
        }
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    returnValue = QString::number(reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt());
    return returnValue;
}

QString RestApi::asiakasIdByName(QString firstname, QString lastname, QString token, int iterator) // You can leave firstname or lastname as "", only one must be filled.
{
    site_url = "http://localhost:3000/api/asiakkaat/search";
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);

    QJsonObject tiedot;
    tiedot.insert("etunimi", firstname); // Request body
    tiedot.insert("sukunimi", lastname);
    QJsonDocument doc(tiedot);
    QByteArray data = doc.toJson();
    QNetworkReply *reply = manager->post(request, data);
    QEventLoop loop;
    QString returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue, &iterator, &loop]() {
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

        returnValue = (QString::number(json_array.at(iterator)["idAsiakas"].toInt()));
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    return returnValue;
}

QString RestApi::createTili(int idAsiakas, int saldo, int luotto, QString token)
{
    site_url = "http://localhost:3000/api/tilit";
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);

    QJsonObject tiedot;
    tiedot.insert("idAsiakas", idAsiakas); // Request body
    tiedot.insert("saldo", saldo);
    if(luotto != 0){
        tiedot.insert("luottoraja", luotto);
    }

    QJsonDocument doc(tiedot);
    QByteArray data = doc.toJson();
    QNetworkReply *reply = manager->post(request, data);
    QEventLoop loop;
    QString returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue, &loop]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            loop.quit();
            return;
        }
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    returnValue = QString::number(reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt());
    return returnValue;
}

QString RestApi::deleteTili(int tiliNumero, QString token)
{
    site_url = "http://localhost:3000/api/tilit/";
    site_url += QString::number(tiliNumero);
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);

    QNetworkReply *reply = manager->deleteResource(request);
    QEventLoop loop;
    QString returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue, &loop]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            loop.quit();
            return;
        }
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    returnValue = QString::number(reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt());
    return returnValue;
}

QStringList RestApi::getTiliByAsiakasId(int asiakasId, QString token)
{
    site_url = "http://localhost:3000/api/tilit/asiakas/";
    site_url += QString::number(asiakasId);
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);

    QNetworkReply *reply = manager->get(request);
    QEventLoop loop;
    QStringList returnValue;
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
        QJsonArray json_array = json_doc.array();
        for (int i = 0; i < json_array.size(); i++ ){
            returnValue.append(QString::number(json_array.at(i)["Tilinumero"].toInt()));
        }
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    return returnValue;
}

QStringList RestApi::getTiliTiedotByAsiakasId(int asiakasId, QString token)
{
    site_url = "http://localhost:3000/api/tilit/asiakas/";
    site_url += QString::number(asiakasId);
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);

    QNetworkReply *reply = manager->get(request);
    QEventLoop loop;
    QStringList returnValue;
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
        QJsonArray json_array = json_doc.array();

        for (int i = 0; i < json_array.size(); i++ ){
            QString tili;
            if (json_array.at(i)["Luottoraja"].isNull()){
                tili ="Dedit tili: ";
            }
            else{
                tili = "Credit tili: ";
            }
            tili.append(QString::number(json_array.at(i)["Tilinumero"].toInt()));
            tili.append(" ");
            if (json_array.at(i)["Luottoraja"].isNull()){
                tili.append("Saldo ");
                tili.append(QString::number(json_array.at(i)["Saldo"].toInt()));
            }
            else{
                tili.append("Luottoraja ");
                tili.append(QString::number(json_array.at(i)["Luottoraja"].toInt()));

            }
            returnValue.append(tili);
        }
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    return returnValue;
}

QStringList RestApi::getLuottoTili(int asiakasId, QString token)
{
    site_url = "http://localhost:3000/api/tilit/asiakas/";
    site_url += QString::number(asiakasId);
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);

    QNetworkReply *reply = manager->get(request);
    QEventLoop loop;
    QStringList returnValue;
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
        QJsonArray json_array = json_doc.array();
        for (int i = 0; i < json_array.size(); i++ ){
            if (json_array.at(i)["Luottoraja"].isNull()){

            }
            else{
                returnValue.append(QString::number(json_array.at(i)["Tilinumero"].toInt()));
            }
        }
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    return returnValue;
}

QString RestApi::editLuotto(int tiliNumero, int luottoRaja, QString token)
{
    site_url = "http://localhost:3000/api/tilit/";
    site_url += QString::number(tiliNumero);
    site_url += "/luottoraja";
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);

    QJsonObject tiedot;
    tiedot.insert("luottoraja", luottoRaja); // Request body
    QJsonDocument doc(tiedot);
    QByteArray data = doc.toJson();
    QNetworkReply *reply = manager->put(request, data);
    QEventLoop loop;
    QString returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue, &loop]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            loop.quit();
            return;
        }
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    returnValue = QString::number(reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt());
    return returnValue;
}

QString RestApi::createKortti(QString idKortti, int idAsiakas, QString secCode, int tiliNumero, QString pin, QString token)
{
    site_url = "http://localhost:3000/api/kortti";
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);

    QJsonObject tiedot;
    tiedot.insert("idKortti", idKortti);    // Request body
    tiedot.insert("idAsiakas", idAsiakas);
    tiedot.insert("secCode", secCode);
    tiedot.insert("tilinumero", tiliNumero);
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
            reply->deleteLater();
            loop.quit();
            return;
        }
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    returnValue = QString::number(reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt());
    return returnValue;
}

QString RestApi::deleteKortti(QString idKortti, QString token)
{
    site_url = "http://localhost:3000/api/kortti/";
    site_url += idKortti;
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);

    QNetworkReply *reply = manager->deleteResource(request);
    QEventLoop loop;
    QString returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue, &loop]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            loop.quit();
            return;
        }
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    returnValue = QString::number(reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt());
    return returnValue;
}

QString RestApi::changePin(QString idKortti, QString pin, QString token)
{
    site_url = "http://localhost:3000/api/kortti/";
    site_url += idKortti;
    site_url += "/pin";
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);

    QJsonObject tiedot;
    tiedot.insert("pin", pin);  // Request body
    QJsonDocument doc(tiedot);
    QByteArray data = doc.toJson();
    QNetworkReply *reply = manager->put(request, data);
    QEventLoop loop;
    QString returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue, &loop]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            loop.quit();
            return;
        }
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    returnValue = QString::number(reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt());
    return returnValue;
}

QString RestApi::lockKortti(QString idKortti, bool locked)
{
    site_url = "http://localhost:3000/api/kortti/";
    site_url += idKortti;
    site_url += "/lock";
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    request.setHeaders(headers);

    QJsonObject tiedot;
    tiedot.insert("lukittu", locked);  // Request body
    QJsonDocument doc(tiedot);
    QByteArray data = doc.toJson();
    QNetworkReply *reply = manager->put(request, data);
    QEventLoop loop;
    QString returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue, &loop]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            loop.quit();
            return;
        }
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    returnValue = QString::number(reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt());
    return returnValue;
}

QString RestApi::linkKortti(QString idKortti, int tiliNumero, QString token)
{
    site_url = "http://localhost:3000/api/kortti/link";
    QNetworkRequest request(site_url);
    headers.append(QHttpHeaders::WellKnownHeader::ContentType, "application/json");
    headers.append(QHttpHeaders::WellKnownHeader::Authorization, u"Bearer " + token.toUtf8());
    request.setHeaders(headers);

    QJsonObject tiedot;
    tiedot.insert("idKortti", idKortti);  // Request body
    tiedot.insert("tilinumero", tiliNumero);
    QJsonDocument doc(tiedot);
    QByteArray data = doc.toJson();
    QNetworkReply *reply = manager->post(request, data);
    QEventLoop loop;
    QString returnValue;
    QObject::connect(reply, &QNetworkReply::finished, [reply, this, &returnValue, &loop]() {
        // Tarkistetaan verkkovirheet
        if (reply->error() != QNetworkReply::NoError) {
            qWarning() << "Network error:" << reply->errorString();
            reply->deleteLater();
            loop.quit();
            return;
        }
        reply->deleteLater();

        loop.quit();
    });

    loop.exec();
    returnValue = QString::number(reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt());
    return returnValue;
}
