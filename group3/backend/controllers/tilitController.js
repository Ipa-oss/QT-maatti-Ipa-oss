const Tili = require('../models/tilit');

const tilitController = {
    getTili: (req, res) => {
        const tilinumero = req.params.tilinumero;
        Tili.getTili(tilinumero, (err, tilit) => {
            if (err) {
                console.error('Virhe tilien hakemisessa:', err);
                return res.status(500).json({ error: 'Tilien hakeminen epäonnistui' });
            }
            if (!tilit || tilit.length === 0) {
                return res.status(404).json({ error: 'Tilitietoja ei löydy' });
            }
            res.json(tilit);
        });
    },
    getTiliByKortti: (req, res) => {
        const idKortti = req.user.idKortti;
        Tili.getTiliByKortti(idKortti, (err, tilit) => {
            if (err) {
                console.error('Virhe tilien hakemisessa:', err);
                return res.status(500).json({ error: 'Tilien hakeminen epäonnistui' });
            }
            if (!tilit || tilit.length === 0) {
                return res.status(404).json({ error: 'Tilitietoja ei löydy kortille' });
            }
            res.json(tilit);
        });
    },
    createTili: (req, res) => {
        const tiliData = req.body;
        Tili.createTili(tiliData, (err, newTili) => {
            if (err) {
                console.error('Virhe tilin luomisessa:', err);
                return res.status(500).json({ error: 'Tilin luominen epäonnistui' });
            }
            res.status(201).json(newTili);
        });
    },
    editSaldo: (req, res) => {
        const tilinumero = req.params.tilinumero;
        // Tarkistetaan, että body sisältää Saldo-kentän ja että se on numero
        if (!req.body || isNaN(req.body.saldo)) {
            return res.status(400).json({ error: 'Saldo Kenttä puuttuu tai on virheellinen', ok: false });
        };
        const saldo = req.body.saldo;
        // haetaan idKortti tokenista
        const idKortti = req.user.idKortti;
        Tili.editSaldo(tilinumero, saldo, idKortti, (err, result) => {
            if (err) {
                console.error('Virhe saldon päivittämisessä:', err);
                // Tarkistetaan, onko virhe kortin linkitykseen liittyvä
                if (err.sqlState === '45000' && err.sqlMessage === 'Kortti ei ole linkitetty tähän tiliin') {
                    return res.status(400).json({ 
                        error: err.sqlMessage || err.message, 
                        ok: false,
                        details: 'Kortti ei ole linkitetty tähän tiliin.'
                    });
                }
                // Tarkistetaan, onko virhe luottorajan ylitykseen liittyvä
                else if (err.sqlState === '45000') {
                    return res.status(400).json({ 
                        error: err.sqlMessage || err.message,
                        ok: false,
                        details: 'Luottoraja ylitetty tai saldo ei riittävä'
                    });
                }
                return res.status(500).json({ error: 'Saldon päivittäminen epäonnistui', ok: false });
            }
            if (result.affectedRows === 0) {
                return res.status(404).json({ error: 'Tiliä ei löydy', ok: false });
            }
            res.json({ message: 'Saldo päivitetty onnistuneesti', ok: true });
        });
    },
    deleteTili: (req, res) => {
        const tilinumero = req.params.tilinumero;
        Tili.deleteTili(tilinumero, (err, result) => {
            if (err) {
                console.error('Virhe tilin poistamisessa:', err);
                return res.status(500).json({ error: 'Tilin poistaminen epäonnistui' });
            }
            if (result.affectedRows === 0) {
                return res.status(404).json({ error: 'Tiliä ei löydy' });
            }
            res.json({ message: 'Tili poistettu onnistuneesti' });
        });
    },
    editLuotto: (req, res) => {
        const tilinumero = req.params.tilinumero;
        if (!req.body || isNaN(req.body.luottoraja)) {
            return res.status(400).json({ error: 'Luottoraja Kenttä puuttuu tai on virheellinen' });
        }
        const luottoraja = req.body.luottoraja;
        Tili.editLuotto(tilinumero, luottoraja, (err, result) => {
            if (err) {
                console.error('Virhe luottorajan päivittämisessä:', err);
                return res.status(500).json({ error: 'Luottorajan päivittäminen epäonnistui' });
            }
            if (result.affectedRows === 0) {
                return res.status(404).json({ error: 'Tiliä ei löydy' });
            }
            res.json({ message: 'Luottoraja päivitetty onnistuneesti' });
        });
    },
    getTiliByAsiakas: (req, res) => {
        const idAsiakas = req.params.idAsiakas;
        Tili.getTiliByAsiakas(idAsiakas, (err, tilit) => {
            if (err) {
                console.error('Virhe tilien hakemisessa:', err);
                return res.status(500).json({ error: 'Tilien hakeminen epäonnistui' });
            }
            if (!tilit || tilit.length === 0) {
                return res.status(404).json({ error: 'Tilitietoja ei löydy asiakkaalle' });
            }
            res.json(tilit);
        });
    }
};

module.exports = tilitController;
