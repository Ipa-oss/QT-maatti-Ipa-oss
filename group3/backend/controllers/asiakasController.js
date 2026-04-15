const Asiakas = require('../models/Asiakas');

const asiakasController = {
    getAllAsiakkaat: (req, res) => {
        Asiakas.getAll((err, results) => {
            if (err) {
                console.error('Virhe asiakkaiden hakemisessa:', err);
                return res.status(500).json({ error: 'Asiakkaiden hakeminen epäonnistui' });
            }
            res.json(results);
        });
    },
    
    getAsiakasById: (req, res) => {
        const id = req.params.id;
        Asiakas.getById(id, (err, asiakas) => {
            if (err) {
                console.error('Virhe asiakkaan hakemisessa:', err);
                return res.status(500).json({ error: 'Asiakkaan hakeminen epäonnistui' });
            }
            if (!asiakas) {
                return res.status(404).json({ error: 'Asiakasta ei löydy' });
            }
            res.json(asiakas);
        });
    },

    getAsiakasByPhone: (req, res) => {
        const phone = req.params.phone;
        Asiakas.getByPhone(phone, (err, asiakas) => {
            if (err) {
                console.error('Virhe asiakkaan hakemisessa:', err);
                return res.status(500).json({ error: 'Asiakkaan hakeminen epäonnistui'});
            }
            if (!asiakas) {
                return res.status(404).json({ error: 'Asiakasta ei löydy'});
            }
            res.json(asiakas);
        })
    },
    
    createAsiakas: (req, res) => {
        const asiakasData = req.body;
        Asiakas.createAsiakas(asiakasData, (err, newAsiakas) => {
            if (err) {
                console.error('Virhe asiakkaan luomisessa:', err);
                return res.status(500).json({ error: 'Asiakkaan luominen epäonnistui' });
            }
            res.status(201).json(newAsiakas);
        });
    },

    deleteAsiakas: (req, res) => {
        const id = req.params.id;
        Asiakas.deleteAsiakas(id, (err, result) => {
            if (err) {
                console.error('Virhe asiakkaan poistamisessa:', err);
                return res.status(500).json({ error: 'Asiakkaan poistaminen epäonnistui' });
            }
            if (result.affectedRows === 0) {
                return res.status(404).json({ error: 'Asiakasta ei löydy' });
            }
            res.json({ message: 'Asiakas poistettu onnistuneesti' });
        });
    },

    editAsiakas: (req, res) => {
        const id = req.params.id;
        const asiakasData = req.body;
        Asiakas.editAsiakas(id, asiakasData, (err, updatedAsiakas) => {
            if (err) {
                console.error('Virhe asiakkaan päivittämisessä:', err);
                return res.status(500).json({ error: 'Asiakkaan päivittäminen epäonnistui' });
            }
            if (!updatedAsiakas) {
                return res.status(404).json({ error: 'Asiakasta ei löydy' });
            }
            res.json(updatedAsiakas);
        });
    },

    getAsiakasByName: (req, res) => {
        const etunimi = req.body.etunimi;
        const sukunimi = req.body.sukunimi;
        Asiakas.getAsiakasByName(etunimi, sukunimi, (err, asiakas) => {
            if (err) {
                console.error('Virhe asiakkaan hakemisessa:', err);
                return res.status(500).json({ error: 'Asiakkaan hakeminen epäonnistui' });
            }
            if (!asiakas || asiakas.length === 0) {
                return res.status(404).json({ error: 'Asiakasta ei löydy' });
            }
            res.json(asiakas);
        });
    }
};

module.exports = asiakasController;