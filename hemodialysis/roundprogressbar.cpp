#include "hemodialysis/roundprogressbar.h"
#include <QPropertyAnimation>
#include "qmath.h"

RoundProgressBar::RoundProgressBar(QWidget *parent)
    : QWidget(parent), m_value(0), m_min(0)
{
    m_startAngle = 90;
    m_max = 100;
    m_outBarWidth = 10;
    m_inBarWidth = 8;
    m_outColor = QColor(232, 241, 240);
    m_inColor = QColor(38, 155, 175);
    setValue(0);
}

RoundProgressBar::~RoundProgressBar()
{
}

void RoundProgressBar::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter painter(this);
    paintOutterBar(painter);
    paintInnerBar(painter);
    paintText(painter);
}

void RoundProgressBar::resizeEvent(QResizeEvent *event)
{
    Q_UNUSED(event);
    int minWidth = qMin(this->width(), this->height());
    m_squarePoint = m_outBarWidth / 2;
    m_squareSide = minWidth - m_outBarWidth;
}

void RoundProgressBar::setInColor(const QColor &c)
{
    m_inColor = c;
}

void RoundProgressBar::setOutColor(const QColor &c)
{
    m_outColor = c;
}

void RoundProgressBar::setValue(float value)
{
    QPropertyAnimation *pa = new QPropertyAnimation(this, "m_value");
    pa->setStartValue(m_value);
    pa->setEndValue(value);
    pa->setDuration(2000);
    pa->start();
}

void RoundProgressBar::paintOutterBar(QPainter &p)
{
    QPen pen;
    pen.setWidth(m_outBarWidth);
    pen.setColor(m_outColor);
    p.setPen(pen);
    QRectF rectangle(m_squarePoint, m_squarePoint, m_squareSide, m_squareSide);
    p.drawEllipse(rectangle);
}

void RoundProgressBar::paintInnerBar(QPainter &p)
{
    QPen pen;
    pen.setWidth(m_inBarWidth);
    pen.setColor(m_inColor);
    p.setPen(pen);
    QRectF rectangle(m_squarePoint, m_squarePoint, m_squareSide, m_squareSide);
    int startAngle = m_startAngle * 16;
    int spanAngle = (m_value - m_min) / (m_max - m_min) * 360 * 16 * (-1);
    p.drawArc(rectangle, startAngle, spanAngle);
}

void RoundProgressBar::paintText(QPainter &p)
{
    p.setFont(QFont(QString::fromLocal8Bit("微软雅黑"), 22, 75));
    p.setPen(m_inColor);
    p.drawText(m_squarePoint, m_squarePoint, m_squareSide, m_squareSide,
               Qt::AlignCenter, QString::number(m_value / m_max * 100, 'f', 0) + "%");
}

void RoundProgressBar::setMValue(float value)
{
    m_value = value;
    repaint();
}
