const kortti = require('../models/kortti');
const bcrypt = require('bcrypt');

const korttiController = {
    createKortti: (req, res) => {
        // Hashataan PIN-koodi ennen tallennusta
        bcrypt.hash(req.body.pin, 10, (err, hashedPin) => {
            if (err) {
                console.error('Virhe PIN-koodin hashauksessa:', err);
                return res.status(500).json({ error: 'PIN-koodin hashauksessa tapahtui virhe' });
            }
            const korttiData = { ...req.body, pin: hashedPin };
        
            kortti.createKortti(korttiData, (err, newKortti) => {
                if (err) {
                    console.error('Virhe kortin luomisessa:', err);
                    
                    if (err.errorType === 'KORTTI_INSERT_FAILED') {
                        return res.status(400).json({ error: 'Kortin luominen epäonnistui' });
                    } 
                    else if (err.errorType === 'KORTTI_TILIT_INSERT_FAILED') {
                        return res.status(400).json({ error: 'Kortin liittäminen tiliin epäonnistui' });
                    }
                    return res.status(500).json({ error: 'Tuntematon virhe kortin luomisessa' });
                }
                res.status(201).json(newKortti);
            });
        });
    },
    getKorttiById: (req, res) => {
        const idKortti = req.user.idKortti;
        kortti.getKorttiById(idKortti, (err, korttiData) => {
            if (err) {
                console.error('Virhe kortin hakemisessa:', err);
                return res.status(500).json({ error: 'Kortin hakeminen epäonnistui' });
            }
            if (!korttiData) {
                return res.status(404).json({ error: 'Korttia ei löydy' });
            }
            res.json(korttiData);
        });
    },
    checkPin: (req, res) => {
        const { idKortti, pin } = req.body;
        kortti.checkPin(idKortti, pin, (err, isMatch) => {
            if (err) {
                console.error('Virhe PIN-koodin tarkistamisessa:', err);
                return res.status(500).json({ error: 'PIN-koodin tarkistaminen epäonnistui' });
            }
            if (isMatch === null) {
                return res.status(404).json({ error: 'Korttia ei löydy' });
            }
            res.json({ valid: isMatch });
        });
    },
    linkKortti: (req, res) => {
        const { idKortti, tilinumero } = req.body;
        kortti.linkKortti(idKortti, tilinumero, (err, linkResult) => {
            if (err) {
                console.error('Virhe kortin linkittämisessä tiliin:', err);
                return res.status(500).json({ error: 'Kortin linkittäminen tiliin epäonnistui' });
            }
            res.json(linkResult);
        });
    },
    lockKortti: (req, res) => {
        const idKortti = req.params.idKortti;
        const lukittu = req.body.lukittu;
        kortti.lockKortti(lukittu, idKortti, (err, result) => {
            if (err) {
                console.error('Virhe kortin lukituksessa', err);
                return res.status(500).json({ error: 'Kortin lukitseminen epäonnistui' });
            }
            if (result.affectedRows === 0) {
                return res.status(404).json({ error: 'Korttia ei löydy' });
            }

            if (lukittu == true) {
                res.json({ message: 'Kortti lukittu onnistuneesti' });
            }
            else {
                res.json({ message: 'Kortti avattu onnistuneesti' });
            }
        })
    },
    deleteKortti: (req, res) => {
        const idKortti = req.params.idKortti;
        kortti.deleteKortti(idKortti, (err, result) => {
            if (err) {
                console.error('Virhe kortin poistamisessa', err);
                return res.status(500).json({ error: 'Kortin poistaminen epäonnistui' });
            }
            if (result.affectedRows === 0) {
                return res.status(404).json({ error: 'Korttia ei löydy' });
            }
            res.json({ message: 'Kortti poistettu onnistuneesti' });
        });
    },
    changePin: (req, res) => {
        const idKortti = req.params.idKortti;
        const newPin = req.body.pin;
        // Hash uudelle PIN-koodille
        bcrypt.hash(newPin, 10, (err, hashedPin) => {
            if (err) {
                console.error('Virhe PIN-koodin hashauksessa:', err);
                return res.status(500).json({ error: 'PIN-koodin hashauksessa tapahtui virhe' });
            }
            kortti.changePin(idKortti, hashedPin, (err, result) => {
                if (err) {
                    console.error('Virhe PIN-koodin vaihtamisessa:', err);
                    return res.status(500).json({ error: 'PIN-koodin vaihtaminen epäonnistui' });
                }
                if (result.affectedRows === 0) {
                    return res.status(404).json({ error: 'Korttia ei löydy' });
                }
                res.json({ message: 'PIN-koodi vaihdettu onnistuneesti' });
            });
        });
    }
    
};

module.exports = korttiController;