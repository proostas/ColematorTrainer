#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QKeyEvent>
#include <QStandardPaths>
#include <QDir>
#include <QDesktopServices>
#include <QUrl>
#include <QFileInfo>
#include "sessionsdialog.h"
#include "chartdialog.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_model{this}
    , m_storage{QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)+"/local.db"}
{
    ui->setupUi(this);

    m_storageAvailable = m_storage.openDatabase() && m_storage.createTables();

    m_map = {{
        ui->r1c1, ui->r1c2, ui->r1c3, ui->r1c4, ui->r1c5, ui->r1c6,
              ui->r1c7, ui->r1c8, ui->r1c9, ui->r1c10, ui->r1c11, ui->r1c12,
        ui->r2c1, ui->r2c2, ui->r2c3, ui->r2c4, ui->r2c5, ui->r2c6,
              ui->r2c7, ui->r2c8, ui->r2c9, ui->r2c10, ui->r2c11, ui->r2c12,
        ui->r3c1, ui->r3c2, ui->r3c3, ui->r3c4, ui->r3c5, ui->r3c6,
              ui->r3c7, ui->r3c8, ui->r3c9, ui->r3c10, ui->r3c11, ui->r3c12,
        ui->th1, ui->th2, ui->th3, ui->th4, ui->th5, ui->th6
    }};

    for (auto vk : m_map) {
        connect(vk, &KeyLabel::doubleClicked, this, &MainWindow::onKeyLabelDoubleClicked);
    }

    showLayerStatusBarInfo(ui->layer->currentLayer());

    m_model.setCurrentLayerIndex(static_cast<Model::Layer>(ui->layer->currentLayer()));
    reset();

    connect(ui->layer, &LayerSelector::layerActivated, this, [this](int layer){
        showLayerStatusBarInfo(layer);
        m_model.setCurrentLayerIndex(static_cast<Model::Layer>(layer));
        reset();
    });

    connect(ui->startButton, &QPushButton::clicked, this, &MainWindow::start);

    connect(ui->actionQuit, &QAction::triggered, qApp, &QApplication::quit);
    connect(ui->actionShowLog, &QAction::triggered, this, []{
        QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        QFileInfo fileInfo{path + "/sessions.log"};
        if (!fileInfo.exists() || !fileInfo.isFile())
            return;

        QUrl fileUrl = QUrl::fromLocalFile(fileInfo.absoluteFilePath());
        QDesktopServices::openUrl(fileUrl);
    });
    connect(ui->actionShowSessions, &QAction::triggered, this, [this]{
        SessionsDialog dialog(m_storage.allSessions(), this);
        dialog.exec();
    });
    connect(ui->actionShowChart, &QAction::triggered, this, [this]{
        ChartDialog dialog(m_storage, this);
        dialog.setLayer(ui->layer->currentLayer());
        dialog.exec();
    });
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::fixUp()
{
    QString path = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    qDebug() << path;

    QDir dir(path);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if (event->modifiers() & Qt::ControlModifier && event->key() == Qt::Key_S) {
        start();
        return;
    }

    if (!m_model.isRunning()) {
        QMainWindow::keyPressEvent(event);
        return;
    }

    auto currentKey = m_model.currentKey();

    if (m_model.isRunning() && event->modifiers() & Qt::ShiftModifier && event->key() == Qt::Key_Escape) {
        m_model.discloseCurrentKey();
        m_map[m_model.currentKeyIndex]->setText(currentKey.symbol);
        m_map[m_model.currentKeyIndex]->setStyleSheet(Key::styleSheet(Key::Incorrect));
        next();
        return;
    } else if (m_model.isRunning() && currentKey.checkSymbol == event->text()) {
        if (!currentKey.disclosed) {
            m_map[m_model.currentKeyIndex]->setText(currentKey.symbol);
            m_model.discloseCurrentKey();
            return;
        } else {
            m_map[m_model.currentKeyIndex]->setStyleSheet(Key::styleSheet(Key::Correct));
            m_model.approveCurrentKey();
            next();
            return;
        }
    }

    QMainWindow::keyPressEvent(event);
}

void MainWindow::reset()
{
    m_model.reset();

    int i{};
    for (auto vk : m_map) {
        auto k = m_model.key(i);
        vk->setText(k.symbol);
        if (k.used) {
            vk->setStyleSheet(Key::styleSheet(Key::Used));
            vk->setText(k.tested ? "" : k.symbol);
        } else {
            vk->setStyleSheet(Key::styleSheet(Key::Unused));
            vk->setText("");
        }
        i++;
    }
}

void MainWindow::start()
{
    reset();
    next();
    m_model.start();
}

void MainWindow::next()
{
    auto currentKey = m_model.advance();
    if (currentKey != -1) {
        m_map[currentKey]->setStyleSheet(Key::styleSheet(Key::Tested));
    } else {
        auto mistakes = m_model.countMistakes();
        m_storage.logSession(
            QDateTime::currentDateTime(),
            m_model.currentLayerIndex,
            m_model.elapsedMs,
            mistakes.first,
            mistakes.second
        );
        ui->statusbar->showMessage(QString("Finished in %1 secs").arg(m_model.elapsedMs/1000.0), 10000);
    }
}

void MainWindow::onKeyLabelDoubleClicked()
{
    if (!m_model.isRunning())
        return;

    auto it = std::find(m_map.begin(), m_map.end(), sender());
    if (it == m_map.end())
        return;

    auto index = static_cast<int>(std::distance(m_map.begin(), it));
    if (m_model.flipTheAnswer(index)) {
        (*it)->setStyleSheet(Key::styleSheet(m_model.key(index).correct ? Key::Correct : Key::Incorrect));
    }
}

void MainWindow::showLayerStatusBarInfo(int layer)
{
    ui->statusbar->showMessage(QString{"Last practiced %1, switch to %2 layout to practice"}
        .arg(formatLastPracticed(m_storage.lastPracticed(layer)))
        .arg(Model::requiredPhysicalLayout(static_cast<Model::Layer>(layer))),
        5000
    );
}

QString MainWindow::formatLastPracticed(QDateTime const &past) const
{
    if (past.isNull())
        return "never";

    auto const now = QDateTime::currentDateTime();

    auto const seconds = past.secsTo(now);
    if (seconds < 60)
        return "just now";

    auto const minutes = seconds / 60;
    if (minutes < 60)
        return QString{"%1 minute%2 ago"}.arg(minutes).arg(minutes == 1 ? "" : "s");

    auto const hours = minutes / 60;
    if (hours < 24)
        return QString{"%1 hour%2 ago"}.arg(hours).arg(hours == 1 ? "" : "s");

    auto const days = hours / 24;
    return QString{"%1 day%2 ago"}.arg(days).arg(days == 1 ? "" : "s");
}
