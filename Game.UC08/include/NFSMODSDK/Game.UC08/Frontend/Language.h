#pragma once
#include <cstddef>
#include <cstdio>
namespace NFSMODSDK::UC08
{
// Native font-map access; no original localization class name is asserted.
bool EncodeMenuLabel(const wchar_t* text, char* output, std::size_t capacity);

template <std::size_t Size>
void EncodeMenuLabelOrFallback(const wchar_t* text, const char* fallback, char (&output)[Size])
{
    if (!EncodeMenuLabel(text, output, Size))
    {
        std::snprintf(output, Size, "%s", fallback);
    }
}
} // namespace NFSMODSDK::UC08
