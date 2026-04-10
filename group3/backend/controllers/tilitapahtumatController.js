const Tilitapahtumat = require('../models/tilitapahtumat');

const tilitapahtumatController = {
    getTilitapahtumatByTili: (req, res) => {
        const tilinumero = req.params.tilinumero;
        Tilitapahtumat.getTilitapahtumatByTili(tilinumero, (err, tilitapahtumat) => {
            if (err) {
                console.error('Virhe tilitapahtumien hakemisessa:', err);
                return res.status(500).json({ error: 'Tilitapahtumien hakeminen epäonnistui' });
            }
            if (!tilitapahtumat || tilitapahtumat.length === 0) {
                return res.status(404).json({ error: 'Ei tilitapahtumia' });
            }
            res.json(tilitapahtumat);
        });
    },
    getTilitapahtumatByKortti: (req, res) => {
        const idKortti = req.params.idKortti;
        Tilitapahtumat.getTilitapahtumatByKortti(idKortti, (err, tilitapahtumat) => {
            if (err) {
                console.error('Virhe tilitapahtumien hakemisessa:', err);
                return res.status(500).json({ error: 'Tilitapahtumien hakeminen epäonnistui' });
            }
            if (!tilitapahtumat || tilitapahtumat.length === 0) {
                return res.status(404).json({ error: 'Ei tilitapahtumia' });
            }
            res.json(tilitapahtumat);
        });
    },

};

module.exports = tilitapahtumatController;
