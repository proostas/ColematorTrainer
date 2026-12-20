#include "sessionsdialog.h"
#include <QSortFilterProxyModel>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QTableView>
#include <QPushButton>

SessionsDialog::SessionsDialog(std::vector<Session> sessions, QWidget *parent)
    : QDialog{parent}
{
    auto *model = new SessionsModel(this);
    model->setSessons(std::move(sessions));
    auto *proxyModel = new QSortFilterProxyModel(this);
    proxyModel->setSourceModel(model);
    auto *tableView = new QTableView(this);
    tableView->setModel(proxyModel);
    tableView->setSortingEnabled(true);
    tableView->sortByColumn(static_cast<int>(SessionsColumn::Timestamp), Qt::DescendingOrder);

    auto *button = new QPushButton("OK", this);
    connect(button, &QPushButton::clicked, this, [this]{
        close();
    });

    auto *bottomLayout = new QHBoxLayout();
    bottomLayout->addStretch();
    bottomLayout->addWidget(button);
    bottomLayout->addStretch();

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(tableView);
    mainLayout->addLayout(bottomLayout);

    setLayout(mainLayout);

    resize(600, 400);
}
