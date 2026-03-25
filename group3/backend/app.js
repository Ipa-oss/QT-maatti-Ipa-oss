require('dotenv').config();
const express = require('express');
const app = express();
const cors =  require('cors');
const port = process.env.PORT;

require('./config/db'); // DB Yhteys

app.use(cors());
app.use(express.json());

// Virheenkäsittelijä JSON-virheille
app.use((err, req, res, next) => {
    console.error(err); 
  
    if(err.status === 400) return res.status(err.status).send('Mi Bomboclat You messed up the JSON');

    return next(err);
});

app.use('/api', require('./routes/api'));

app.listen(port, () => {
    console.log(`Server running on port ${port}`);
});
