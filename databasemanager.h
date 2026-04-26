#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QVariant>
#include <QMap>

class DatabaseManager {
public:
    static DatabaseManager& getInstance();

    bool connect();
    void disconnect();
    bool isConnected() const;
    bool testConnection();

    QSqlQuery executeQuery(const QString& query, const QMap<QString, QVariant>& params = QMap<QString, QVariant>());
    bool executeNonQuery(const QString& query, const QMap<QString, QVariant>& params = QMap<QString, QVariant>());
    QVariant getLastInsertId();

private:
    DatabaseManager();
    ~DatabaseManager();
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    QSqlDatabase db;
    bool connected;
};

#endif
