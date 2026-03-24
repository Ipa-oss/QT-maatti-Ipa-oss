const Tili = require('../models/tilit');

const tilitController = {
    getTiliById: (req, res) => {
        const id = req.params.id;
        Tili.getTiliById(id, (err, tilit) => {
            if (err) {
                console.error('Virhe tilien hakemisessa:', err);
                return res.status(500).json({ error: 'Tilien hakeminen epäonnistui' });
            }
            if (!tilit || tilit.length === 0) {
                return res.status(404).json({ error: 'Tilitietoja ei löydy' });
            }
            res.json(tilit);
        });
    }
};

module.exports = tilitController;