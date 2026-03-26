const kortti = require('../models/kortti');

const korttiController = {
    createKortti: (req, res) => {
        const korttiData = req.body;
        kortti.createKortti(korttiData, (err, linkErr, newKortti) => {
            if (err) {
                console.error('Virhe kortin luomisessa:', err);
                return res.status(500).json({ error: 'Kortin luominen epäonnistui' });
            }
            if (linkErr) {
                console.error('Virhe koritn linkkaamisessa', err);
                return res.status(500).json({ error: 'Kortin linkaaminen epäonnistui'});
            }
            res.status(201).json(newKortti);
            }
        );
    },

};