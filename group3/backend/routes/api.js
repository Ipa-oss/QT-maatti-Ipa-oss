const express = require('express');
const router = express.Router();
const asiakasController = require('../controllers/asiakasController');
const tilitController = require('../controllers/tilitController');
const korttiController = require('../controllers/korttiController');
const authController = require('../controllers/authController');

//const authMiddleware = require('../middleware/authMiddleware');

// Julkiset reitit tähän ei tule authMiddlewarea
router.post('/login', authController.login);

// Testireitti
router.get('/ping', (req, res) => {
    res.json({
        message: 'Tämä on esimerkkireitti',
        timestamp: new Date().toISOString()
    });
});

// lisätään authMiddleware näille reiteille kun halutaan alkaa käyttämään token autentikointia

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


module.exports = router;