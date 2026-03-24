require('dotenv').config();
const express = require('express');
const app = express();
const cors =  require('cors');
const port = process.env.PORT;

require('./config/db'); // DB Yhteys

app.use(cors());
app.use(express.json());
//app.use(express.bodyParser()); 

app.use('/api', require('./routes/api'));


app.listen(port, () => {
    console.log(`Server running on port ${port}`);
});