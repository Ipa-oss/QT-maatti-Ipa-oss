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
    }
    */
    
    
    editSaldo: (tilinumero, saldo, idKortti, callback) => {
        // Ensin tarkistetaan, että kortti on linkitetty tiliin
        db.query('SELECT * FROM kortti_tilit WHERE idKortti = ? AND Tilinumero = ?', [idKortti, tilinumero], (err, results) => {
            if (err) return callback(err);
            if (!results || results.length === 0) {
                const error = new Error('Kortti ei ole linkitetty tähän tiliin');
                error.sqlState = '45000';
                error.sqlMessage = 'Kortti ei ole linkitetty tähän tiliin';
                return callback(error);
            }
            db.query('SET @kortti_id = ?', [idKortti], (err) => {
                if (err) return callback(err);
                db.query('UPDATE tilit SET Saldo = ? WHERE Tilinumero = ?', [saldo, tilinumero], (err, result) => {
                    if (err) return callback(err);
                    callback(null, result);
                });
            });
        });
    },
    /* editSaldo body esim:
    {
        "saldo": 100
    }
        muista että luottokortilla saldo nousee kun rahaa nostetaan automattista
    */
    deleteTili: (tilinumero, callback) => {
        db.query('DELETE FROM kortti_tilit WHERE Tilinumero = ?', [tilinumero], (err, resultKT) => {
            if (err) return callback(err);
            db.query('DELETE FROM tilit WHERE Tilinumero = ?', [tilinumero], (err, resultT) => {
                if (err) return callback(err);
                callback(null, resultT);
            });
        });
    },
    editLuotto: (tilinumero, luottoraja, callback) => {
        db.query('UPDATE tilit SET Luottoraja = ? WHERE Tilinumero = ?', [luottoraja, tilinumero], (err, result) => {
            if (err) return callback(err);
            callback(null, result);
        });
    },
    /* editLuotto body esim:
    {
        "luottoraja": 1000
    }
    */
    getTiliByAsiakas: (idAsiakas, callback) => {
        db.query('SELECT * FROM tilit WHERE idAsiakas = ?', [idAsiakas], (err, results) => {
            if (err) return callback(err);
            callback(null, results);
        });
    }
};

module.exports = tili;