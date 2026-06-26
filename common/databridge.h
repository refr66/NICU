#ifndef DATABRIDGE_H
#define DATABRIDGE_H

#include <QObject>
#include <QByteArray>

/// 进程内数据桥 — 替代串口，使各模块无需硬件即可互通
class DataBridge : public QObject
{
    Q_OBJECT
public:
    static DataBridge *instance();

signals:
    /// 心电图数据：12 通道逗号分隔 "17,19,20,..."
    void ecgDataReady(const QByteArray &data);
    /// 血压数据：3 字节 [收缩压, 舒张压, 脉搏]
    void bpDataReady(const QByteArray &data);
    /// 呼吸机数据：2 浮点逗号分隔 "140.0,20.0"
    void breathDataReady(const QByteArray &data);
    /// 紧急信号
    void emergencyReceived();

private:
    explicit DataBridge(QObject *parent = nullptr);
    static DataBridge *s_instance;
};

#endif // DATABRIDGE_H
