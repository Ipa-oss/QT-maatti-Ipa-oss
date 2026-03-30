const mysql = require('mysql2');

const db = mysql.createConnection({
    host: process.env.DB_HOST,
    user: process.env.DB_USER,
    password: process.env.DB_PASSWORD,
    database: process.env.DB_NAME,
    port: process.env.DB_PORT
});

// .env-esimerkki - katso myös sql tiedoston loppu

// PORT= Express.js:n portti 
// DB_HOST= tietokantapalvelimen osoite, yleensä localhost
// DB_USER= mysql käyttäjä, esim. USER
// DB_PASSWORD= mysql salasana, esim. PASSWORD
// DB_NAME= tietokannan nimi
// DB_PORT= mysql portti

db.connect((err) => {
    if (err) {
        console.error('Virhe yhdistäessä:', err);
        // process.exit(1);
    } 
    else console.log('Yhdistetty tietokantaan');
});

module.exports = db;