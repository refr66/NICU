#ifndef PLOTDATA_H
#define PLOTDATA_H

#include <qwt_series_data.h>
#include <QVector>
#include <QList>

class PlotData : public QwtSeriesData<QPointF>
{
public:
    PlotData();
    size_t size() const override;
    QPointF sample(size_t i) const override;
    QRectF boundingRect() const override;

    void setParam(int sampleRate, double xWidth);
    void addBaseData(quint64 startTime, QVector<unsigned char> basedata);
    bool updateCurveData(unsigned char recvdata);
    QwtInterval getXInterval();

private:
    QVector<QPointF> m_value;
    QRectF m_boundingRect;
    int m_maxCount;
    double m_xWidth;
    int m_sampleRate;
    quint64 m_intervalTime;
    quint64 m_intergrationTime;
    QList<unsigned char> m_listPendingValue;
};

#endif // PLOTDATA_H
