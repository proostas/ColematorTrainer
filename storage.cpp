#include "storage.h"
#include <QSqlQuery>
#include <QUuid>
#include <QSqlError>
#include <QDebug>
#include <QJsonArray>
#include <QJsonDocument>
#include <QStringList>

Storage::Storage(QString const &dbPath)
    : m_connectionName{QUuid::createUuid().toString()}
{
    m_db = QSqlDatabase::addDatabase("QSQLITE", m_connectionName);
    m_db.setDatabaseName(dbPath);
}

Storage::~Storage()
{
    if (m_db.isOpen()) {
        m_db.close();
    }

    m_db = QSqlDatabase{};
    QSqlDatabase::removeDatabase(m_connectionName);
}

bool Storage::openDatabase()
{
    if (!m_db.open()) {
        qWarning() << "Failed to open database:" << m_db.lastError().text();
        return false;
    }

    return true;
}

bool Storage::createTables()
{
    QSqlQuery query{m_db};
    QString sql = R"(
        CREATE TABLE IF NOT EXISTS sessions (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            timestamp INTEGER NOT NULL,
            layer_index INTEGER NOT NULL,
            elapsed_ms INTEGER NOT NULL,
            mistakes INTEGER NOT NULL,
            wrong_symbols TEXT NOT NULL
        )
    )";
    if (!query.exec(sql)) {
        qWarning() << "Failed to create sessions table:" << query.lastError().text();
        return false;
    }
    sql = R"(
        CREATE INDEX IF NOT EXISTS idx_sessions_layer_index
        ON sessions (layer_index)
    )";
    if (!query.exec(sql)) {
        qWarning() << "Failed to create sessions.layer_index index:" << query.lastError().text();
        return false;
    }
    sql = R"(
        CREATE INDEX IF NOT EXISTS idx_sessions_layer_index_timestamp
        ON sessions (layer_index, timestamp DESC)
    )";
    return true;
}

bool Storage::logSession(const QDateTime &timestamp,
                         int layerIndex,
                         qint64 elapsedMs,
                         int mistakes, QStringList const &wrongSymbols)
{
    QSqlQuery query(m_db);
    query.prepare(R"(
        INSERT INTO sessions (
            timestamp,
            layer_index,
            elapsed_ms,
            mistakes,
            wrong_symbols
        ) VALUES (
            :timestamp,
            :layer_index,
            :elapsed_ms,
            :mistakes,
            :wrong_symbols
        ))");
    query.bindValue(":timestamp", timestamp.toMSecsSinceEpoch());
    query.bindValue(":layer_index", layerIndex);
    query.bindValue(":elapsed_ms", elapsedMs);
    query.bindValue(":mistakes", mistakes);
    QJsonDocument doc(QJsonArray::fromStringList(wrongSymbols));
    query.bindValue(":wrong_symbols", QString::fromUtf8(doc.toJson(QJsonDocument::Compact)));

    if (!query.exec()) {
        qWarning() << "Failed to insert session:" << query.lastError().text();
        return false;
    }
    return true;
}

QDateTime Storage::lastPracticed(int layerIndex)
{
    QSqlQuery query(m_db);
    query.prepare("SELECT MAX(timestamp) FROM sessions WHERE layer_index = :layer_index");
    query.bindValue(":layer_index", layerIndex);
    if (!query.exec()) {
        qWarning() << "Failed to get last practiced timestamp:" << query.lastError().text();
        return QDateTime{};
    }
    if (!query.next()) {
        return QDateTime{};
    }

    auto timestamp = query.value(0).toLongLong();
    return timestamp ? QDateTime::fromMSecsSinceEpoch(timestamp) : QDateTime{};
}

std::vector<Session> Storage::allSessions()
{
    std::vector<Session> sessions;
    QSqlQuery query(m_db);

    if (!query.exec("SELECT id, timestamp, layer_index, elapsed_ms, mistakes, wrong_symbols FROM sessions")) {
        qWarning() << "Failed to select all sessions:" << query.lastError().text();
        return sessions;
    }

    while (query.next()) {
        Session session;
        session.id = query.value(0).toInt();
        session.timestamp = QDateTime::fromMSecsSinceEpoch(query.value(1).toLongLong());
        session.layerIndex = query.value(2).toInt();
        session.elapsedMs = query.value(3).toLongLong();
        session.mistakes = query.value(4).toInt();

        QJsonParseError error;
        QJsonDocument doc = QJsonDocument::fromJson(query.value(5).toString().toUtf8(), &error);
        QStringList wrongSymbols;
        if (error.error == QJsonParseError::NoError && doc.isArray()) {
            QJsonArray const array = doc.array();
            wrongSymbols.reserve(array.size());

            for (const QJsonValue &val : array) {
                wrongSymbols.append(val.toString());
            }
        }
        session.wrongSymbols = wrongSymbols;

        sessions.push_back(session);
    }
    return sessions;
}

std::vector<Session> Storage::layerSessionsAfter(int layer_index, QDateTime timestamp)
{
    std::vector<Session> sessions;
    QSqlQuery query(m_db);

    query.prepare(R"(
        SELECT id, timestamp, layer_index, elapsed_ms, mistakes, wrong_symbols
        FROM sessions
        WHERE layer_index = :layer_index AND timestamp >= :timestamp
    )");

    query.bindValue(":layer_index", layer_index);
    query.bindValue(":timestamp", timestamp.toMSecsSinceEpoch());
    if (!query.exec()) {
        qWarning() << "Failed to select layer sessions:" << query.lastError().text();
        return sessions;
    }

    while (query.next()) {
        Session session;
        session.id = query.value(0).toInt();
        session.timestamp = QDateTime::fromMSecsSinceEpoch(query.value(1).toLongLong());
        session.layerIndex = query.value(2).toInt();
        session.elapsedMs = query.value(3).toLongLong();
        session.mistakes = query.value(4).toInt();

        QJsonParseError error;
        QJsonDocument doc = QJsonDocument::fromJson(query.value(5).toString().toUtf8(), &error);
        QStringList wrongSymbols;
        if (error.error == QJsonParseError::NoError && doc.isArray()) {
            QJsonArray const array = doc.array();
            wrongSymbols.reserve(array.size());

            for (const QJsonValue &val : array) {
                wrongSymbols.append(val.toString());
            }
        }
        session.wrongSymbols = wrongSymbols;

        sessions.push_back(session);
    }
    return sessions;
}
