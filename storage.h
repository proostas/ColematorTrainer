#ifndef STORAGE_H
#define STORAGE_H

#include <QSqlDatabase>
#include <QDateTime>

struct Session
{
    int id = -1;
    QDateTime timestamp;
    int languageIndex;
    qint64 elapsedMs;
    int mistakes;
    QStringList wrongSymbols;
};

class Storage
{
public:
    Storage(QString const &dbPath);
    ~Storage();

    bool openDatabase();
    bool createTables();
    bool logSession(QDateTime const &timestamp,
                    int languageIndex,
                    qint64 elapsedMs, int mistakes,
                    QStringList const &wrongSymbols);

    std::vector<Session> allSessions();
private:
    QSqlDatabase m_db;
    QString m_connectionName;
};

#endif // STORAGE_H
