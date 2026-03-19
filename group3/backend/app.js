require('dotenv').config();
const express = require('express');
const mysql = require('mysql2');
const app = express();
const cors =  require('cors');
const port = process.env.PORT;


const db = mysql.createConnection({
    host: process.env.DB_HOST,
    user: process.env.DB_USER,
    password: process.env.DB_PASSWORD,
    database: process.env.DB_NAME,
    port: process.env.DB_PORT
});

db.connect( (err) => {
    if (err) console.log(err);
    else console.log('Yhdistetty');
});

app.use(cors());

app.get('/api/ping', (req, res) => {
    res.send({
        msg: 'Hello from Express'
    });
});

app.listen(port, () => {
    console.log(`Server running on port ${port}`);
});