#ifndef STORAGE_H
#define STORAGE_H

#include <QSqlDatabase>
#include <QDateTime>

struct Session
{
    int id = -1;
    QDateTime timestamp;
    int layerIndex;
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
                    int layerIndex,
                    qint64 elapsedMs, int mistakes,
                    QStringList const &wrongSymbols);
    QDateTime lastPracticed(int layerIndex);

    std::vector<Session> allSessions();
    std::vector<Session> layerSessionsAfter(int layer_index, QDateTime timestamp);
private:
    QSqlDatabase m_db;
    QString m_connectionName;
};

#endif // STORAGE_H
