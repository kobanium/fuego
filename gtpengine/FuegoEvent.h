#ifndef FUEGO_EVENT_H
#define FUEGO_EVENT_H

#include <condition_variable>
#include <mutex>

// Single-consumer event for the worker threads' request/reply protocol.
class FuegoEvent
{
public:
    void notify()
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        m_pending = true;
        m_ready.notify_one();
    }

    void wait()
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_ready.wait(lock, [&] { return m_pending; });
        m_pending = false;
    }

private:
    std::mutex m_mutex;
    std::condition_variable m_ready;
    bool m_pending = false;
};

#endif
