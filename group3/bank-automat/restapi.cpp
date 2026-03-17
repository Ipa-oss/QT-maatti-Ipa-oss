#include "restapi.h"

RestApi::RestApi() {
    QNetworkRequest request(site_url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    manager = new QNetworkAccessManager();
}

void RestApi::buttonClickHandler()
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

        reply->deleteLater();
    });
}
