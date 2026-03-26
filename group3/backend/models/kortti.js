const db = require('../config/db');

const kortti = {
    createKortti: (korttiData, callback) => {
        const { asiakas, secCode, tilinumero, pin } = korttiData;
        db.query('INSERT INTO kortti (Pin, SecCode, Exp, idAsiakas ) VALUES (?, ?, ?, ?)', 
            [pin, secCode, exp, asiakas], (err, result) => {
                if (err) return callback(err);
                db.query('INSERT INTO kortti_tilit (idKortti, Tilinumero) VALUES (?, ?)',
                    [result.insertId, tilinumero],(linkErr, linkResult) => {
                        if (linkErr) return callback(linkErr);
                        callback(null, { idKortti: result.insertId, ...korttiData });
                    }
                )
            }
        );
    }


}