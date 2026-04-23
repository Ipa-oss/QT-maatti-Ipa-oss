const db = require('../config/db');
const bcrypt = require('bcrypt');

const kortti = {
    createKortti: (korttiData, callback) => {
        const { idKortti, idAsiakas, secCode, tilinumero, pin } = korttiData;
        db.query('INSERT INTO kortti (idKortti, Pin, SecCode, Exp, idAsiakas ) VALUES (?, ?, ?, curdate() + INTERVAL 10 YEAR, ?)', 
            [idKortti, pin, secCode, idAsiakas], (err, result) => {
                if (err) {
                    const korttiErr = new Error();
                    korttiErr.errorType = 'KORTTI_INSERT_FAILED';
                    return callback(korttiErr);
                }
                // tämän rakenteen voisi varmaan muuttaa nyt koska idKortti on määritetty bodyssä eikä insertIdnä.
                db.query('INSERT INTO kortti_tilit (idKortti, Tilinumero) VALUES (?, ?)',
                    [idKortti, tilinumero],(err) => {
                        if (err) {
                            const linkErr = new Error();
                            linkErr.errorType = 'KORTTI_TILIT_INSERT_FAILED';
                            return callback(linkErr);
                        }
                        callback(null, { idKortti: result.insertId, ...korttiData });
                    }
                );
            }
        );
    },
    /* createKortti body esim:
    {
        "idKortti": "06000640F7",
        "idAsiakas": 1,
        "secCode": "123",
        "tilinumero": 1,
        "pin": "1234" 
    }
    */
    getKorttiById: (idKortti, callback) => {
        db.query('SELECT * FROM kortti WHERE idKortti = ?', [idKortti], (err, results) => {
            if (err) return callback(err);
            callback(null, results[0]);
        });
    },
    checkPin: (korttiId, pin, callback) => {
        db.query('SELECT Pin FROM kortti WHERE idKortti = ?', [korttiId], (err, results) => {
            if (err) return callback(err);
            if (results.length === 0) return callback(null, null); // Korttia ei löydy palautetaan null.
            const storedPin = results[0].Pin;
            bcrypt.compare(pin, storedPin, (err, isMatch) => {
                if (err) return callback(err);
                callback(null, isMatch);
            });
        });
    },
    /* checkPin body esim:
    {
        "idKortti": "06000640F7",
        "pin": "1234"
    }
    */
    linkKortti: (idKortti, tilinumero, callback) => {
        db.query('INSERT INTO kortti_tilit (idKortti, Tilinumero) VALUES (?, ?)', [idKortti, tilinumero], (err) => {
            if (err) return callback(err);
            callback(null, { idKortti, tilinumero });
        });
    },
    /* linkKortti body esim:
    {
        "idKortti": "06000640F7",
        "tilinumero": 1
    }
    */
    lockKortti: (lukittu, idKortti, callback) => {
        db.query('UPDATE kortti SET Lukittu = ? WHERE idKortti = ?', [lukittu, idKortti], (err, result) => {
            if (err) return callback(err);
            callback(null, result);
        });
    },
    /* lockKortti body esim:
    {
        "lukittu": true
    }
        ei "true" vain true 
        toimii myös 1 ja 0 truen ja falsen tilalta
    */
    deleteKortti: (idKortti, callback) => {
        db.query('DELETE FROM kortti_tilit WHERE idKortti = ?', [idKortti], (err, resultKT) => {
            if (err) return callback(err);
            db.query('DELETE FROM kortti WHERE idKortti = ?', [idKortti], (err, resultK) => {
                if (err) return callback(err);
                callback(null, resultK);
            });
        });
    },
    changePin: (idKortti, newPin, callback) => {
        db.query('UPDATE kortti SET Pin = ? WHERE idKortti = ?', [newPin, idKortti], (err, result) => {
            if (err) return callback(err);
            callback(null, result);
        });
    }
    /* changePin body esim:
    {
        "pin": "5678"
    }
    */
};

module.exports = kortti;
