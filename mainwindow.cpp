#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QKeyEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    m_map = {{
        ui->r1c1, ui->r1c2, ui->r1c3, ui->r1c4, ui->r1c5, ui->r1c6,
              ui->r1c7, ui->r1c8, ui->r1c9, ui->r1c10, ui->r1c11, ui->r1c12,
        ui->r2c1, ui->r2c2, ui->r2c3, ui->r2c4, ui->r2c5, ui->r2c6,
              ui->r2c7, ui->r2c8, ui->r2c9, ui->r2c10, ui->r2c11, ui->r2c12,
        ui->r3c1, ui->r3c2, ui->r3c3, ui->r3c4, ui->r3c5, ui->r3c6,
              ui->r3c7, ui->r3c8, ui->r3c9, ui->r3c10, ui->r3c11, ui->r3c12,
        ui->th1, ui->th2, ui->th3, ui->th4, ui->th5, ui->th6
    }};

    m_model.setCurrentLanguageIndex(ui->language->currentIndex());
    reset();

    connect(ui->language, &QComboBox::activated, this, [this](int index){
        m_model.setCurrentLanguageIndex(index);
        reset();
    });

    connect(ui->startButton, &QPushButton::clicked, this, &MainWindow::start);
}

MainWindow::~MainWindow()
{
    delete ui;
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

    if (m_model.isRunning() && event->key() == Qt::Key_Space) {
        m_map[m_model.currentKeyIndex]->setText(currentKey.symbol);
        m_map[m_model.currentKeyIndex]->setStyleSheet(
            Key::defaultStyleSheet()+"background-color: rgb(204, 82, 82);"
        );
        next();
        return;
    } else if (m_model.isRunning() && currentKey.checkSymbol == event->text()) {
        if (!currentKey.disclosed) {
            m_map[m_model.currentKeyIndex]->setText(currentKey.symbol);
            m_model.discloseCurrentKey();
            return;
        } else {
            m_map[m_model.currentKeyIndex]->setStyleSheet(
                Key::defaultStyleSheet()+"background-color: rgb(72, 148, 106);"
            );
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
            vk->setStyleSheet(
                Key::defaultStyleSheet()+"background-color: rgb(142, 142, 147);"
            );
            vk->setText(k.tested ? "" : k.symbol);
        } else {
            vk->setStyleSheet(
                Key::defaultStyleSheet()+"background-color: rgb(100, 100, 100);"
            );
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
        m_map[currentKey]->setStyleSheet(
            Key::defaultStyleSheet()+"background-color: rgb(78, 132, 196);"
        );
    } else {
        ui->statusbar->showMessage(QString("Finished in %1 secs").arg(m_model.elapsedMs/1000.0), 10000);
    }
}
