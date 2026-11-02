#include <NFSMODSDK/Core/Diagnostics.h>

#include <atomic>

namespace NFSMODSDK
{
namespace
{
std::atomic<LogSink> g_logSink{nullptr};
std::atomic<const MemoryQueryObserver*> g_memoryQueryObserver{nullptr};
} // namespace

void SetLogSink(LogSink sink) noexcept
{
    g_logSink.store(sink, std::memory_order_release);
}

void LogMessage(LogLevel level, const char* format, ...)
{
    const auto sink = g_logSink.load(std::memory_order_acquire);
    if (sink)
    {
        std::va_list args;
        va_start(args, format);
        sink(level, format, args);
        va_end(args);
    }
}

void SetMemoryQueryObserver(const MemoryQueryObserver* observer) noexcept
{
    g_memoryQueryObserver.store(observer, std::memory_order_release);
}

ScopedMemoryQuery::ScopedMemoryQuery(MemoryQueryKind kind) noexcept
    : m_observer(g_memoryQueryObserver.load(std::memory_order_acquire)), m_kind(kind)
{
    if (m_observer)
    {
        m_token = m_observer->begin();
    }
}

ScopedMemoryQuery::~ScopedMemoryQuery()
{
    if (m_observer)
    {
        m_observer->end(m_kind, m_token);
    }
}
} // namespace NFSMODSDK
