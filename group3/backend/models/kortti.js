const db = require('../config/db');
const bcrypt = require('bcrypt');

const kortti = {
    createKortti: (korttiData, callback) => {
        const { idAsiakas, secCode, tilinumero, pin } = korttiData;
        db.query('INSERT INTO kortti (Pin, SecCode, Exp, idAsiakas ) VALUES (?, ?, curdate() + INTERVAL 10 YEAR, ?)', 
            [pin, secCode, idAsiakas], (err, result) => {
                if (err) {
                    const korttiErr = new Error();
                    korttiErr.errorType = 'KORTTI_INSERT_FAILED';
                    return callback(korttiErr);
                }
                db.query('INSERT INTO kortti_tilit (idKortti, Tilinumero) VALUES (?, ?)',
                    [result.insertId, tilinumero],(err) => {
                        if (err) {
                            const linkErr = new Error();
                            linkErr.errorType = 'KORTTI_TILIT_INSERT_FAILED';
                            return callback(linkErr);
                        }
                        callback(null, { idKortti: result.insertId, ...korttiData });
                    }
                )
            }
        );
    },
    /* createKortti body esim:
    {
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
    }
    /* checkPin body esim:
    {
        "idKortti": 1,
        "pin": "1234"
    }
    */


};

module.exports = kortti;