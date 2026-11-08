#pragma once

#include <cstdarg>
#include <cstdint>

namespace NFSMODSDK
{
// The SDK has no logger or profiler of its own: a mod connects them here during startup.
// Without a sink messages are dropped; without an observer queries are not measured.
enum class LogLevel
{
    Always,
    Error
};

using LogSink = void (*)(LogLevel level, const char* format, std::va_list args);
void SetLogSink(LogSink sink) noexcept;
void LogMessage(LogLevel level, const char* format, ...);

enum class MemoryQueryKind
{
    Region,
    Pages
};

// Measures one OS memory query. begin returns a token that end receives; 0 means not measured.
struct MemoryQueryObserver
{
    std::int64_t (*begin)() noexcept;
    void (*end)(MemoryQueryKind kind, std::int64_t token) noexcept;
};

void SetMemoryQueryObserver(const MemoryQueryObserver* observer) noexcept;

class ScopedMemoryQuery final
{
public:
    explicit ScopedMemoryQuery(MemoryQueryKind kind) noexcept;
    ~ScopedMemoryQuery();
    ScopedMemoryQuery(const ScopedMemoryQuery&) = delete;
    ScopedMemoryQuery& operator=(const ScopedMemoryQuery&) = delete;

private:
    const MemoryQueryObserver* m_observer;
    MemoryQueryKind m_kind;
    std::int64_t m_token = 0;
};
} // namespace NFSMODSDK
