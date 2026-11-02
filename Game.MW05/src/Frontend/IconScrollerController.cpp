#include <NFSMODSDK/Game.MW05/Frontend/IconScrollerController.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
IconScrollerController IconScrollerController::CreateFromScreen(native::IconScroller* screen)
{
    return IconScrollerController(
        screen
            ? reinterpret_cast<native::IconScrollerController*>(
                reinterpret_cast<std::uint8_t*>(screen) + MW05::layout::IconScrollerController)
            : nullptr
    );
}

native::IconScroller* IconScrollerController::GetScreen() const
{
    return m_object
               ? reinterpret_cast<native::IconScroller*>(
                   reinterpret_cast<std::uint8_t*>(m_object) - MW05::layout::IconScrollerController)
               : nullptr;
}

bool IconScrollerController::ReadCurrentIndex(std::uint32_t& index) const
{
    using Get = std::uint32_t(NFSMOD_THISCALL*)(native::IconScrollerController*);
    const auto get = GameMemory::GetRebasedFunction<Get>(MW05::address::function::IconScrollerGetCurrentOptionIndex);
    if (!GameMemory::IsReadable(m_object) || !GameMemory::IsExecutableAddress(reinterpret_cast<const void*>(get)))
    {
        return false;
    }
    index = get(m_object);
    return true;
}
} // namespace NFSMODSDK::MW05
