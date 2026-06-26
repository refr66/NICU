#include "bloodpressure/bloodpressure.h"
#include <QDateTime>
#include <QDebug>
#include "common/databridge.h"

BloodPressure::BloodPressure(QwtPlot *plot, QLabel *hbpLabel, QLabel *lbpLabel, QLabel *pulseLabel, QObject *parent)
    : QObject(parent), m_plot(plot), m_hbpLabel(hbpLabel), m_lbpLabel(lbpLabel), m_pulseLabel(pulseLabel)
{
    m_hbpData = new PlotData();
    m_lbpData = new PlotData();
    m_pulseData = new PlotData();
    m_sampleRate = 1;
    m_xWidth = 60;
    m_serial = nullptr;
}

BloodPressure::~BloodPressure()
{
    delete m_hbpData;
    delete m_lbpData;
    delete m_pulseData;
    delete m_hbpCurve;
    delete m_lbpCurve;
    delete m_pulseCurve;
    delete m_grid;
    if (m_serial)
    {
        m_serial->serialClose();
        delete m_serial;
    }
}

void BloodPressure::setParam(int sampleRate, double xWidth)
{
    m_sampleRate = sampleRate;
    m_xWidth = xWidth;
    m_hbpData->setParam(sampleRate, xWidth);
    m_lbpData->setParam(sampleRate, xWidth);
    m_pulseData->setParam(sampleRate, xWidth);
}

void BloodPressure::buildPlot()
{
    m_hbpCurve = new QwtPlotCurve(QString::fromLocal8Bit("收缩压"));
    m_lbpCurve = new QwtPlotCurve(QString::fromLocal8Bit("舒张压"));
    m_pulseCurve = new QwtPlotCurve(QString::fromLocal8Bit("脉搏"));
    m_grid = new QwtPlotGrid();

    m_hbpCurve->setPen(QColor(255, 80, 80), 2);
    m_lbpCurve->setPen(QColor(80, 80, 255), 2);
    m_pulseCurve->setPen(QColor(80, 200, 80), 2);

    m_hbpCurve->setData(m_hbpData);
    m_lbpCurve->setData(m_lbpData);
    m_pulseCurve->setData(m_pulseData);

    m_hbpCurve->attach(m_plot);
    m_lbpCurve->attach(m_plot);
    m_pulseCurve->attach(m_plot);
    m_grid->attach(m_plot);

    m_plot->setAxisTitle(QwtPlot::xBottom, QString::fromLocal8Bit("时间(s)"));
    m_plot->setAxisTitle(QwtPlot::yLeft, QString::fromLocal8Bit("数值"));
    m_plot->setAxisScale(QwtPlot::xBottom, 0, m_xWidth);
    m_plot->setAxisScale(QwtPlot::yLeft, 0, 200);
    m_plot->replot();
}

void BloodPressure::drawHistoryData(quint64 startTime,
                                     QVector<unsigned char> hbpHistory,
                                     QVector<unsigned char> lbpHistory,
                                     QVector<unsigned char> pulseHistory)
{
    m_hbpData->addBaseData(startTime, hbpHistory);
    m_lbpData->addBaseData(startTime, lbpHistory);
    m_pulseData->addBaseData(startTime, pulseHistory);
    m_plot->replot();
}

bool BloodPressure::serialPortInit()
{
    m_serial = new SerialTool();
    m_serial->m_serialport = new QSerialPort();
    connect(m_serial->m_serialport, SIGNAL(readyRead()), this, SLOT(receiveBPData()));
    connect(DataBridge::instance(), &DataBridge::bpDataReady, this, &BloodPressure::receiveBridgeBP);
    if (m_serial->serialOpen())
        return true;
    else
        return false;
}

bool BloodPressure::serialPortClose()
{
    if (m_serial)
    {
        m_serial->serialClose();
        return true;
    }
    return false;
}

void BloodPressure::receiveBPData()
{
    if (!m_serial || !m_serial->m_serialport)
        return;
    QByteArray message = m_serial->m_serialport->readAll();
    if (message.size() >= 3)
    {
        unsigned char hp = (unsigned char)message.at(0);
        unsigned char lp = (unsigned char)message.at(1);
        unsigned char pulse = (unsigned char)message.at(2);

        m_hbpData->updateCurveData(hp);
        m_lbpData->updateCurveData(lp);
        m_pulseData->updateCurveData(pulse);

        m_hbpLabel->setText(QString::number(hp));
        m_lbpLabel->setText(QString::number(lp));
        m_pulseLabel->setText(QString::number(pulse));

        m_plot->replot();
    }
}

void BloodPressure::receiveBridgeBP(const QByteArray &message)
{
    if (message.size() >= 3)
    {
        unsigned char hp = (unsigned char)message.at(0);
        unsigned char lp = (unsigned char)message.at(1);
        unsigned char pulse = (unsigned char)message.at(2);

        m_hbpData->updateCurveData(hp);
        m_lbpData->updateCurveData(lp);
        m_pulseData->updateCurveData(pulse);

        m_hbpLabel->setText(QString::number(hp));
        m_lbpLabel->setText(QString::number(lp));
        m_pulseLabel->setText(QString::number(pulse));

        m_plot->replot();
    }
}
