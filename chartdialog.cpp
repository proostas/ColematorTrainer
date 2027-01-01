#include "chartdialog.h"
#include <QDateTime>
#include <QChart>
#include <QChartView>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QStyleHints>
#include <QDateTime>

ChartDialog::ChartDialog(Storage &storage, QWidget *parent)
    : QDialog{parent}
    , m_storage{storage}
    , m_startDate{}
    , m_layerSelector{new LayerSelector{this}}
    , m_periodSelector{new QComboBox{this}}
    , m_timeAxis{new QDateTimeAxis{}}
    , m_elapsedAxis{new QValueAxis{}}
    , m_mistakesAxis{new QValueAxis{}}
    , m_elapsedSeries{new QLineSeries{}}
    , m_mistakesSeries{new QLineSeries{}}
    , m_chart{new QChart{}}
    , m_chartView{new QChartView{m_chart}}
{
    bool isDark = QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Dark;

    m_startDate = QDateTime::currentDateTime().addDays(-14);
    QDateTime endDate = QDateTime::currentDateTime();

    m_elapsedSeries->setName("Elapsed");
    m_elapsedSeries->setPointsVisible(true);
    m_elapsedSeries->setMarkerSize(2.0);

    m_mistakesSeries->setName("Mistakes");
    m_mistakesSeries->setPointsVisible(true);
    m_mistakesSeries->setMarkerSize(2.0);

    m_chart->setTheme(isDark ? QChart::ChartThemeDark : QChart::ChartThemeLight);
    m_chart->setAnimationOptions(QChart::NoAnimation);
    m_chart->setTitle("");
    m_chart->legend()->hide();
    m_chart->setMargins(QMargins(0, 0, 0, 0));
    m_chart->addSeries(m_elapsedSeries);
    m_chart->addSeries(m_mistakesSeries);

    m_timeAxis->setTitleText("Date");
    m_timeAxis->setFormat("dd");
    m_timeAxis->setRange(m_startDate, endDate);
    m_timeAxis->setTickCount(m_startDate.daysTo(endDate) + 1);
    m_chart->addAxis(m_timeAxis, Qt::AlignBottom);

    m_elapsedAxis->setTitleText("Elapsed");
    m_elapsedAxis->setLinePenColor(m_elapsedSeries->pen().color());
    m_elapsedAxis->setLabelsColor(m_elapsedSeries->pen().color());
    m_elapsedAxis->setTickCount(6);
    m_elapsedAxis->setRange(0, 200);
    m_chart->addAxis(m_elapsedAxis, Qt::AlignLeft);

    m_mistakesAxis->setTitleText("Mistakes");
    m_mistakesAxis->setLabelFormat("%d");
    m_mistakesAxis->setLinePenColor(m_mistakesSeries->pen().color());
    m_mistakesAxis->setLabelsColor(m_mistakesSeries->pen().color());
    m_mistakesAxis->setTickCount(m_elapsedAxis->tickCount());
    m_mistakesAxis->setRange(0, m_mistakesAxis->tickCount() - 1);
    m_chart->addAxis(m_mistakesAxis, Qt::AlignRight);

    m_elapsedSeries->attachAxis(m_timeAxis);
    m_elapsedSeries->attachAxis(m_elapsedAxis);

    m_mistakesSeries->attachAxis(m_timeAxis);
    m_mistakesSeries->attachAxis(m_mistakesAxis);

    m_chartView->setRenderHint(QPainter::Antialiasing);

    connect(m_layerSelector, &LayerSelector::layerActivated, this, &ChartDialog::updateChart);

    m_periodSelector->addItems(QStringList{} << "Two weeks" << "Four weeks" << "Eight weeks" << "One year");
    connect(m_periodSelector, &QComboBox::activated, this, [this](int index){
        QDateTime endDate = QDateTime::currentDateTime();
        switch (index) {
        case TwoWeeks:
            m_startDate = endDate.addDays(-14);
            m_timeAxis->setTickCount(m_startDate.daysTo(endDate) + 1);
            m_timeAxis->setFormat("dd");
            break;
        case FourWeeks:
            m_startDate = endDate.addDays(-14*2);
            m_timeAxis->setTickCount(m_startDate.daysTo(endDate)/2 + 1);
            m_timeAxis->setFormat("dd");
            break;
        case EightWeeks:
            m_startDate = endDate.addDays(-14*4);
            m_timeAxis->setTickCount(m_startDate.daysTo(endDate)/4 + 1);
            m_timeAxis->setFormat("dd");
            break;
        case OneYear:
            m_startDate = endDate.addYears(-1);
            m_timeAxis->setTickCount(13);
            m_timeAxis->setFormat("MMM d");
            break;
        }
        m_timeAxis->setRange(m_startDate, endDate);

        updateChart(m_layerSelector->currentLayer());
    });

    auto *button = new QPushButton("OK", this);
    connect(button, &QPushButton::clicked, this, [this]{
        close();
    });

    auto *topLayout = new QHBoxLayout();
    topLayout->addStretch();
    topLayout->addWidget(m_layerSelector);
    topLayout->addWidget(m_periodSelector);
    topLayout->addStretch();

    auto *bottomLayout = new QHBoxLayout();
    bottomLayout->addStretch();
    bottomLayout->addWidget(button);
    bottomLayout->addStretch();

    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setSpacing(4);
    mainLayout->addLayout(topLayout);
    mainLayout->addWidget(m_chartView);
    mainLayout->addLayout(bottomLayout);

    setLayout(mainLayout);

    resize(700, 400);

    updateChart(m_layerSelector->currentLayer());
}

void ChartDialog::setLayer(int layer)
{
    m_layerSelector->setCurrentLayer(layer);
    updateChart(m_layerSelector->currentLayer());
}

void ChartDialog::updateChart(int layer)
{
    qDebug() << "Updating the chart for layer" << layer;

    double elapsedMax{};
    QList<QPointF> elapsedPoints;
    QList<QPointF> mistakePoints;
    for (auto &session : m_storage.layerSessionsAfter(layer, m_startDate.addDays(-1))) {
        auto timestamp = session.timestamp.toMSecsSinceEpoch();
        auto elapsed = session.elapsedMs/1000.0;
        elapsedPoints.append(QPointF(timestamp, elapsed));
        mistakePoints.append(QPointF(session.timestamp.toMSecsSinceEpoch(), session.mistakes));
        elapsedMax = std::max(elapsedMax, elapsed);
    }
    m_elapsedSeries->replace(elapsedPoints);
    m_mistakesSeries->replace(mistakePoints);

    m_elapsedAxis->setRange(0, elapsedMax + 10.0);

    m_chart->update();
    if (m_chart->scene()) {
        m_chart->scene()->update();
    }
    m_chartView->viewport()->update();
}
