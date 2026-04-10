const db = require('../config/db');

const tilitapahtumat = {

    getTilitapahtumatByTili: (tilinumero, callback) => {
        db.query('SELECT * FROM tilitapahtumat WHERE Tilinumero = ? ORDER BY Aika DESC', [tilinumero], (err, results) => {
            if (err) return callback(err);
            callback(null, results);
        });
    },

    getTilitapahtumatByKortti: (idKortti, callback) => {
        db.query('SELECT * FROM tilitapahtumat WHERE idKortti = ? ORDER BY Aika DESC', [idKortti], (err, results) => {
            if (err) return callback(err);
            callback(null, results);
        });
    },

};

module.exports = tilitapahtumat;