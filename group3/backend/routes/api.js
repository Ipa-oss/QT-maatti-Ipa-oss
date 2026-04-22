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

router.put('/kortti/:idKortti/lock', korttiController.lockKortti);

// Testireitti
router.get('/ping', (req, res) => {
    res.json({
        message: 'Tämä on esimerkkireitti',
        timestamp: new Date().toISOString()
    });
});

// Admin stuff

router.post('/admin', adminController.createAdmin);

router.put('/admin/:id/password', authMiddleware.adminAuthMiddleware, adminController.changePassword);

router.delete('/admin/:id', authMiddleware.adminAuthMiddleware, adminController.deleteAdmin);

router.get('/admin/:id', authMiddleware.adminAuthMiddleware, adminController.getAdminById);

// Admin reitit (vaatii admin tokenin)

router.get('/admin/id/:username', authMiddleware.adminAuthMiddleware, adminController.getIdByName);

router.post('/asiakkaat', authMiddleware.adminAuthMiddleware, asiakasController.createAsiakas);

router.post('/tilit', authMiddleware.adminAuthMiddleware, tilitController.createTili);

router.post('/kortti', authMiddleware.adminAuthMiddleware, korttiController.createKortti);

router.post('/kortti/link', authMiddleware.adminAuthMiddleware, korttiController.linkKortti);

router.delete('/kortti/:idKortti', authMiddleware.adminAuthMiddleware, korttiController.deleteKortti);

router.delete('/asiakkaat/:id', authMiddleware.adminAuthMiddleware, asiakasController.deleteAsiakas);

router.delete('/tilit/:tilinumero', authMiddleware.adminAuthMiddleware, tilitController.deleteTili);

router.put('/tilit/:tilinumero/luottoraja', authMiddleware.adminAuthMiddleware, tilitController.editLuotto);

router.put('/asiakkaat/:id', authMiddleware.adminAuthMiddleware, asiakasController.editAsiakas);

router.post('/asiakkaat/search', authMiddleware.adminAuthMiddleware, asiakasController.getAsiakasByName);

// Suojatut reitit (vaatii tokenin)

router.get('/asiakkaat', authMiddleware.userAuthMiddleware, asiakasController.getAllAsiakkaat);

router.get('/asiakkaat/:id', authMiddleware.userAuthMiddleware, asiakasController.getAsiakasById);

router.get('/asiakkaat/puhelin/:phone', authMiddleware.userAuthMiddleware, asiakasController.getAsiakasByPhone);

router.get('/tilit/kortti', authMiddleware.userAuthMiddleware, tilitController.getTiliByKortti);

router.get('/tilit/:tilinumero', authMiddleware.userAuthMiddleware, tilitController.getTili);

router.put('/tilit/:tilinumero/saldo', authMiddleware.userAuthMiddleware, tilitController.editSaldo);

router.get('/tilit/:tilinumero/tilitapahtumat', authMiddleware.userAuthMiddleware, tilitapahtumatController.getTilitapahtumatByTili);

router.get('/kortti/tilitapahtumat', authMiddleware.userAuthMiddleware, tilitapahtumatController.getTilitapahtumatByKortti);

router.get('/kortti', authMiddleware.userAuthMiddleware, korttiController.getKorttiById);

router.put('/kortti/:idKortti/pin', authMiddleware.userAuthMiddleware, korttiController.changePin);

router.post('/kortti/check-pin', authMiddleware.userAuthMiddleware, korttiController.checkPin);

router.get('/tilit/asiakas/:idAsiakas', authMiddleware.userAuthMiddleware, tilitController.getTiliByAsiakas);

// Turhat reitit

router.post('/tilitapahtumat', authMiddleware.adminAuthMiddleware, tilitapahtumatController.createTilitapahtuma);

router.put('/tilitapahtumat', authMiddleware.adminAuthMiddleware, tilitapahtumatController.editTilitapahtuma);

router.delete('/tilitapahtumat/:idTapahtuma', authMiddleware.adminAuthMiddleware, tilitapahtumatController.deleteTilitapahtuma);

module.exports = router;
