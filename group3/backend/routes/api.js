const express = require('express');
const router = express.Router();
const asiakasController = require('../controllers/asiakasController');
const tilitController = require('../controllers/tilitController');
const korttiController = require('../controllers/korttiController');
const authController = require('../controllers/authController');
const authMiddleware = require('../middleware/authMiddleware');
const tilitapahtumatController = require('../controllers/tilitapahtumatController');


// Julkiset reitit tähän ei tule authMiddlewarea
router.post('/login', authController.login);

// Testireitti
router.get('/ping', (req, res) => {
    res.json({
        message: 'Tämä on esimerkkireitti',
        timestamp: new Date().toISOString()
    });
});

// poistetaan nämä reitit myöhemmin, kun halutaan ottaa token autentikointi käyttöön.

router.post('/asiakkaat', asiakasController.createAsiakas);

router.post('/tilit', tilitController.createTili);

router.post('/kortti', korttiController.createKortti);

router.get('/asiakkaat', asiakasController.getAllAsiakkaat); 

router.get('/asiakkaat/:id', asiakasController.getAsiakasById);

router.get('/asiakkaat/puhelin/:phone', asiakasController.getAsiakasByPhone);

router.get('/tilit/:tilinumero', tilitController.getTili);

router.put('/tilit/:tilinumero/saldo', tilitController.editSaldo);

router.delete('/tilit/:tilinumero', tilitController.deleteTili);

router.get('/kortti/:idKortti', korttiController.getKorttiById);

router.post('/kortti/check-pin', korttiController.checkPin);

router.get('/tilit/kortti/:idKortti', tilitController.getTiliByKortti);

router.post('/kortti/link', korttiController.linkKortti);

router.get('/tilit/:tilinumero/tilitapahtumat', tilitapahtumatController.getTilitapahtumatByTili);

router.get('/kortti/:idKortti/tilitapahtumat', tilitapahtumatController.getTilitapahtumatByKortti);

router.put('/kortti/:idKortti/lock', korttiController.lockKortti);

// auth reitit jotta voidaan testata token autentikointia

router.post('/protected/asiakkaat', authMiddleware, asiakasController.createAsiakas);

router.post('/protected/tilit', authMiddleware, tilitController.createTili);

router.post('/protected/kortti', authMiddleware, korttiController.createKortti);

router.get('/protected/asiakkaat', authMiddleware, asiakasController.getAllAsiakkaat);

router.get('/protected/asiakkaat/:id', authMiddleware, asiakasController.getAsiakasById);

router.get('/protected/asiakkaat/puhelin/:phone', authMiddleware, asiakasController.getAsiakasByPhone);

router.get('/protected/tilit/:tilinumero', authMiddleware, tilitController.getTili);

router.put('/protected/tilit/:tilinumero/saldo', authMiddleware, tilitController.editSaldo);

router.delete('/protected/tilit/:tilinumero', authMiddleware, tilitController.deleteTili);

router.get('/protected/kortti/:idKortti', authMiddleware, korttiController.getKorttiById);

router.post('/protected/kortti/check-pin', authMiddleware, korttiController.checkPin);

router.get('/protected/tilit/kortti/:idKortti', authMiddleware, tilitController.getTiliByKortti);

router.post('/protected/kortti/link', authMiddleware, korttiController.linkKortti);

module.exports = router;