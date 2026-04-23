const mysql = require('mysql2');

const db = mysql.createConnection({
    host: process.env.DB_HOST,
    user: process.env.DB_USER,
    password: process.env.DB_PASSWORD,
    database: process.env.DB_NAME,
    port: process.env.DB_PORT
});

// .env-esimerkki

// PORT= Express.js:n portti 
// DB_HOST= tietokantapalvelimen osoite, yleensä localhost
// DB_USER= mysql käyttäjä, esim. USER
// DB_PASSWORD= mysql salasana, esim. PASSWORD
// DB_NAME= tietokannan nimi
// DB_PORT= mysql portti
// JWT_SECRET=supersecretsecret
// JWT_ADMIN_SECRET=supersecretadminsecret

// tehdään käyttäjä ja annetaan sille oikeudet pankki-tietokantaan, jotta backend saa yhteyden tietokantaan.
// korvaa USER ja PASSWORD haluamillasi arvoilla.
// muista lisätä tiedot .env-tiedostoon muodossa DB_USER=USER ja DB_PASSWORD=PASSWORD

// MySQL-käsky käyttäjän luomiseen ja oikeuksien antamiseen:
// CREATE USER IF NOT EXISTS 'USER'@'%' IDENTIFIED BY 'PASSWORD';
// GRANT ALL PRIVILEGES ON pankki.* TO 'USER'@'%';
// FLUSH PRIVILEGES;

db.connect((err) => {
    if (err) {
        console.error('Virhe yhdistäessä:', err);
        // process.exit(1);
    } 
    else console.log('Yhdistetty tietokantaan');
});

module.exports = db;
