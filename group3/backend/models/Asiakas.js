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
        const { etunimi, sukunimi, osoite, puhelinnumero } = asiakasData;
        db.query('INSERT INTO asiakas (Etunimi, Sukunimi, Osoite, Puhelinnumero) VALUES (?, ?, ?, ?)', 
            [etunimi, sukunimi, osoite, puhelinnumero], (err, result) => {
                if (err) return callback(err);
                callback(null, { id: result.insertId, ...asiakasData });
            });
    }
    /* createAsiakas body esim: 
    {
         "etunimi": "Matti",
         "sukunimi": "Meikäläinen",
         "osoite": "Meikäläisenkatu 1",
         "puhelinnumero": "0401234567"
    }
    */
};

module.exports = Asiakas;