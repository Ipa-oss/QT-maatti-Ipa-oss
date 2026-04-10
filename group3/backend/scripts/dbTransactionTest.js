// Testataan nostoja scriptillä jotta saadaan tilitapahtuma tauluun dataa.

const path = require('path');
require('dotenv').config({ path: path.join(__dirname, '../.env') });

const Tili = require('../models/tilit');

const transactions = [
    { card: '0101000000F7', account: 1, amount: 100 },
    { card: '0101000000F7', account: 2, amount: 200 },
    { card: '0102000000F7', account: 3, amount: 150 },
    { card: '0102000000F7', account: 4, amount: 100 },
    { card: '0201000000F7', account: 3, amount: 200 },
    { card: '0201000000F7', account: 4, amount: 50 },
    { card: '0202000000F7', account: 1, amount: 75 },
    { card: '0202000000F7', account: 2, amount: 150 }
];

setTimeout(() => {
    console.log('Testataan nostoja...\n');
    getInitialBalances();
}, 1000);

function getInitialBalances() {
    let balances = {};
    let completed = 0;

    for (let i = 1; i <= 4; i++) {
        Tili.getTili(i, (err, tilit) => {
            if (err) return console.error('Virhe:', err.message);
            balances[i] = tilit[0].Saldo;
            completed++;
            
            if (completed === 4) {
                console.log('Alkuperäiset saldot:');
                for (let j = 1; j <= 4; j++) {
                    console.log(`  Tili ${j}: ${balances[j]}`);
                }
                performAllTransactions();
            }
        });
    }
}

function performAllTransactions() {
    console.log('\nSuoritetaan nostot...\n');
    let index = 0;
    executeNextTransaction();

    function executeNextTransaction() {
        if (index >= transactions.length) {
            showFinalBalances();
            return;
        }

        const tx = transactions[index];
        
        // Hae nykyinen saldo ja luottoraja
        Tili.getTili(tx.account, (err, tilit) => {
            if (err) return console.error('Virhe:', err.message);
            
            const currentBalance = tilit[0].Saldo;
            const luottoraja = tilit[0].Luottoraja;
            
            const newBalance = luottoraja !== null ? currentBalance + tx.amount : currentBalance - tx.amount;
            const accountType = luottoraja !== null ? 'Luotto' : 'Debit';
            
            // Päivitä saldo
            Tili.editSaldo(tx.account, newBalance, tx.card, (err) => {
                if (err) return console.error('Virhe:', err.message);
                console.log(`Kortti ${tx.card}: Nosto ${tx.amount} (${accountType}) tililtä ${tx.account} (${currentBalance} -> ${newBalance})`);
                index++;
                executeNextTransaction();
            });
        });
    }
}

function showFinalBalances() {
    console.log('\nLoppusaldot:\n');
    let balances = {};
    let completed = 0;

    for (let i = 1; i <= 4; i++) {
        Tili.getTili(i, (err, tilit) => {
            if (err) return console.error('Virhe:', err.message);
            balances[i] = tilit[0].Saldo;
            completed++;
            
            if (completed === 4) {
                for (let j = 1; j <= 4; j++) {
                    console.log(`  Tili ${j}: ${balances[j]}`);
                }
                console.log('\nValmis!');
                process.exit(0);
            }
        });
    }
}
