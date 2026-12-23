#ifndef SESSIONSMODEL_H
#define SESSIONSMODEL_H

#include <QAbstractTableModel>
#include <QSortFilterProxyModel>
#include <QString>
#include <vector>
#include "storage.h"

enum class SessionsColumn {
    Timestamp,
    Layer,
    Elapsed,
    Mistakes,
    WrongSymbols
};

class SessionsModel : public QAbstractTableModel {
    Q_OBJECT

public:
    enum Data {
        LayerIndex = Qt::UserRole
    };
    explicit SessionsModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    void setSessons(std::vector<Session> items);

private:
    std::vector<Session> m_data;
};

class SessionsProxyModel : public QSortFilterProxyModel {
    Q_OBJECT

public:
    explicit SessionsProxyModel(QObject *parent = nullptr);
    void setLayer(int layer);

protected:
    bool filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const;

private:
    int m_layer;
};

#endif // SESSIONSMODEL_H
