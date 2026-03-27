const express = require('express');
const router = express.Router();
const asiakasController = require('../controllers/asiakasController');
const tilitController = require('../controllers/tilitController');
const korttiController = require('../controllers/korttiController');

router.get('/asiakkaat', asiakasController.getAllAsiakkaat); 

router.get('/asiakkaat/:id', asiakasController.getAsiakasById);

router.get('/asiakkaat/puhelin/:phone', asiakasController.getAsiakasByPhone);

router.post('/asiakkaat', asiakasController.createAsiakas);

router.get('/tilit/:tilinumero', tilitController.getTili);

router.post('/tilit', tilitController.createTili);

router.put('/tilit/:tilinumero/saldo', tilitController.editSaldo);

router.delete('/tilit/:tilinumero', tilitController.deleteTili);

router.post('/kortti', korttiController.createKortti);

router.get('/kortti/:idKortti', korttiController.getKorttiById);

router.post('/kortti/check-pin', korttiController.checkPin);

router.get('/tilit/kortti/:idKortti', tilitController.getTiliByKortti);

// Testireitti
router.get('/ping', (req, res) => {
    res.json({
        message: 'Tämä on esimerkkireitti',
        timestamp: new Date().toISOString()
    });
});


module.exports = router;