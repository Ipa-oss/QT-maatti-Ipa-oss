const db = require('../config/db');
const bcrypt = require('bcrypt');

const admin = {
    getAdminById: (id, callback) => {
        db.query('SELECT * FROM admin WHERE idAdmin = ?', [id], (err, results) => {
            if (err) return callback(err);
            callback(null, results[0]);
        });
    },
    getIdByName: (username, callback) => {
        db.query('SELECT idAdmin FROM admin WHERE username = ?', [username], (err, results) => {
            if (err) return callback(err);
            if (results.length === 0) return callback(null, null);
            callback(null, results[0].idAdmin);
        });
    },
    createAdmin: (adminData, callback) => {
        const { username, password } = adminData;
        bcrypt.hash(password, 10, (err, hashedPassword) => {
            if (err) return callback(err);
            db.query('INSERT INTO admin (username, password) VALUES (?, ?)',
                [username, hashedPassword], (err, result) => {
                    if (err) return callback(err);
                    callback(null, { id: result.insertId, username });
                }
            );    
        });
    },
    /* createAdmin body esim:
    {
        "username": "admin1",
        "password": "salasana123"
    }
    */
    deleteAdmin: (id, callback) => {
        db.query('DELETE FROM admin WHERE idAdmin = ?', [id], (err, result) => {
            if (err) return callback(err);
            callback(null, result);
        });
    },
    changePassword: (id, newPassword, callback) => {
        bcrypt.hash(newPassword, 10, (err, hashedPassword) => {
            if (err) return callback(err);
            db.query('UPDATE admin SET password = ? WHERE idAdmin = ?', [hashedPassword, id], (err, result) => {
                if (err) return callback(err);
                callback(null, result);
            });
        });
    },
    /* changePassword body esim:
    {
        "password": "uusisalasana456"
    }
    */
    adminLogin: (username, password, callback) => {
        db.query('SELECT * FROM admin WHERE username = ?', [username], (err, results) => {
            if (err) return callback(err);
            if (results.length === 0) return callback(true);
            const admin = results[0];
            bcrypt.compare(password, admin.password, (err, isMatch) => {
                if (err) return callback(err);
                if (!isMatch) return callback(true);
                callback(null, admin);
            });
        });
    }
    /* adminLogin body esim:
    {
        "username": "admin1",
        "password": "salasana123"
    }
    */
};

module.exports = admin;