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
        const idKortti = req.user.idKortti;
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

    // Näitä ei tulla ikinä käyttämään mutta ovat nyt täällä koska tehtävänanto vaatii ne

    createTilitapahtuma: (req, res) => {
        const tiliTapaData = req.body;
        Tilitapahtumat.createTilitapahtuma(tiliTapaData, (err, tilitapahtumat) => {
            if (err) {
                console.error('Virhe tilitapahtuman luomisessa', err);
                return res.status(500).json({ error: 'Tilitapahtuman luominen epäonnistui' });
            }
            res.json(tilitapahtumat);
        });
    },
    editTilitapahtuma: (req, res) => {
        const tiliTapaData = req.body;
        Tilitapahtumat.editTilitapahtuma(tiliTapaData, (err, tilitapahtumat) => {
            if (err) {
                console.error('Virhe tilitapahtuman muokkamisessa', err);
                return res.status(500).json({ error: 'Tilitapahtuman muokkaaminen epäonnistui' });
            }
            if (!tilitapahtumat || tilitapahtumat.length === 0) {
                return res.status(404).json({ error: 'Tilitapahtumaa ei löydy' });
            }
            res.json(tilitapahtumat);
        });
    },
    deleteTilitapahtuma: (req, res) => {
        const idTapahtuma = req.params.idTapahtuma;
        Tilitapahtumat.deleteTilitapahtuma(idTapahtuma, (err, tilitapahtumat) => {
            if (err) {
                console.error('Virhe tilitapahtuman poistamisessa', err);
                return res.status(500).json({ error: 'Tilitapahtuman poistaminen epäonnistui' });
            }
            if (!tilitapahtumat || tilitapahtumat.length === 0) {
                return res.status(404).json({ error: 'Tilitapahtumaa ei löydy' });
            }
            res.json(tilitapahtumat);
        });
    }

};

module.exports = tilitapahtumatController;
