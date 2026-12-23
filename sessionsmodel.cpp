#include "sessionsmodel.h"
#include "model.h"

SessionsModel::SessionsModel(QObject *parent)
    : QAbstractTableModel(parent)
{

}

int SessionsModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : static_cast<int>(m_data.size());
}

int SessionsModel::columnCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : static_cast<int>(SessionsColumn::WrongSymbols)+1;
}

QVariant SessionsModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return {};

    const auto &session = m_data[index.row()];
    if (role == Qt::DisplayRole) {
        switch (static_cast<SessionsColumn>(index.column())) {
        case SessionsColumn::Timestamp:
            return session.timestamp;
        case SessionsColumn::Layer:
            return Model::layerName(static_cast<Model::Layer>(session.layerIndex));
        case SessionsColumn::Elapsed:
            return session.elapsedMs/1000.0;
        case SessionsColumn::Mistakes:
            return session.mistakes;
        case SessionsColumn::WrongSymbols:
            return session.wrongSymbols.join(", ");
        default:
            return {};
        }
    } else if (role == LayerIndex) {
        return session.layerIndex;
    }

    return {};
}

QVariant SessionsModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal)
        return {};

    switch (static_cast<SessionsColumn>(section)) {
    case SessionsColumn::Timestamp:
        return QStringLiteral("Timestamp");
    case SessionsColumn::Layer:
        return QStringLiteral("Layer");
    case SessionsColumn::Elapsed:
        return QStringLiteral("Elapsed");
    case SessionsColumn::Mistakes:
        return QStringLiteral("Mistakes");
    case SessionsColumn::WrongSymbols:
        return QStringLiteral("Wrong symbols");
    default:
        return {};
    }
}

void SessionsModel::setSessons(std::vector<Session> items)
{
    beginResetModel();
    m_data = std::move(items);
    endResetModel();
}

SessionsProxyModel::SessionsProxyModel(QObject *parent)
    : QSortFilterProxyModel{parent},
      m_layer{-1}
{

}

void SessionsProxyModel::setLayer(int layer)
{
    if (m_layer == layer)
        return;

    m_layer = layer;
    invalidateFilter();
}

bool SessionsProxyModel::filterAcceptsRow(int sourceRow, const QModelIndex &sourceParent) const
{
    if (m_layer == -1)
        return true;

    const QModelIndex layerIndex = sourceModel()->index(sourceRow, 2, sourceParent);
    return layerIndex.data(SessionsModel::LayerIndex).toInt() == m_layer;
}
