# QT-maatti

Tämä github repositorio sisältää keväällä 2026 tehtyyn pankkiautomaattiprojektiin käytetyt koodit ja dokumentaation. Projektissa yhdistyy Qt-käyttöliittymä, express.js backend, MySQL tietokanta, fyysinen RFID-kortinlukija ja HTTP-liitokset backendiin. Lisäksi projektia varten tehtiin pankin henkilökunnalle sovellus, jolla he voivat hallita tietokantaa. Tarkempi dokumentaatio löytyy repositorion [documents](https://github.com/tvt25spl-bank/group_3/tree/main/group3/documents) kansiosta.



## MySQL-tietokanta

![alt text](https://github.com/tvt25spl-bank/group_3/blob/main/group3/documents/PankkiProjekti_ER_diagram.png "MYSQL Tietokanta")

## Qt-käyttöliittymä (Vastuuhenkilö: Ilari Bäckman)

![alt text](https://github.com/tvt25spl-bank/group_3/blob/main/group3/documents/Paakayttoliittyma.png "Pankkiautomaatin pääkäyttöliittymä")

## express.js backend (Vastuuhenkilö: Daniel Nylander)

### Teknologia
- **Express.js** - Web-palvelin rakenne
- **MySQL** - Tietokanta
- **bcrypt** - Salasanan salaus
- **jwt** - Web tokenit
- **CORS** - Cross-Origin Resource Sharing

### .env esimerkki
```
PORT=3000
DB_HOST=localhost
DB_USER=mysql_user
DB_PASSWORD=your_mysql_password
DB_NAME=pankki
DB_PORT=3306
JWT_SECRET=supersecretsecret
```
## RFID-Kortinlukija (Vastuuhenkilö: Juha Katajamaa)
Projektissa käytetään kuvan mukaista RFID-kortinlukijaa ja kortteja

![alt text](https://github.com/tvt25spl-bank/group_3/blob/main/group3/documents/kortinlukija.png "Kortinlukija")

Laite toimii liittämällä se tietokoneen sarjaporttiin. Ohjelma avaa kortinlukijan portin ja lukee laitteelle syötetyn kortin numeron. Kortin numeroa ohjelma käyttää sisäänkirjautumiseen ja asiakas tietojen hakemiseen.

## HTTP-liitokset backendiin (Vastuuhenkilö: Jarkko Huhtala)
HTTP-liitoksilla tarkoitetaan työkaluja/funktioita jotka yhdistävät Qt-frontendin RestApi-backendin kanssa ja mahdollistaa niiden välisen kommunikaation käyttäen HTTP request methodeja esimerkiksi: POST, PUT, GET ja DeleteResouce.

Tämän avulla voimme hakea tietoa mitä tarvitsemme pankkiautomaatin tekemiseen Mysql tietokannasta RestApin kautta.
Tärkeimmät headerit mitä Qt:n puolella käytetään ovat: QNetworkAccessManager, QEventLoop ja QHttpHeaders. QNetworkAccessManagerin kanssa tarvitsemme headerit network replien lukemiseen esim: QNetworkReply, QJsonDocument - Array ja Object.

Simppelisti selitettynä kaikki funktiot toimivat saman lailla. Annat site_urllän jolla requestataan RestApia käyttäen jotain HTTP request methodia tarvittaessa body:n kanssa, jos request menee läpi saamme reply:n jonka voimme lukea QJsonDocumenttina ja päättää mitä palautamme QT:n puolelle.
Site_url tulee RestApin kautta, niitä käyttäen valitsemme mitä me haluamme requestaa.

Tokeni on lisätty jokaiseen funktioon mikä sitä tarvii käyttäen WellKnownHeader:istä "Authorization" headeria, tämä header on täysin sama entä esimerkiksi postmanin bearer auth headeri.

## Henkilökunnan sovellus
