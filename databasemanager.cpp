#include "databasemanager.h"
#include <QSqlError>
#include <QDebug>

DatabaseManager::DatabaseManager() : connected(false)
{
    db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName("localhost");
    db.setPort(5432);
    db.setDatabaseName("HotelDB");
    db.setUserName("postgre");
    db.setPassword("postgres");
}

DatabaseManager::~DatabaseManager()
{
    disconnect();
}

DatabaseManager& DatabaseManager::getInstance()
{
    static DatabaseManager instance;
    return instance;
}

bool DatabaseManager::connect()
{
    if (connected && db.isOpen()) {
        return true;
    }

    if (!db.open()) {
        qDebug() << "Database connection error:" << db.lastError().text();
        connected = false;
        return false;
    }

    connected = true;
    return true;
}

void DatabaseManager::disconnect()
{
    if (db.isOpen()) {
        db.close();
    }
    connected = false;
}

bool DatabaseManager::isConnected() const
{
    return connected && db.isOpen();
}

QSqlQuery DatabaseManager::executeQuery(const QString& query, const QMap<QString, QVariant>& params)
{
    QSqlQuery sqlQuery(db);
    sqlQuery.prepare(query);

    for (auto it = params.begin(); it != params.end(); ++it) {
        sqlQuery.bindValue(":" + it.key(), it.value());
    }

    if (!sqlQuery.exec()) {
        qDebug() << "Query execution error:" << sqlQuery.lastError().text();
        qDebug() << "Query:" << query;
    }

    return sqlQuery;
}

bool DatabaseManager::executeNonQuery(const QString& query, const QMap<QString, QVariant>& params)
{
    QSqlQuery sqlQuery = executeQuery(query, params);
    return sqlQuery.lastError().type() == QSqlError::NoError;
}

QVariant DatabaseManager::getLastInsertId()
{
    QSqlQuery query = executeQuery("SELECT lastval()");
    if (query.next()) {
        return query.value(0);
    }
    return QVariant();
}
