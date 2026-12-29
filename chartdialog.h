#ifndef CHARTDIALOG_H
#define CHARTDIALOG_H

#include <QDialog>
#include <QDateTimeAxis>
#include <QValueAxis>
#include <QLineSeries>
#include <QChart>
#include <QChartView>
#include "storage.h"
#include "layerselector.h"

class ChartDialog : public QDialog
{
    Q_OBJECT
public:
    ChartDialog(Storage &storage, QWidget *parent = nullptr);
    void setLayer(int layer);

private slots:
    void updateChart(int layer);

private:
    Storage &m_storage;
    LayerSelector *m_layerSelector;
    QDateTimeAxis *m_timeAxis;
    QValueAxis *m_elapsedAxis;
    QValueAxis *m_mistakesAxis;
    QLineSeries *m_elapsedSeries;
    QLineSeries *m_mistakesSeries;
    QChart *m_chart;
    QChartView *m_chartView;
};

#endif // CHARTDIALOG_H
