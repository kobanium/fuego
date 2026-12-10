#ifndef FUEGO_BARRIER_H
#define FUEGO_BARRIER_H

#include <condition_variable>
#include <cstddef>
#include <mutex>

// Reusable rendezvous for a fixed number of threads (C++17).
class FuegoBarrier
{
public:
    explicit FuegoBarrier(std::size_t count)
        : m_count(count), m_remaining(count) {}

    void wait()
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        const auto generation = m_generation;
        if (--m_remaining == 0)
        {
            m_remaining = m_count;
            ++m_generation;
            m_ready.notify_all();
        }
        else
            m_ready.wait(lock, [&] { return m_generation != generation; });
    }

private:
    const std::size_t m_count;
    std::size_t m_remaining;
    std::size_t m_generation = 0;
    std::mutex m_mutex;
    std::condition_variable m_ready;
};

#endif
