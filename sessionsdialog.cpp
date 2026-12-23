#include "sessionsdialog.h"
#include <QSortFilterProxyModel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTableView>
#include <QPushButton>
#include "layerselector.h"

SessionsDialog::SessionsDialog(std::vector<Session> sessions, QWidget *parent)
    : QDialog{parent}
{
    auto *model = new SessionsModel(this);
    model->setSessons(std::move(sessions));
    auto *proxyModel = new SessionsProxyModel(this);
    proxyModel->setSourceModel(model);
    auto *tableView = new QTableView(this);
    tableView->setModel(proxyModel);
    tableView->setSortingEnabled(true);
    tableView->sortByColumn(static_cast<int>(SessionsColumn::Timestamp), Qt::DescendingOrder);

    auto *layerSelector = new LayerSelector{this, true};
    connect(layerSelector, &LayerSelector::layerActivated, this, [this, proxyModel](int layer){
        proxyModel->setLayer(layer);
    });

    auto *button = new QPushButton("OK", this);
    connect(button, &QPushButton::clicked, this, [this]{
        close();
    });

    auto *topLayout = new QHBoxLayout();
    topLayout->addStretch();
    topLayout->addWidget(layerSelector);
    topLayout->addStretch();

    auto *bottomLayout = new QHBoxLayout();
    bottomLayout->addStretch();
    bottomLayout->addWidget(button);
    bottomLayout->addStretch();

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(4);
    mainLayout->addLayout(topLayout);
    mainLayout->addWidget(tableView);
    mainLayout->addLayout(bottomLayout);

    setLayout(mainLayout);

    resize(600, 400);
}
