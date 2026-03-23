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
    }
};

module.exports = Asiakas;