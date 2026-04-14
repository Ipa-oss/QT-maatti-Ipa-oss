// Testikäyttäjien luonti skripti.
// Luo kaksi asiakasta, joilla on yhteensä neljä tiliä ja neljä korttia.
// U1A1: User 1, Account 1

// weird stuff to get .env working in this script
const path = require('path');
require('dotenv').config({ path: path.join(__dirname, '../.env') });

const bcrypt = require('bcrypt');
const Asiakas = require('../models/Asiakas');
const Tili = require('../models/tilit');
const Kortti = require('../models/kortti');

setTimeout(() => {
    console.log('Tehdään asiakas dataa...\n');

    createUser1();
}, 1000);

function createUser1() {
    Asiakas.createAsiakas({
        etunimi: 'Matti',
        sukunimi: 'Meikäläinen',
        osoite: 'Meikäläisenkatu 1',
        puhelinnumero: '0401234567'
    }, (err, u1) => {
        if (err) return console.error('Error:', err.message);
        console.log('User 1 (ID:', u1.id, ')');
        createUser2(u1);
    });
}

function createUser2(u1) {
    Asiakas.createAsiakas({
        etunimi: 'Liisa',
        sukunimi: 'Lahti',
        osoite: 'Lahdenkatu 2',
        puhelinnumero: '0402345678'
    }, (err, u2) => {
        if (err) return console.error('Error:', err.message);
        console.log('User 2 (ID:', u2.id, ')');
        createAccounts(u1, u2);
    });
}

function createAccounts(u1, u2) {
    Tili.createTili({ idAsiakas: u1.id, saldo: 1000 }, (err, u1a1) => {
        if (err) return console.error('Error:', err.message);
        
        Tili.createTili({ idAsiakas: u1.id, saldo: 500, luottoraja: 2000 }, (err, u1a2) => {
            if (err) return console.error('Error:', err.message);
            
            Tili.createTili({ idAsiakas: u2.id, saldo: 1500 }, (err, u2a1) => {
                if (err) return console.error('Error:', err.message);
                
                Tili.createTili({ idAsiakas: u2.id, saldo: 800, luottoraja: 3000 }, (err, u2a2) => {
                    if (err) return console.error('Error:', err.message);
                    createCards(u1, u2, u1a1, u1a2, u2a1, u2a2);
                });
            });
        });
    });
}

function createCards(u1, u2, u1a1, u1a2, u2a1, u2a2) {
    // hashataan PIN-koodit ennen korttien luontia
    bcrypt.hash('1234', 10, (err, hashedPin1) => {
        if (err) return console.error('Error:', err.message);
        
        bcrypt.hash('5678', 10, (err, hashedPin2) => {
            if (err) return console.error('Error:', err.message);
            
            bcrypt.hash('9999', 10, (err, hashedPin3) => {
                if (err) return console.error('Error:', err.message);
                
                bcrypt.hash('0000', 10, (err, hashedPin4) => {
                    if (err) return console.error('Error:', err.message);
                    
                    createCard1a(u1, u2, u1a1, u1a2, u2a1, u2a2, hashedPin1, hashedPin2, hashedPin3, hashedPin4);
                });
            });
        });
    });
}

function createCard1a(u1, u2, u1a1, u1a2, u2a1, u2a2, hashedPin1, hashedPin2, hashedPin3, hashedPin4) {
    Kortti.createKortti({
        idKortti: '0101000000F7',
        idAsiakas: u1.id,
        secCode: '111',
        tilinumero: u1a1.Tilinumero,
        pin: hashedPin1
    }, (err) => {
        if (err) return console.error('Error:', err.message);
        Kortti.linkKortti('0101000000F7', u1a2.Tilinumero, (err) => {
            if (err) return console.error('Error:', err.message);
            createCard1b(u1, u2, u1a1, u1a2, u2a1, u2a2, hashedPin1, hashedPin2, hashedPin3, hashedPin4);
        });
    });
}

function createCard1b(u1, u2, u1a1, u1a2, u2a1, u2a2, hashedPin1, hashedPin2, hashedPin3, hashedPin4) {
    Kortti.createKortti({
        idKortti: '0102000000F7',
        idAsiakas: u1.id,
        secCode: '222',
        tilinumero: u2a1.Tilinumero,
        pin: hashedPin2
    }, (err) => {
        if (err) return console.error('Error:', err.message);
        Kortti.linkKortti('0102000000F7', u2a2.Tilinumero, (err) => {
            if (err) return console.error('Error:', err.message);
            createCard2a(u1, u2, u1a1, u1a2, u2a1, u2a2, hashedPin1, hashedPin2, hashedPin3, hashedPin4);
        });
    });
}

function createCard2a(u1, u2, u1a1, u1a2, u2a1, u2a2, hashedPin1, hashedPin2, hashedPin3, hashedPin4) {
    Kortti.createKortti({
        idKortti: '0201000000F7',
        idAsiakas: u2.id,
        secCode: '333',
        tilinumero: u2a1.Tilinumero,
        pin: hashedPin3
    }, (err) => {
        if (err) return console.error('Error:', err.message);
        Kortti.linkKortti('0201000000F7', u2a2.Tilinumero, (err) => {
            if (err) return console.error('Error:', err.message);
            createCard2b(u1, u2, u1a1, u1a2, u2a1, u2a2, hashedPin1, hashedPin2, hashedPin3, hashedPin4);
        });
    });
}

function createCard2b(u1, u2, u1a1, u1a2, u2a1, u2a2, hashedPin1, hashedPin2, hashedPin3, hashedPin4) {
    Kortti.createKortti({
        idKortti: '0202000000F7',
        idAsiakas: u2.id,
        secCode: '444',
        tilinumero: u1a1.Tilinumero,
        pin: hashedPin4
    }, (err) => {
        if (err) return console.error('Error:', err.message);
        Kortti.linkKortti('0202000000F7', u1a2.Tilinumero, (err) => {
            if (err) return console.error('Error:', err.message);
            console.log('\nValmis!');
            console.log('Kortit: 0101000000F7, 0102000000F7, 0201000000F7, 0202000000F7');
            process.exit(0);
        });
    });
}
