#ifndef HEARTDATA_H
#define HEARTDATA_H

#include <QString>
#include <QJsonArray>

class HeartData
{
public:
    HeartData();
    HeartData(HeartData const &tmp);

    void setChannelName(QString name);
    void setDataArr(QJsonArray dataArr);
    QString getChannelName() const;
    QJsonArray getDataArr() const;
    void addData(int data);

private:
    QString m_channelName;
    QJsonArray m_dataArr;
};

#endif // HEARTDATA_H
