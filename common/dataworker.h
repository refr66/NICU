#ifndef DATAWORKER_H
#define DATAWORKER_H

#include <QObject>
#include <tuple>
#include <QThread>
#include <QByteArray>
#include <QVector>
#include <QTimer>
#include "common/ringbuffer.h"

/// 数据工作线程 — 接收原始数据、解析、入环缓冲、定时推送到 UI
/// 在独立 QThread 中运行，与 UI 线程通过 QueuedConnection 解耦
class DataWorker : public QObject
{
    Q_OBJECT

public:
    /// @param ringCapacity RingBuffer 容量 (2的幂), 默认 65536
    /// @param uiPushIntervalMs 向 UI 推送已解析数据的间隔 (ms), 默认 16 (~60fps)
    explicit DataWorker(size_t ringCapacity = 65536, int uiPushIntervalMs = 16,
                        QObject *parent = nullptr);
    ~DataWorker();

    /// 启动工作线程，返回后 worker 在独立线程运行
    void start();
    /// 停止工作线程
    void stop();

public slots:
    // ---- 原始数据入口（由 DataBridge 跨线程调用） ----

    /// ECG: 12 通道逗号分隔 "17,19,20,-7,..."
    void ingestRawECG(const QByteArray &data);

    /// BP: 3 字节 [收缩压, 舒张压, 脉搏]
    void ingestRawBP(const QByteArray &data);

    /// 呼吸机: "140.0,20.0" → 潮气量,漏气量
    void ingestRawBreath(const QByteArray &data);

    /// 紧急信号
    void ingestEmergency();

signals:
    // ---- 已解析数据 → UI 线程（QueuedConnection） ----

    /// ECG: 12 个 int 的数组，每次推送一个采样点
    void parsedECGReady(const QVector<int> &channelValues);

    /// BP: [收缩压, 舒张压, 脉搏]
    void parsedBPReady(int systolic, int diastolic, int pulse);

    /// 呼吸机: [潮气量, 漏气量]
    void parsedBreathReady(float tidalVolume, float leakVolume);

    /// 紧急信号
    void emergencyAlert();

private slots:
    /// 定时器回调 — 从 RingBuffer 批量取出数据推送到 UI
    void flushToUI();

private:
    QThread m_thread;
    QTimer *m_flushTimer;
    int m_uiPushInterval;

    // 环形缓冲区
    RingBuffer<QVector<int>> m_ecgRing;
    RingBuffer<std::tuple<int, int, int>> m_bpRing;   // systolic, diastolic, pulse
    RingBuffer<std::tuple<float, float>> m_breathRing; // tidalVolume, leakVolume
    std::atomic<bool> m_emergencyFlag;
};

// 全局 DataWorker 指针 — 由 main.cpp 设置，模块通过此指针连接信号
extern DataWorker *g_worker;

#endif // DATAWORKER_H
