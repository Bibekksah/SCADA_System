#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

inline bool initializeDatabase() {
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("scada_system.db");

    if (!db.open()) {
        qDebug() << "Database Connection Failed: " << db.lastError().text();
        return false;
    }

    QSqlQuery query;
    // Tracks username, password hash string, failure attempt counters, and the binary block flag state
    query.exec("CREATE TABLE IF NOT EXISTS users ("
               "username TEXT PRIMARY KEY, "
               "password TEXT NOT NULL, "
               "attempts INTEGER DEFAULT 0, "
               "is_blocked INTEGER DEFAULT 0)");

    // Master Administrator Account Credentials Setup
    query.exec("INSERT OR IGNORE INTO users (username, password, attempts, is_blocked) "
               "VALUES ('admin', 'admin123', 0, 0)");

    // Regular Pre-Registered Operator Fallback Accounts Setup
    query.exec("INSERT OR IGNORE INTO users (username, password, attempts, is_blocked) "
               "VALUES ('bibek', '1234', 0, 0)");

    // Initialize historical charts logs tracking tables as well
    query.exec("CREATE TABLE IF NOT EXISTS historical_logs (id INTEGER PRIMARY KEY AUTOINCREMENT, temperature INTEGER)");
    return true;
}

#endif // DATABASE_H
