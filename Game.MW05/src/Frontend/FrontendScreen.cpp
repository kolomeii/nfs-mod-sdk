#include <NFSMODSDK/Game.MW05/Frontend/FrontendScreen.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
const char* FrontendScreen::GetPackageName() const
{
    return GameMemory::IsReadable(m_object, MW05::layout::FrontendScreenPackageName + sizeof(void*))
               ? MW05::GetField<const char*>(m_object, MW05::layout::FrontendScreenPackageName)
               : nullptr;
}
} // namespace NFSMODSDK::MW05
