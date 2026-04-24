# QT-maatti

Tämä github repositorio sisältää keväällä 2026 tehtyyn pankkiautomaattiprojektiin käytetyt koodit ja dokumentaation. Projektissa yhdistyy Qt-käyttöliittymä, express.js backend, MySQL tietokanta, fyysinen RFID-kortinlukija ja HTTP-liitokset backendiin. Lisäksi projektia varten tehtiin pankin henkilökunnalle sovellus, jolla he voivat hallita tietokantaa. Tarkempi dokumentaatio löytyy repositorion [documents](https://github.com/tvt25spl-bank/group_3/tree/main/group3/documents) kansiosta.

Projektia kuvaava video löytyy [YouTubesta](https://youtu.be/Rt9y4zEiG9c).

![alt text](https://github.com/tvt25spl-bank/group_3/blob/main/group3/documents/Poster_SPL03.png "Posteri")

## MySQL-tietokanta

![alt text](https://github.com/tvt25spl-bank/group_3/blob/main/group3/documents/PankkiProjekti_ER_diagram.png "MYSQL Tietokanta")

### Taulukot
- **asiakas**: Asiakastiedot kuten nimi, osoite ja puhelinnumero.
- **kortti**: Maksukorttitiedot. Kortti voi toimia käteiskorttina ja luottokorttina samanaikaisesti.
- **tilit**: Asiakkaiden pankkitilit. Normaali pankkitili erotellaan luottotilistä asettamalla luottoraja NULL-arvoksi.
- **tilitapahtumat**: Tilien käyttöhistoria. Tallentaa tapahtuman, summan ja ajan, kun tiliä käytetään.
- **kortti_tilit**: Yhdistävä taulu kortin ja tilin välillä monesta moneen yhteyttä varten.
- **admin**: Pankkityöntekijöiden käyttäjätiedot.

### Triggerit ja Turvallisuus
- Tietokantaan on rakennettu triggeri tarkistamaan tulevat nostot, jotta ne eivät ylitä luottorajaa (credit) tai vie saldoa negatiiviseksi (debit).
- Tietokannasta löytyy myös triggeri tallentamaan kaikki nostot tilitapahtumat tauluun.
- Korttien PIN-koodit ja Admin käyttäjien salasanat on salattu hashillä.

### Suhteet
- Asiakkaalla voi olla useita kortteja ja tilejä
- Jokaisella kortilla voi olla useampi tili.
- Jokainen tili voidaan yhdistää useisiin kortteihin.
- Asiakas voi omistaa kortin, joka yhdistyy toisen asiakkaan tiliin.

## Qt-käyttöliittymä (Vastuuhenkilö: Ilari Bäckman)

![alt text](https://github.com/tvt25spl-bank/group_3/blob/main/group3/documents/Paakayttoliittyma.png "Pankkiautomaatin pääkäyttöliittymä")

### Rakenne

Qt-käyttöliittymä on Qt:n Designer työkalulla tehty. Käyttöliittymä periytyy aina edellisestä näkymästä, jotta UI pysyisi yhden ikkunan sisällä, kuten pankkiautomaateissa yleisesti on tapana.

Käyttöliittymässä tieto syötetään nappien avulla. Tämä mahdollistaa helppokäyttöisen käyttöliittymän kosketusnäytöllisille pankkiautomaateille ja nappipohjainen käyttöliittymä myös vähentää SQL-injektioriskejä.

Sovelluksen logiikka toimii pääosin käyttöliittymän sisällä. Käyttöliittymä tulkitsee Qt-puolen REST API:n välittämät virheilmoitukset ja kutsuu sen yleisiä funktioita tietyssä järjestyksessä. Toisin sanoen erilaiset logiikkapolut, kuten rahan nosto, on tehty käyttöliittymään eikä Qt-puolen REST API:in.

Käyttöliittymässä on käytössä ajastimia. Pin-näkymässä on käytössä kymmenen sekunnin ajastin ja muissa näkymissä on käytössä kolmenkymmenen sekunnin ajastin. Kun ajastimesta loppuu aika, käyttäjän pitää syöttää kortti uudestaan laitteeseen.

Käyttöliittymä kutsuu sovelluksen muita osia pointterien avulla.

## express.js backend (Vastuuhenkilö: Daniel Nylander)

Backend yhdistää Qt-sovelluksen MySQL-tietokantaan Express.js:llä rakennetun REST API:n välityksellä. REST API käsittelee Qt-sovelluksista tulevat pyynnöt, reitittää ne oikeille tietokantatapahtumille ja palauttaa vastaukset sovellukseen. API hallitsee käyttäjätodennusta ja valtuutusta, turvaa arkaluonteiset tiedot, kuten PIN-koodit ja salasanat, salaamalla ne ennen tietokantaan tallentamista, sekä ylläpitää JWT-pohjaisia web-tokeneita istuntojen hallintaa varten.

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
JWT_ADMIN_SECRET=supersecretadminsecret
```
## RFID-Kortinlukija (Vastuuhenkilö: Juha Katajamaa)
Projektissa käytetään kuvan mukaista RFID-kortinlukijaa ja kortteja

![alt text](https://github.com/tvt25spl-bank/group_3/blob/main/group3/documents/kortinlukijaKuva.jpg "Kortinlukija")

Laite toimii liittämällä se tietokoneen sarjaporttiin. Ohjelma avaa kortinlukijan portin ja lukee laitteelle syötetyn kortin numeron. Kortin numeroa ohjelma käyttää sisäänkirjautumiseen ja asiakas tietojen hakemiseen.

## HTTP-liitokset backendiin (Vastuuhenkilö: Jarkko Huhtala)
HTTP-liitoksilla tarkoitetaan työkaluja/funktioita, jotka yhdistävät Qt-frontendin RestApi-backendin kanssa ja mahdollistavat niiden välisen kommunikaation käyttäen HTTP request methodeja esimerkiksi: POST, PUT, GET ja DELETE.

Tämän avulla voimme hakea tietoa, mitä tarvitsemme pankkiautomaatin toimintaan MySQL-tietokannasta REST API:n kautta.
Tärkeimmät luokat mitä Qt:n puolella käytetään ovat: QNetworkAccessManager, QEventLoop ja QHttpHeaders. QNetworkAccessManagerin kanssa tarvitsemme luokat REST API:n vastauksien lukemiseen, esim: QNetworkReply, QJsonDocument, -Array ja -Object.

Yksinkertaisesti selitettynä kaikki funktiot toimivat samalla tavalla: Annetaan verkko-osoite, jolla kutsutaan REST API:a käyttäen jotain HTTP-request methodia, tarvittaessa JSON body:n kanssa. Jos pyyntö menee läpi saamme vastauksen, jonka voimme lukea QJsonDocumenttina ja päättää mitä palautamme QT:n puolelle.
Tarvittu verkko-osoite tulee REST API:n kautta. Niitä käyttäen valitsemme, mitä me pyydämme.

Token on lisätty jokaiseen funktioon, jotka tarvitsevat sitä käyttämään WellKnownHeaderistä "Authorization" headeria. Tämä header on täysin sama, kuin esimerkiksi Postmanin bearer auth header.

## Henkilökunnan sovellus
![alt text](https://github.com/tvt25spl-bank/group_3/blob/main/group3/documents/Admin_Menunakyma.png "Adminsovelluksen menu")

Bank-Administerer on pankin henkilökunnan käyttöön suunniteltu hallintosovellus. Sovelluksen avulla pankin työntekijät voivat hallita asiakkaiden henkilö-, tili- ja korttitietoja.

Sovellus on rakennettu C++:lla käyttäen Qt-kehystä ja se kommunikoi REST API:n kautta MySQL tietokannan kanssa.

### Sovelluksen ikkunat
- **Kirjautumisikkuna (mainwindow)**: Admin-käyttäjän kirjautuminen tunnuksella ja salasanalla
- **Päävalikko (menu)**: Päänavigaatio sovelluksen eri osiin
- **Asiakas hallinta (asiakas)**: Asiakkaiden etsiminen ja hallinta
- **Tilien hallinta (tili)**: Asiakkaiden pankkitilien hallinta
- **Korttien hallinta (kortti)**: Pankkkorttien hallinta
- **Admin hallinta (adminwindow)**: Admin käyttäjien hallinta
