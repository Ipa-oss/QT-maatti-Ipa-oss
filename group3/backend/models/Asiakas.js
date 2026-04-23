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
        if (etunimi === ""  ||
            sukunimi === "" ||
            osoite === ""   ||
            puhelinnumero === "") {
                return callback(err);
            }
        db.query('INSERT INTO asiakas (Etunimi, Sukunimi, Osoite, Puhelinnumero) VALUES (?, ?, ?, ?)', 
            [etunimi, sukunimi, osoite, puhelinnumero], (err, result) => {
                if (err) return callback(err);
                callback(null, { id: result.insertId, ...asiakasData });
            });
    },
    /* createAsiakas body esim: 
    {
         "etunimi": "Matti",
         "sukunimi": "Meikäläinen",
         "osoite": "Meikäläisenkatu 1",
         "puhelinnumero": "0401234567"
    }
    */
    // Evil MySQL cascading delete 
    deleteAsiakas: (id, callback) => {
        // Step 1: Haetaan asiakkaan kortit
        db.query('SELECT idKortti FROM kortti WHERE idAsiakas = ?', [id], (err, kortit) => {
            if (err) return callback(err);
            
            if (kortit.length === 0) {
                deleteAsiakasTilit();
                return;
            }
            // Poistetaan kortin kortti_tilit linkitys ja itse kortti
            let cardsProcessed = 0;
            kortit.forEach(kortti => {
                db.query('DELETE FROM kortti_tilit WHERE idKortti = ?', [kortti.idKortti], (err) => {
                    if (err) return callback(err);
                    
                    db.query('DELETE FROM kortti WHERE idKortti = ?', [kortti.idKortti], (err) => {
                        if (err) return callback(err);
                            
                        cardsProcessed++;
                        // Näin varmistetaan, että tilien poisto ei ala ennen kuin kaikki kortit on käsitelty.
                        if (cardsProcessed === kortit.length) {
                            deleteAsiakasTilit();
                        };
                    });
                });
            });
        });
        
        function deleteAsiakasTilit() {
            // Step 2: Haetaan asiakkaan tilit
            db.query('SELECT Tilinumero FROM tilit WHERE idAsiakas = ?', [id], (err, tilit) => {
                if (err) return callback(err);
                
                if (tilit.length === 0) {
                    deleteThisAsiakas();
                    return;
                }
                // Poistetaan tilin kortti_tilit linkitys ja itse tili
                // kortti_tilit ja tilitapahtumat pitäisi olla poistunut korttien poiston yhteydessä
                // mutta käydään uudelleen läpi tilien kanssa koska MySQL on ilkeä.
                let accountsProcessed = 0;
                tilit.forEach(tili => {
                    db.query('DELETE FROM kortti_tilit WHERE Tilinumero = ?', [tili.Tilinumero], (err) => {
                        if (err) return callback(err);
                        db.query('DELETE FROM tilit WHERE Tilinumero = ?', [tili.Tilinumero], (err) => {
                            if (err) return callback(err);
                                
                            accountsProcessed++;
                            if (accountsProcessed === tilit.length) {
                                    deleteThisAsiakas();
                            };
                        });
                    });
                });
            });
        };
        
        function deleteThisAsiakas() {
            // Step 3: Poistetaan asiakas - VIHDOINKIN
            db.query('DELETE FROM asiakas WHERE idAsiakas = ?', [id], (err, result) => {
                if (err) return callback(err);
                callback(null, result);
            });
        };
    },
    editAsiakas: (id, asiakasData, callback) => {
        const { etunimi, sukunimi, osoite, puhelinnumero } = asiakasData;
        db.query('SELECT * FROM asiakas WHERE idAsiakas = ?', [id], (err, results) => {
            if (err) return callback(err);
            if (results.length === 0) {
                return callback(null, null);
            }
            db.query('UPDATE asiakas SET Etunimi = ?, Sukunimi = ?, Osoite = ?, Puhelinnumero = ? WHERE idAsiakas = ?', 
                [etunimi, sukunimi, osoite, puhelinnumero, id], (err, result) => {
                    if (err) return callback(err);
                    callback(null, { id, ...asiakasData });
                }
            );
        });
    },
    /* editAsiakas body esim: 
    {
         "etunimi": "Matti",
         "sukunimi": "Meikäläinen",
         "osoite": "Meikäläisenkatu 2",
         "puhelinnumero": "0407654321"
    }
    */
    getAsiakasByName: (etunimi, sukunimi, callback) => {
        db.query('SELECT * FROM asiakas WHERE Etunimi LIKE ? AND Sukunimi LIKE ?', [`%${etunimi}%`, `%${sukunimi}%`], (err, results) => {
            if (err) return callback(err);
            callback(null, results);
        });
    }
    /* getAsiakasByName body esim:
    {
    "etunimi": "Matti",
    "sukunimi": "Meikäläinen"
    }
    */
};

module.exports = Asiakas;