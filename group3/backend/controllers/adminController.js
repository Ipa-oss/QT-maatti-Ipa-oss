const admin = require('../models/admin');
const jwt = require('jsonwebtoken');
const { get } = require('../routes/api');

const adminController = {
    getAdminById: (req, res) => {
        const id = req.params.id;
        admin.getAdminById(id, (err, adminData) => {
            if (err) {
                console.error('Virhe adminin hakemisessa:', err);
                return res.status(500).json({ error: 'Adminin hakeminen epäonnistui' });
            }
            if (!adminData) {
                return res.status(404).json({ error: 'Adminia ei löydy' });
            }
            res.json(adminData);
        });
    },
    getIdByName: (req, res) => {
        const username = req.params.username;
        admin.getIdByName(username, (err, idAdmin) => {
            if (err) {
                console.error('Virhe adminin ID:n hakemisessa:', err);
                return res.status(500).json({ error: 'Adminin ID:n hakeminen epäonnistui' });
            }
            if (idAdmin === null) {
                return res.status(404).json({ error: 'Adminia ei löydy' });
            }
            res.json({ idAdmin });
        });
    },
    createAdmin: (req, res) => {
        const adminData = req.body;
        admin.createAdmin(adminData, (err, newAdmin) => {
            if (err) {
                console.error('Virhe adminin luomisessa:', err);
                return res.status(500).json({ error: 'Adminin luominen epäonnistui' });
            }
            res.status(201).json(newAdmin);
        });
    },
    deleteAdmin: (req, res) => {
        const id = req.params.id;
        admin.deleteAdmin(id, (err, result) => {
            if (err) {
                console.error('Virhe adminin poistamisessa:', err);
                return res.status(500).json({ error: 'Adminin poistaminen epäonnistui' });
            }
            if (result.affectedRows === 0) {
                return res.status(404).json({ error: 'Adminia ei löydy' });
            }
            res.json({ message: 'Admin poistettu onnistuneesti' });
        });
    },
    changePassword: (req, res) => {
        const id = req.params.id;
        const newPassword = req.body.password;
        admin.changePassword(id, newPassword, (err, result) => {
            if (err) {
                console.error('Virhe adminin salasanan vaihtamisessa:', err);
                return res.status(500).json({ error: 'Adminin salasanan vaihtaminen epäonnistui' });
            }
            if (result.affectedRows === 0) {
                return res.status(404).json({ error: 'Adminia ei löydy' });
            }
            res.json({ message: 'Adminin salasana vaihdettu onnistuneesti' });
        });
    },
    adminLogin: (req, res) => {
        const { username, password } = req.body;
        if (!username || !password) {
            return res.status(400).json({ error: 'Käyttäjätunnus ja salasana vaaditaan' });
        }
        admin.adminLogin(username, password, (err, adminData) => {
                if (err) {
                    console.error('Virhe adminin kirjautumisessa:', err);
                    return res.status(401).json({ error: 'Virheellinen käyttäjätunnus tai salasana' });
                }
                const payload = {
                    idAdmin: adminData.idAdmin,
                    username: adminData.username
                };
                const token = jwt.sign(payload, process.env.JWT_ADMIN_SECRET, { expiresIn: '1h' });
                res.json({
                    message: 'Kirjautuminen onnistui',
                    token: token,
                    idAdmin: adminData.idAdmin,
                    username: adminData.username
            });
        });
    }
};

module.exports = adminController;
