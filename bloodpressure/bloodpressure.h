#ifndef BLOODPRESSURE_H
#define BLOODPRESSURE_H

#include <QObject>
#include <QVector>
#include <QLabel>
#include <qwt_plot.h>
#include <qwt_plot_curve.h>
#include <qwt_plot_grid.h>
#include "common/dataworker.h"
#include "common/serialtool.h"
#include "bloodpressure/plotdata.h"

class BloodPressure : public QObject
{
    Q_OBJECT
public:
    explicit BloodPressure(QwtPlot *plot, QLabel *hbpLabel, QLabel *lbpLabel, QLabel *pulseLabel, QObject *parent = nullptr);
    ~BloodPressure();

    void setParam(int sampleRate, double xWidth);
    void buildPlot();
    void drawHistoryData(quint64 startTime, QVector<unsigned char> hbpHistory,
                         QVector<unsigned char> lbpHistory, QVector<unsigned char> pulseHistory);
    bool serialPortInit();
    bool serialPortClose();

    SerialTool *m_serial;

private slots:
    void receiveBPData();
    void receiveParsedBP(int systolic, int diastolic, int pulse);

private:
    QwtPlot *m_plot;
    QLabel *m_hbpLabel;
    QLabel *m_lbpLabel;
    QLabel *m_pulseLabel;

    QwtPlotCurve *m_hbpCurve;
    QwtPlotCurve *m_lbpCurve;
    QwtPlotCurve *m_pulseCurve;
    QwtPlotGrid *m_grid;

    PlotData *m_hbpData;
    PlotData *m_lbpData;
    PlotData *m_pulseData;

    int m_sampleRate;
    double m_xWidth;
};

#endif // BLOODPRESSURE_H
