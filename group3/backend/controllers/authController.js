const jwt = require('jsonwebtoken');
const kortti = require('../models/kortti');

// Tämä rakenne on vähän ruma muttta toimii
const authController = {
    login: (req, res) => {
        console.log('Login-pyyntö vastaanotettu. Body:', req.body);
        const { idKortti, pin } = req.body;

        
        if (!idKortti || !pin) {
            return res.status(400).json({ error: 'Korttinumero ja pin vaaditaan' });
        }

        // Haetaan kortti tietokannasta kortti-id:llä
        kortti.getKorttiById(idKortti, (err, korttiData) => {
            if (err) {
                console.error('Virhe kortin hakemisessa:', err);
                return res.status(500).json({ error: 'Kortin hakeminen epäonnistui' });
            }

            if (!korttiData) {
                return res.status(404).json({ error: 'Korttia ei löydy' });
            }

            if (korttiData.Lukittu) {
                return res.status(403).json({ error: 'Kortti on lukittu', locked: true });
            }

            // Tarkistetaan PIN
            kortti.checkPin(idKortti, pin, (err, isMatch) => {
                if (err) {
                    console.error('Virhe PIN-koodin tarkistamisessa:', err);
                    return res.status(500).json({ error: 'PIN-koodin tarkistaminen epäonnistui' });
                }

                if (!isMatch) {
                    return res.status(401).json({ error: 'Virheellinen PIN-koodi' });
                }

                // PIN on oikein, luodaan token
                const payload = {
                    idKortti: korttiData.idKortti,
                    idAsiakas: korttiData.idAsiakas
                };

                const token = jwt.sign(payload, process.env.JWT_SECRET, {
                    expiresIn: '1h' 
                });

                res.json({
                    message: 'Kirjautuminen onnistui',
                    token: token,
                    idKortti: korttiData.idKortti,
                    idAsiakas: korttiData.idAsiakas
                });
            });
        });
    },
    /* login esimerkki body:
    {
        "idKortti": "06000640F7",
        "pin": "1234"
    }
    */

};

module.exports = authController;
