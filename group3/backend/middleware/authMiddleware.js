const jwt = require('jsonwebtoken');

const authMiddleware = (req, res, next) => {
    // Saadaan token Authorization headerista (Bearer token)
    const authHeader = req.headers['authorization'];
    const token = authHeader && authHeader.split(' ')[1];

    if (!token) {
        return res.status(401).json({ error: 'Token puuttuu. Kirjaudu ensin sisään.' });
    }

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
};

module.exports = authMiddleware;
