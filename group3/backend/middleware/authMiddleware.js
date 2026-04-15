const jwt = require('jsonwebtoken');

const userAuthMiddleware = (req, res, next) => {
    // Saadaan token Authorization headerista (Bearer token)
    const authHeader = req.headers['authorization'];
    const token = authHeader && authHeader.split(' ')[1];

    if (!token) {
        return res.status(401).json({ error: 'Token puuttuu. Kirjaudu ensin sisään.' });
    }

    // katsotaan onko token admin token jotta admin käyttäjät voivat käyttää user reittejä
    jwt.verify(token, process.env.JWT_ADMIN_SECRET, (err, decodedAdmin) => {
        if (!err) {
            req.user = decodedAdmin;
            // poistutaan tästä middlewaresta koska admin token on validi
            return next();
        }
        // Jos ei admin tokenia, tarkistetaan user token
        if (err) {
            jwt.verify(token, process.env.JWT_SECRET, (err, decoded) => {
                if (err) {
                    if (err.name === 'TokenExpiredError') {
                        return res.status(401).json({ error: 'Token vanhentui. Kirjaudu uudelleen sisään.' });
                    }
                    return res.status(403).json({ error: 'Virheellinen token' });
                }

                req.user = decoded;
                next();
            });
        }
    });
};

const adminAuthMiddleware = (req, res, next) => {
    const authHeader = req.headers['authorization'];
    const token = authHeader && authHeader.split(' ')[1];

    if (!token) {
        return res.status(401).json({ error: 'Token puuttuu. Kirjaudu ensin sisään.' });
    }

    jwt.verify(token, process.env.JWT_ADMIN_SECRET, (err, decoded) => {
        if (err) {
            if (err.name === 'TokenExpiredError') {
                return res.status(401).json({ error: 'Token vanhentui. Kirjaudu uudelleen sisään.' });
            }
            return res.status(403).json({ error: 'Virheellinen token' });
        }
        req.admin = decoded;
        next();
    });
};

module.exports = {
    userAuthMiddleware,
    adminAuthMiddleware
};

