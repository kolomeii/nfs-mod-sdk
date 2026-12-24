#include <NFSMODSDK/Game.UC08/exe_versions/ExecutableDispatch.h>
#include <NFSMODSDK/Game.UC08/Frontend/Language.h>
#include <NFSMODSDK/Game.UC08/Layouts.h>
#include <NFSMODSDK/Game.UC08/NativeMemory.h>
#include <cstring>

bool NFSMODSDK::UC08::EncodeMenuLabel(const wchar_t* text, char* output, std::size_t capacity)
{
    const auto table = GetExecutableBindings().languageTable;
    if (!table || !text || !output || !capacity)
    {
        return false;
    }
    using namespace NFSMODSDK::UC08;
    const auto* tablePointer = reinterpret_cast<void***>(Rebase(table));
    if (!IsReadable(tablePointer, sizeof(*tablePointer)) ||
        !IsReadable(*tablePointer, (layout::LanguageContainerIndex + 1) * sizeof(void*)))
    {
        return false;
    }
    auto* container = (*tablePointer)[layout::LanguageContainerIndex];
    if (!IsReadable(container, layout::LanguageCharacterMap + sizeof(void*)))
    {
        return false;
    }
    const auto* mapField = Field<const unsigned char*>(container, layout::LanguageCharacterMap);
    const auto* map = ReadMemory<const unsigned char*>(mapField);
    if (!IsReadable(map, layout::CharacterMapHeader + layout::CharacterMapCount * sizeof(std::uint16_t)))
    {
        return false;
    }
    std::size_t position = 0;
    for (; *text; ++text)
    {
        if (position + 1 >= capacity)
        {
            return false;
        }
        if (*text < 128)
        {
            output[position++] = static_cast<char>(*text);
            continue;
        }
        unsigned code = 128;
        for (; code < layout::CharacterMapCount; ++code)
        {
            std::uint16_t unicode = 0;
            std::memcpy(&unicode, map + layout::CharacterMapHeader + code * sizeof(std::uint16_t), sizeof(unicode));
            if (unicode == static_cast<std::uint16_t>(*text))
            {
                break;
            }
        }
        if (code == layout::CharacterMapCount)
        {
            return false;
        }
        output[position++] = static_cast<char>(code);
    }
    output[position] = 0;
    return true;
}
