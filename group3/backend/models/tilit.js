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
        const { idAsiakas, Saldo, Luottoraja } = tiliData;
        db.query('INSERT INTO tilit (idAsiakas, Saldo, Luottoraja) VALUES (?, ?, ?)', 
            [idAsiakas, Saldo, Luottoraja], (err, result) => {
                if (err) return callback(err);
                callback(null, { Tilinumero: result.insertId, ...tiliData });
            });
    },
    /* createTili body esim:
    {
    "idAsiakas": 1,
    "Saldo": 100,
    "Luottoraja": 500
    }
    */
    editSaldo: (tilinumero, Saldo, callback) => {
        db.query('UPDATE tilit SET Saldo = ? WHERE Tilinumero = ?', [Saldo, tilinumero], (err, result) => {
            if (err) return callback(err);
            callback(null, result);
        });
    },
    /* editSaldo body esim:
    {
        "Saldo": 100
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