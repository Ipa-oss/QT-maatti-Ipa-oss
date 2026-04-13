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



## Henkilökunnan sovellus
