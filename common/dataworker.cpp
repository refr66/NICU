#include "common/dataworker.h"
#include <QDebug>
#include <tuple>

DataWorker *g_worker = nullptr;

DataWorker::DataWorker(size_t ringCapacity, int uiPushIntervalMs, QObject *parent)
    : QObject(parent)
    , m_flushTimer(nullptr)
    , m_ecgRing(ringCapacity)
    , m_bpRing(ringCapacity)
    , m_breathRing(ringCapacity)
    , m_emergencyFlag(false)
{
    // Timer 将在 start() 中创建（必须属于 worker 线程）
    Q_UNUSED(uiPushIntervalMs);
    m_uiPushInterval = uiPushIntervalMs;
}

DataWorker::~DataWorker()
{
    stop();
}

void DataWorker::start()
{
    // 将 this 移动到工作线程
    this->moveToThread(&m_thread);

    // 在工作线程创建定时器
    m_flushTimer = new QTimer();
    m_flushTimer->setInterval(m_uiPushInterval);
    m_flushTimer->moveToThread(&m_thread);
    connect(m_flushTimer, &QTimer::timeout, this, &DataWorker::flushToUI);
    m_flushTimer->start();

    m_thread.start();
}

void DataWorker::stop()
{
    if (m_flushTimer)
    {
        m_flushTimer->stop();
        delete m_flushTimer;
        m_flushTimer = nullptr;
    }
    m_thread.quit();
    m_thread.wait(2000);
}

// ---- 原始数据接收（在调用者线程执行，通常为 DataBridge emit 的线程） ----

void DataWorker::ingestRawECG(const QByteArray &data)
{
    // 解析：12 个逗号分隔的整数
    QList<QByteArray> parts = data.split(',');
    if (parts.size() < 12)
        return;

    QVector<int> values(12);
    for (int i = 0; i < 12; ++i)
        values[i] = parts[i].toInt();

    // 推入环形缓冲区（非阻塞；满时丢弃最旧数据由消费者控制）
    if (!m_ecgRing.push(std::move(values)))
    {
        // 背压：丢弃最旧一个采样点腾空间
        QVector<int> dummy(12);
        m_ecgRing.pop(dummy);
        m_ecgRing.push(std::move(values));
    }
}

void DataWorker::ingestRawBP(const QByteArray &data)
{
    if (data.size() < 3)
        return;

    int systolic  = static_cast<unsigned char>(data.at(0));
    int diastolic = static_cast<unsigned char>(data.at(1));
    int pulse     = static_cast<unsigned char>(data.at(2));

    auto tuple = std::make_tuple(systolic, diastolic, pulse);
    if (!m_bpRing.push(std::move(tuple)))
    {
        // 背压
        std::tuple<int, int, int> dummy;
        m_bpRing.pop(dummy);
        m_bpRing.push(std::move(tuple));
    }
}

void DataWorker::ingestRawBreath(const QByteArray &data)
{
    QList<QByteArray> parts = data.split(',');
    if (parts.size() < 2)
        return;

    float tv = parts[0].toFloat();
    float lv = parts[1].toFloat();

    auto tuple = std::make_tuple(tv, lv);
    if (!m_breathRing.push(std::move(tuple)))
    {
        std::tuple<float, float> dummy;
        m_breathRing.pop(dummy);
        m_breathRing.push(std::move(tuple));
    }
}

void DataWorker::ingestEmergency()
{
    m_emergencyFlag.store(true, std::memory_order_release);
}

// ---- 定时器回调：批量推送到 UI（在工作线程执行，但 emit 的目标槽在主线程） ----

void DataWorker::flushToUI()
{
    // ECG：每次最多推送 10 个采样点（避免单次推送过多阻塞 UI 事件循环）
    QVector<int> ecgSample(12);
    int ecgCount = 0;
    while (ecgCount < 10 && m_ecgRing.pop(ecgSample))
    {
        emit parsedECGReady(ecgSample);
        ++ecgCount;
    }

    // BP：每次推送 1 组
    std::tuple<int, int, int> bpTuple;
    if (m_bpRing.pop(bpTuple))
    {
        emit parsedBPReady(std::get<0>(bpTuple), std::get<1>(bpTuple), std::get<2>(bpTuple));
    }

    // 呼吸机：每次推送 1 组
    std::tuple<float, float> breathTuple;
    if (m_breathRing.pop(breathTuple))
    {
        emit parsedBreathReady(std::get<0>(breathTuple), std::get<1>(breathTuple));
    }

    // 紧急信号：一次性
    if (m_emergencyFlag.exchange(false, std::memory_order_acq_rel))
    {
        emit emergencyAlert();
    }
}
