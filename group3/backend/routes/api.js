const express = require('express');
const router = express.Router();
const asiakasController = require('../controllers/asiakasController');
const tilitController = require('../controllers/tilitController');

router.get('/asiakkaat', asiakasController.getAllAsiakkaat); 

router.get('/asiakkaat/:id', asiakasController.getAsiakasById);

router.get('/asiakkaat/puhelin/:phone', asiakasController.getAsiakasByPhone);

router.post('/asiakkaat', asiakasController.createAsiakas);

router.get('/tilit/:id', tilitController.getTiliById);


// Testireitti
router.get('/ping', (req, res) => {
    res.json({
        message: 'Tämä on esimerkkireitti',
        timestamp: new Date().toISOString()
    });
});


module.exports = router;