const kortti = require('../models/kortti');
const bcrypt = require('bcrypt');

const korttiController = {
    createKortti: (req, res) => {
        // Hashataan PIN-koodi ennen tallennusta
        bcrypt.hash(req.body.pin, 0, (err, hashedPin) => {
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
    checkPin: (req, res) => {
        const { idKortti, pin } = req.body;
        kortti.checkPin(idKortti, pin, (err, isMatch) => {
            if (err) {
                console.error('Virhe PIN-koodin tarkistamisessa:', err);
                return res.status(500).json({ error: 'PIN-koodin tarkistaminen epäonnistui' });
            }
            // Jos korttia ei löydy
            if (isMatch === null) {
                return res.status(404).json({ error: 'Korttia ei löydy' });
            }
            res.json({ valid: isMatch });
        });
    }
};

module.exports = korttiController;