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
    }
};

module.exports = asiakasController;