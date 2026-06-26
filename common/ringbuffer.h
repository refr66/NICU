#ifndef RINGBUFFER_H
#define RINGBUFFER_H

#include <atomic>
#include <vector>
#include <cstddef>
#include <cstdint>

/// 无锁 SPSC（单生产者/单消费者）环形缓冲区
/// 使用 2 的幂容量 + 位掩码取模，push/pop 均为 O(1)
template <typename T>
class RingBuffer
{
public:
    /// @param capacity 必须是 2 的幂（内部会向上取整）
    explicit RingBuffer(size_t capacity)
    {
        // 向上取整到 2 的幂
        m_capacity = 1;
        while (m_capacity < capacity)
            m_capacity <<= 1;
        m_mask = m_capacity - 1;
        m_buffer.resize(m_capacity);
        m_head.store(0, std::memory_order_relaxed);
        m_tail.store(0, std::memory_order_relaxed);
    }

    RingBuffer(const RingBuffer &) = delete;
    RingBuffer &operator=(const RingBuffer &) = delete;

    /// 生产者：尝试写入一个元素。缓冲区满时返回 false（背压）
    bool push(const T &item)
    {
        size_t head = m_head.load(std::memory_order_relaxed);
        size_t next = (head + 1) & m_mask;
        if (next == m_tail.load(std::memory_order_acquire))
            return false; // 满
        m_buffer[head] = item;
        m_head.store(next, std::memory_order_release);
        return true;
    }

    bool push(T &&item)
    {
        size_t head = m_head.load(std::memory_order_relaxed);
        size_t next = (head + 1) & m_mask;
        if (next == m_tail.load(std::memory_order_acquire))
            return false;
        m_buffer[head] = std::move(item);
        m_head.store(next, std::memory_order_release);
        return true;
    }

    /// 消费者：取出一个元素。缓冲区空时返回 false
    bool pop(T &out)
    {
        size_t tail = m_tail.load(std::memory_order_relaxed);
        if (tail == m_head.load(std::memory_order_acquire))
            return false; // 空
        out = std::move(m_buffer[tail]);
        m_tail.store((tail + 1) & m_mask, std::memory_order_release);
        return true;
    }

    /// 消费者：批量取出最多 maxCount 个元素，返回实际取出的数量
    size_t popN(T *out, size_t maxCount)
    {
        size_t tail = m_tail.load(std::memory_order_relaxed);
        size_t head = m_head.load(std::memory_order_acquire);
        size_t available = (head >= tail) ? (head - tail) : (m_capacity - tail + head);
        size_t count = (available < maxCount) ? available : maxCount;
        for (size_t i = 0; i < count; ++i)
        {
            out[i] = std::move(m_buffer[(tail + i) & m_mask]);
        }
        m_tail.store((tail + count) & m_mask, std::memory_order_release);
        return count;
    }

    /// 消费者：批量取出最多 maxCount 个元素到 vector（用于 QVector/QList 场景）
    size_t popToVector(std::vector<T> &dst, size_t maxCount)
    {
        dst.clear();
        size_t tail = m_tail.load(std::memory_order_relaxed);
        size_t head = m_head.load(std::memory_order_acquire);
        size_t available = (head >= tail) ? (head - tail) : (m_capacity - tail + head);
        size_t count = (available < maxCount) ? available : maxCount;
        dst.reserve(count);
        for (size_t i = 0; i < count; ++i)
        {
            dst.push_back(std::move(m_buffer[(tail + i) & m_mask]));
        }
        m_tail.store((tail + count) & m_mask, std::memory_order_release);
        return count;
    }

    size_t capacity() const { return m_capacity; }

    /// 返回可读元素数量（近似值，非原子快照）
    size_t available() const
    {
        size_t head = m_head.load(std::memory_order_acquire);
        size_t tail = m_tail.load(std::memory_order_acquire);
        return (head >= tail) ? (head - tail) : (m_capacity - tail + head);
    }

    bool empty() const { return available() == 0; }
    bool full() const { return available() == m_capacity - 1; }

    void reset()
    {
        m_head.store(0, std::memory_order_relaxed);
        m_tail.store(0, std::memory_order_relaxed);
    }

private:
    size_t m_capacity;
    size_t m_mask;
    std::vector<T> m_buffer;
    std::atomic<size_t> m_head; // 生产者写入位置
    std::atomic<size_t> m_tail; // 消费者读取位置
};

#endif // RINGBUFFER_H
