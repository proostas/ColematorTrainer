#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <array>

#include "model.h"
#include "keylabel.h"
#include "storage.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QLabel;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    static void fixUp();

protected:
    void keyPressEvent(QKeyEvent *event) override;

private:
    void reset();
    void start();
    void next();

private:
    void onKeyLabelDoubleClicked();
    void showLayerStatusBarInfo(int layer);
    QString formatLastPracticed(const QDateTime &past) const;

private:
    Ui::MainWindow *ui;
    std::array<KeyLabel*, 42> m_map;
    Model m_model;
    Storage m_storage;
    bool m_storageAvailable;
};
#endif // MAINWINDOW_H
