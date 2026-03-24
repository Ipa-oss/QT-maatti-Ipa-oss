const db = require('../config/db');

const Asiakas = {
    getAll: (callback) => {
        db.query('SELECT * FROM asiakas', (err, results) => {
            if (err) return callback(err);
            callback(null, results);
        });
    },
    getById: (id, callback) => {
        db.query('SELECT * FROM asiakas WHERE idAsiakas = ?', [id], (err, results) => {
            if (err) return callback(err);
            callback(null, results[0]);
        });
    },
    getByPhone: (puhelin, callback) => {
        db.query('SELECT * FROM asiakas WHERE puhelinnumero = ?', [puhelin], (err, results) => {
            if (err) return callback(err);
            callback(null, results[0]);
        });
    },
    createAsiakas: (asiakasData, callback) => {
        let { Etunimi, Sukunimi, Osoite, Puhelinnumero } = asiakasData;
        db.query('INSERT INTO asiakas (Etunimi, Sukunimi, Osoite, Puhelinnumero) VALUES (?, ?, ?, ?)', 
            [Etunimi, Sukunimi, Osoite, Puhelinnumero], (err, result) => {
                if (err) return callback(err);
                callback(null, { id: result.insertId, ...asiakasData });
            });
    }
    /* createAsiakas body esim: 
    {
         "Etunimi": "Matti",
         "Sukunimi": "Meikäläinen",
         "Osoite": "Meikäläisenkatu 1",
         "Puhelinnumero": "0401234567"
    }
    */
};

module.exports = Asiakas;