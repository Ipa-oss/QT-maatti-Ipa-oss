const db = require('../config/db');

const tili = {
    getTiliById: (id, callback) => {
        db.query('SELECT * FROM tilit WHERE idAsiakas = ?', [id], (err, results) => {
            if (err) return callback(err);
            callback(null, results);
        });
}};

module.exports = tili;