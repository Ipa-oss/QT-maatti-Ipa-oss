const express = require('express');
const router = express.Router();
const asiakasController = require('../controllers/asiakasController');
const tilitController = require('../controllers/tilitController');
const korttiController = require('../controllers/korttiController');
const authController = require('../controllers/authController');
const authMiddleware = require('../middleware/authMiddleware');
const tilitapahtumatController = require('../controllers/tilitapahtumatController');
const adminController = require('../controllers/adminController');

// Julkinen reitti
router.post('/login', authController.login);

router.post('/admin/login', adminController.adminLogin);

// Testireitti
router.get('/ping', (req, res) => {
    res.json({
        message: 'Tämä on esimerkkireitti',
        timestamp: new Date().toISOString()
    });
});

// Admin stuff

router.post('/admin', adminController.createAdmin);

router.put('/admin/:id/password', adminController.changePassword);

router.delete('/admin/:id', adminController.deleteAdmin);

router.get('/admin/:id', adminController.getAdminById);

// post reitit (ei autenkointia koska muuten ei voi luoda asiakasta eikä korttia jotka tarvitaan login reittiin)
// Näille voitaisiin tehdä admin autentikointi 

router.post('/asiakkaat', asiakasController.createAsiakas);

router.post('/tilit', tilitController.createTili);

router.post('/kortti', korttiController.createKortti);

router.post('/kortti/check-pin', korttiController.checkPin);

router.post('/kortti/link', korttiController.linkKortti);


// Suojatut reitit (vaatii tokenin)

router.get('/asiakkaat', authMiddleware, asiakasController.getAllAsiakkaat); 

router.get('/asiakkaat/:id', authMiddleware, asiakasController.getAsiakasById);

router.get('/asiakkaat/puhelin/:phone', authMiddleware, asiakasController.getAsiakasByPhone);

router.get('/tilit/kortti', authMiddleware, tilitController.getTiliByKortti);

router.get('/tilit/:tilinumero', authMiddleware, tilitController.getTili);

router.put('/tilit/:tilinumero/saldo', authMiddleware, tilitController.editSaldo);

router.delete('/tilit/:tilinumero', authMiddleware, tilitController.deleteTili);

router.get('/tilit/:tilinumero/tilitapahtumat', authMiddleware, tilitapahtumatController.getTilitapahtumatByTili);

router.get('/kortti/tilitapahtumat', authMiddleware, tilitapahtumatController.getTilitapahtumatByKortti);

router.get('/kortti', authMiddleware, korttiController.getKorttiById);

router.put('/kortti/:idKortti/lock', authMiddleware, korttiController.lockKortti);

router.delete('/kortti/:idKortti', authMiddleware, korttiController.deleteKortti);

router.put('/kortti/:idKortti/pin', authMiddleware, korttiController.changePin);

router.delete('/asiakkaat/:id', authMiddleware, asiakasController.deleteAsiakas);

router.put('/asiakkaat/:id', authMiddleware, asiakasController.editAsiakas);

router.put('/tilit/:tilinumero/luottoraja', authMiddleware, tilitController.editLuotto);

module.exports = router;