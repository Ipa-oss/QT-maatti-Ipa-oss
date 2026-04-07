const db = require('../config/db');

const tili = {
    getTili: (tilinumero, callback) => {
        db.query('SELECT * FROM tilit WHERE Tilinumero = ?', [tilinumero], (err, results) => {
            if (err) return callback(err);
            callback(null, results);
        });
    },
    getTiliByKortti: (idKortti, callback) => {
        db.query('SELECT t.* FROM tilit t JOIN kortti_tilit kt ON t.Tilinumero = kt.Tilinumero join kortti k ON kt.idKortti = k.idKortti WHERE k.idKortti = ?', 
            [idKortti], (err, results) => {
            if (err) return callback(err);
            callback(null, results);
        });
    },
    createTili: (tiliData, callback) => {
        const { idAsiakas, saldo, luottoraja } = tiliData;
        db.query('INSERT INTO tilit (idAsiakas, Saldo, Luottoraja) VALUES (?, ?, ?)', 
            [idAsiakas, saldo, luottoraja], (err, result) => {
                if (err) return callback(err);
                callback(null, { Tilinumero: result.insertId, ...tiliData });
            });
    },
    /* createTili body esim:
    {
    "idAsiakas": 1,
    "saldo": 100,
    "luottoraja": 500
    }

    ilman luottorajaa:
    {
    "idAsiakas": 1,
    "saldo": 1000
    */
    
    
    editSaldo: (tilinumero, saldo, idKortti, callback) => {
        if (idKortti) {
            // Ensin tarkistetaan, että kortti on linkitetty tiliin
            db.query('SELECT * FROM kortti_tilit WHERE idKortti = ? AND Tilinumero = ?', [idKortti, tilinumero], (err, results) => {
                if (err) return callback(err);
                if (!results || results.length === 0) {
                    const error = new Error('Kortti ei ole linkitetty tähän tiliin');
                    error.sqlState = '45000';
                    error.sqlMessage = 'Kortti ei ole linkitetty tähän tiliin';
                    return callback(error);
                }
                // Kortti on linkitetty tiliin, jatketaan saldon päivittämistä
                db.query('SET @kortti_id = ?', [idKortti], (err) => {
                    if (err) return callback(err);
                    db.query('UPDATE tilit SET Saldo = ? WHERE Tilinumero = ?', [saldo, tilinumero], (err, result) => {
                        if (err) return callback(err);
                        callback(null, result);
                    });
                });
            });
        } else {
            // Päivitetään saldo ilman korttinumeroa
            db.query('UPDATE tilit SET Saldo = ? WHERE Tilinumero = ?', [saldo, tilinumero], (err, result) => {
                if (err) return callback(err);
                callback(null, result);
            });
        }
    },
    /* editSaldo body esim:
    {
        "saldo": 100
        "idKortti": "06000640F7"
    }
    */
    deleteTili: (tilinumero, callback) => {
        db.query('DELETE FROM tilit WHERE Tilinumero = ?', [tilinumero], (err, result) => {
            if (err) return callback(err);
            callback(null, result);
        });
    },
};

module.exports = tili;