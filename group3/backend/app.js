require('dotenv').config()
const express = require('express')
const mysql = require('mysql2')
const app = express()
const port = process.env.PORT

const db = mysql.createConnection({
    host: process.env.DB_HOST,
    user: process.env.DB_USER,
    password: process.env.DB_PASSWORD,
    database: process.env.DB_NAME,
    port: process.env.DB_PORT
})

db.connect(function(err) {
    if (err) throw err;
    console.log("Yhdistetty")
})


app.get('/', (req, res) => {
    res.send('Hello World!')
})

app.listen(port, () => {
    console.log(`App listening on port ${port}`)
})