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

    // Näitä ei tulla ikinä käyttämään mutta ovat nyt täällä koska tehtävänanto vaatii ne
    
    createTilitapahtuma: (tiliTapaData, callback) => {
        const { tilinumero, idKortti, tapahtuma, summa } = tiliTapaData;
        db.query('INSERT INTO tilitapahtumat (Tilinumero, idKortti, Aika, Tapahtuma, Summa) VALUES (?, ?, NOW(), ?, ?)', 
            [tilinumero, idKortti, tapahtuma, summa], (err, results) => {
            if (err) return callback(err);
            callback(null, { id: results.insertId, ...tiliTapaData });
        });
    },
    /* createTilitapahtuma body esim:
    {
        "tilinumero": 1
        "idKortti": "0101000000F7"
        "tapahtuma": "Jotain tapahtui!?!?"
        "summa": 6967420
    }
    */
    editTilitapahtuma: (tiliTapaData, callback) => {
        const { id, tilinumero, idKortti, tapahtuma, summa } = tiliTapaData;
        db.query('SELECT * from tilitapahtumat where idTilitapahtumat = ?', [id], (err, results) => {
            if (err) return callback(err);
            if (results.length === 0) {
                return callback(null, null);
            }
            db.query('UPDATE tilitapahtumat SET Tilinumero = ?, idKortti = ?, Tapahtuma = ?, Summa = ? WHERE idTilitapahtumat = ?',
                [tilinumero, idKortti, tapahtuma, summa, id], (err, results) => {
                    if (err) return callback(err);
                    callback(null, tiliTapaData);
                }
            );
        });
    },
        /* editTilitapahtuma body esim:
    {
        "id": 1
        "tilinumero": 1
        "idKortti": "0101000000F7"
        "tapahtuma": "oho ehkä ei tapahtunukkaa nui"
        "summa": 1337
    }
    */
    deleteTilitapahtuma: (idTapahtuma, callback) => {
        db.query('DELETE FROM tilitapahtumat WHERE idTilitapahtumat = ?', [idTapahtuma], (err, results) => {
            if (err) return callback(err);
            callback(null, { id: idTapahtuma });
        });
    }
};

module.exports = tilitapahtumat;