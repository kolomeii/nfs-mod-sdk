#include <NFSMODSDK/Game.MW05/Frontend/LanguageAbi.h>
#include <NFSMODSDK/Game.MW05/Race/RacePresentationAbi.h>
#include <NFSMODSDK/Game.MW05/Hud/HudWidgets.h>
#include <NFSMODSDK/Game.MW05/Frontend/FEngPackage.h>

#include <cstddef>
#include <NFSMODSDK/Game.MW05/Constants.h>
#include <NFSMODSDK/Game.MW05/Layouts.h>
#include <NFSMODSDK/Game.MW05/Addresses.h>

#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>

#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
namespace
{
bool HasVTable(void* pObject, std::uintptr_t nVTable)
{
    return GameMemory::IsReadable(pObject) && *reinterpret_cast<void**>(pObject) == reinterpret_cast<void*>(
               GameMemory::Rebase(nVTable));
}

void* ValidateInterface(
    void* pObject,
    std::uintptr_t nObjectVTable,
    std::uintptr_t nInterfaceVTable,
    std::size_t nObjectSize
)
{
    if (!GameMemory::IsReadable(pObject, nObjectSize) || !HasVTable(pObject, nObjectVTable))
    {
        return nullptr;
    }
    auto* pInterface = static_cast<std::uint8_t*>(pObject) + MW05::layout::HudInterface;
    return HasVTable(pInterface, nInterfaceVTable) ? pInterface : nullptr;
}

template <typename... TArgs>
bool CallInterfaceSlot(void* pInterface, std::size_t nSlot, TArgs... args)
{
    if (!pInterface)
    {
        return false;
    }
    using TFunction = void(NFSMOD_THISCALL*)(void*, TArgs...);
    const auto function = GameMemory::GetVirtualFunction<TFunction>(pInterface, nSlot);
    if (!function || !GameMemory::IsExecutableAddress(reinterpret_cast<void*>(function)))
    {
        return false;
    }
    function(pInterface, args...);
    return true;
}
} // namespace

CHudGenericMessage::CHudGenericMessage(native::HudGenericMessage* pNativeWidget) :
    m_pNativeWidget(pNativeWidget)
{
}

bool CHudGenericMessage::IsValid() const
{
    return GetInterface() != nullptr;
}

bool CHudGenericMessage::Request(const char* szText, int nPriority, std::uint32_t nColor) const
{
    if (!szText || !*szText)
    {
        return false;
    }
    void* pInterface = GetInterface();
    if (!pInterface)
    {
        return false;
    }
    auto** pTable = *reinterpret_cast<void***>(pInterface);
    if (!GameMemory::IsReadable(pTable + 1) || pTable[1] != reinterpret_cast<void*>(GameMemory::Rebase(
            MW05::address::function::GenericMessageRequest
        )))
    {
        return false;
    }
    // 568033h compares argument 6 against the current signed priority at
    // interface+14h. Rejection returns AL=0; acceptance returns AL=1, ret 18h.
    using TRequest = bool(NFSMOD_THISCALL*)(void*, const char*, bool, std::uint32_t, std::uint32_t, std::uint32_t, int);
    return reinterpret_cast<TRequest>(pTable[1])(
        pInterface,
        szText,
        false,
        MW05::hud::GenericMessageIcon,
        0u,
        nColor,
        nPriority
    );
}

bool CHudGenericMessage::RequestPoliceRaceDefeat() const
{
    return RequestLocalized(
        "TARGETS ESCAPED. RACE LOST.",
        L"Вы упустили цели. Заезд проигран.",
        std::numeric_limits<int>::max()
    );
}

bool CHudGenericMessage::RequestLocalized(const char* english, const wchar_t* russian, int priority) const
{
    // Same language/character-map contract as the Police Career menu.
    constexpr std::uintptr_t activeLanguage = MW05::address::global::ActiveLanguage;
    constexpr std::uintptr_t characterMap = MW05::address::global::ActiveCharacterMap;
    constexpr std::uintptr_t encodeText = MW05::address::function::EncodeFrontendText;
    // A terminal outcome supersedes the preceding racer-knockout notice.
    // The native widget owns the priority/timer reset after displaying it.
    const auto* language = reinterpret_cast<const std::uint32_t*>(GameMemory::Rebase(activeLanguage));
    const auto* map = reinterpret_cast<void* const*>(GameMemory::Rebase(characterMap));
    const auto* code = reinterpret_cast<const void*>(GameMemory::Rebase(encodeText));

    if (!GameMemory::IsReadable(language, sizeof(*language)) || *language != MW05::frontend_language::Russian || !
        GameMemory::IsReadable(map, sizeof(*map)) || !
        GameMemory::IsReadable(*map, MW05::layout::FrontendCharacterMapSize) || !GameMemory::IsExecutableAddress(code)
        || !GameMemory::IsReadable(code, sizeof(MW05::abi::Language::EncodeFrontendTextSignature)) || std::memcmp(
            code,
            MW05::abi::Language::EncodeFrontendTextSignature,
            sizeof(MW05::abi::Language::EncodeFrontendTextSignature)
        ) != 0)
    {
        return Request(english, priority);
    }

    using TEncode = bool(NFSMOD_CDECL*)(char*, int, const wchar_t*);
    static constexpr std::size_t kTextCapacity = 256;
    char text[kTextCapacity]{};
    const auto encode = reinterpret_cast<TEncode>(GameMemory::Rebase(encodeText));
    return encode(text, sizeof(text) - MW05::frontend_language::TerminatorReserve, russian)
               ? Request(text, priority)
               : Request(english, priority);
}

CFEText CHudGenericMessage::GetPersistentTextAnchor() const
{
    if (!IsValid() || !GameMemory::IsReadable(m_pNativeWidget, MW05::layout::GenericMessageSecondLine + sizeof(void*)))
    {
        return CFEText();
    }
    return CFEText(MW05::GetField<native::FEText*>(m_pNativeWidget, MW05::layout::GenericMessageSecondLine));
}

void CHudGenericMessage::HideText() const
{
    if (!IsValid() || !GameMemory::IsReadable(m_pNativeWidget, MW05::layout::GenericMessageExtent))
    {
        return;
    }
    CFEText(MW05::GetField<native::FEText*>(m_pNativeWidget, MW05::layout::GenericMessageFirstLine)).SetVisible(false);
    GetPersistentTextAnchor().SetVisible(false);
}

void* CHudGenericMessage::GetInterface() const
{
    return ValidateInterface(
        m_pNativeWidget,
        MW05::address::vtable::GenericMessage,
        MW05::address::vtable::GenericMessageInterface,
        MW05::layout::HudInterface + sizeof(void*)
    );
}

CHudPursuitBoard::CHudPursuitBoard(native::HudPursuitBoard* pNativeWidget) :
    m_pNativeWidget(pNativeWidget)
{
}

bool CHudPursuitBoard::IsValid() const
{
    return GetInterface() != nullptr;
}

native::HudPursuitBoard* CHudPursuitBoard::GetNativeObject() const
{
    return IsValid() ? m_pNativeWidget : nullptr;
}

bool CHudPursuitBoard::SetVisible(bool bVisible) const
{
    return CallInterfaceSlot(GetInterface(), MW05::slot::PursuitBoardVisible, bVisible);
}

bool CHudPursuitBoard::SetSecondaryVisible(bool bVisible) const
{
    return CallInterfaceSlot(GetInterface(), MW05::slot::PursuitBoardSecondaryVisible, bVisible);
}

bool CHudPursuitBoard::SetAuxiliaryProgress(float fProgress) const
{
    return std::isfinite(fProgress) && CallInterfaceSlot(
               GetInterface(),
               MW05::slot::PursuitBoardAuxiliaryProgress,
               fProgress
           );
}

bool CHudPursuitBoard::SetArrestEvadeProgress(float fProgress, bool bBusted) const
{
    return std::isfinite(fProgress) && CallInterfaceSlot(
               GetInterface(),
               MW05::slot::PursuitBoardArrestProgress,
               fProgress,
               bBusted
           );
}

bool CHudPursuitBoard::SetBackupSeconds(float fSeconds) const
{
    return std::isfinite(fSeconds) && CallInterfaceSlot(
               GetInterface(),
               MW05::slot::PursuitBoardBackupSeconds,
               fSeconds
           );
}

bool CHudPursuitBoard::SetTargetInSight(bool bInSight) const
{
    return CallInterfaceSlot(GetInterface(), MW05::slot::PursuitBoardTargetInSight, bInSight);
}

bool CHudPursuitBoard::SetElapsedSeconds(float fSeconds) const
{
    return std::isfinite(fSeconds) && CallInterfaceSlot(
               GetInterface(),
               MW05::slot::PursuitBoardElapsedSeconds,
               fSeconds
           );
}

bool CHudPursuitBoard::SetGaugeCurrent(float fValue) const
{
    return std::isfinite(fValue) && CallInterfaceSlot(GetInterface(), MW05::slot::PursuitBoardGaugeCurrent, fValue);
}

bool CHudPursuitBoard::SetGaugeMaximum(float fValue) const
{
    return std::isfinite(fValue) && CallInterfaceSlot(GetInterface(), MW05::slot::PursuitBoardGaugeMaximum, fValue);
}

bool CHudPursuitBoard::SetUnitCount(int nCount) const
{
    return CallInterfaceSlot(GetInterface(), MW05::slot::PursuitBoardUnitCount, nCount);
}

bool CHudPursuitBoard::SetTakedownCount(
    int nCount,
    std::uint32_t nVehicleClassHash,
    int nScoreMultiplier,
    int nReserved
) const
{
    return CallInterfaceSlot(
        GetInterface(),
        MW05::slot::PursuitBoardTakedownCount,
        nCount,
        nVehicleClassHash,
        nScoreMultiplier,
        nReserved
    );
}

bool CHudPursuitBoard::SetInfractionCount(int nCount) const
{
    return CallInterfaceSlot(GetInterface(), MW05::slot::PursuitBoardInfractionCount, nCount);
}

bool CHudPursuitBoard::SetScore(std::uint32_t nScore) const
{
    return CallInterfaceSlot(GetInterface(), MW05::slot::PursuitBoardScore, nScore);
}

bool CHudPursuitBoard::SetSpecialUnitPresent(bool bPresent) const
{
    return CallInterfaceSlot(GetInterface(), MW05::slot::PursuitBoardSpecialUnitPresent, bPresent);
}

bool CHudPursuitBoard::SetBounty(std::uint32_t nBounty) const
{
    return CallInterfaceSlot(GetInterface(), MW05::slot::PursuitBoardBounty, nBounty);
}

bool CHudPursuitBoard::SetMilestones(const PursuitMilestoneDisplay& display) const
{
    // Existing HUD_SingleRace.fng subtree under the pursuit timer/bounty.
    // Native dispatcher updates it before the police model is applied.
    const CFEngPackage package("HUD_SingleRace.fng");
    constexpr std::uint32_t root = MW05::abi::MilestoneHud::Root;
    if (!display.visible)
    {
        return package.SetObjectVisible(root, false);
    }
    if (!IsValid())
    {
        return false;
    }
    // INIT chains to HIDE on these native groups. Showing the object flag
    // alone leaves their animation's alpha at zero. Do not restart an already
    // selected animation each frame (the last argument must remain false).
    package.AnimateObject(MW05::abi::MilestoneHud::Header, MW05::abi::MilestoneHud::ShowRowsAnimation, false);
    package.AnimateObject(MW05::abi::MilestoneHud::Icons, MW05::abi::MilestoneHud::ShowRowsAnimation, false);
    package.AnimateObject(
        MW05::abi::MilestoneHud::ProgressGroup,
        MW05::abi::MilestoneHud::ShowProgressAnimation,
        false
    );
    package.AnimateObject(
        MW05::abi::MilestoneHud::ProgressBacking,
        MW05::abi::MilestoneHud::ShowProgressAnimation,
        false
    ); // Amber progress backing.
    package.SetObjectVisible(root, true);
    package.SetObjectVisible(MW05::abi::MilestoneHud::Header, true);        // Header/count row.
    package.SetObjectVisible(MW05::abi::MilestoneHud::Icons, true);         // Icons/progress row.
    package.SetObjectVisible(MW05::abi::MilestoneHud::ProgressGroup, true); // Progress text group.
    package.SetLiteralTextNode(MW05::abi::MilestoneHud::CompletedText, display.completed);
    package.SetLiteralTextNode(MW05::abi::MilestoneHud::ProgressText, display.progress);
    package.FitTextWidth(MW05::abi::MilestoneHud::CompletedText, 40.0f, 0.7f);
    package.FitTextWidth(MW05::abi::MilestoneHud::ProgressText, 225.0f, 0.7f);
    for (unsigned i = 0; i < display.icons.size(); ++i)
    {
        const auto icon = MW05::abi::MilestoneHud::FirstIcon + i;
        package.SetObjectVisible(icon, display.icons[i] != 0u);
        // A completed assignment remains completed when replayed. Restore both
        // states each frame because these FEng slots are reused across pursuits.
        package.SetObjectVisible(
            MW05::abi::MilestoneHud::FirstIconMarker + i,
            i == 0u && display.icons[i] != 0u && !display.iconCompleted[i]
        );
        if (display.icons[i])
        {
            package.SetTextureNode(icon, display.icons[i]);
            // Native milestone tick 59FB23..59FB74 uses alpha 1.0 / 0.25
            // (255 / 63) for incomplete / completed icons.
            package.SetObjectColor(
                icon,
                display.iconCompleted[i]
                    ? MW05::abi::MilestoneHud::CompletedColor
                    : MW05::abi::MilestoneHud::ActiveColor
            );
        }
    }
    return true;
}

bool CHudPursuitBoard::SetModel(
    bool bVisible,
    float fArrestProgress,
    bool bBusted,
    float fBackupSeconds,
    int nUnitCount
) const
{
    void* pInterface = GetInterface();
    if (!pInterface)
    {
        return false;
    }

    using TSetVisible = void(NFSMOD_THISCALL*)(void*, bool);
    using TSetArrestProgress = void(NFSMOD_THISCALL*)(void*, float, bool);
    using TSetUnitCount = void(NFSMOD_THISCALL*)(void*, int);
    using TSetBackupSeconds = void(NFSMOD_THISCALL*)(void*, float);
    const auto setVisible = GameMemory::GetVirtualFunction<TSetVisible>(pInterface, MW05::slot::PursuitBoardVisible);
    const auto setArrestProgress = GameMemory::GetVirtualFunction<TSetArrestProgress>(
        pInterface,
        MW05::slot::PursuitBoardArrestProgress
    );
    const auto setUnitCount = GameMemory::GetVirtualFunction<TSetUnitCount>(pInterface, MW05::slot::PursuitBoardUnitCount);
    const auto setBackupSeconds = GameMemory::GetVirtualFunction<TSetBackupSeconds>(
        pInterface,
        MW05::slot::PursuitBoardBackupSeconds
    );
    if (setVisible != reinterpret_cast<TSetVisible>(GameMemory::Rebase(MW05::address::function::SetPursuitBoardVisible))
        || setArrestProgress != reinterpret_cast<TSetArrestProgress>(
            GameMemory::Rebase(MW05::address::function::SetPursuitBoardArrestProgress)) || setBackupSeconds !=
        reinterpret_cast<TSetBackupSeconds>(GameMemory::Rebase(MW05::address::function::SetPursuitBoardBackupSeconds))
        || setUnitCount != reinterpret_cast<TSetUnitCount>(GameMemory::Rebase(
            MW05::address::function::SetPursuitBoardUnitCount
        )))
    {
        return false;
    }

    // Negative values drive evade progress; values below -1 are the native
    // inactive sentinel. Preserve both instead of turning escape into zero.
    if (!std::isfinite(fArrestProgress))
    {
        fArrestProgress = 0.0f;
    }
    else if (fArrestProgress > 1.0f)
    {
        fArrestProgress = 1.0f;
    }
    if (nUnitCount < 0)
    {
        nUnitCount = 0;
    }
    if (!std::isfinite(fBackupSeconds) || fBackupSeconds < 0.0f)
    {
        fBackupSeconds = 0.0f;
    }

    setVisible(pInterface, bVisible);
    setArrestProgress(pInterface, fArrestProgress, bBusted);
    setBackupSeconds(pInterface, fBackupSeconds);
    setUnitCount(pInterface, nUnitCount);
    return true;
}

void* CHudPursuitBoard::GetInterface() const
{
    return ValidateInterface(
        m_pNativeWidget,
        MW05::address::vtable::HudPursuitBoard,
        MW05::address::vtable::HudPursuitBoardInterface,
        MW05::layout::HudPursuitBoardSize
    );
}

CHudBustedMeter::CHudBustedMeter(native::HudBustedMeter* pNativeWidget) :
    m_pNativeWidget(pNativeWidget)
{
}

bool CHudBustedMeter::IsValid() const
{
    return GetInterface() != nullptr;
}

bool CHudBustedMeter::SetVisible(bool bVisible) const
{
    return CallInterfaceSlot(GetInterface(), MW05::slot::BustedMeterVisible, bVisible);
}

bool CHudBustedMeter::SetReady(bool bReady) const
{
    return CallInterfaceSlot(GetInterface(), MW05::slot::BustedMeterReady, bReady);
}

bool CHudBustedMeter::SetProgress(float fProgress) const
{
    return std::isfinite(fProgress) && CallInterfaceSlot(GetInterface(), MW05::slot::BustedMeterProgress, fProgress);
}

bool CHudBustedMeter::SetBusted(bool bBusted) const
{
    return CallInterfaceSlot(GetInterface(), MW05::slot::BustedMeterBusted, bBusted);
}

void CHudBustedMeter::HideAndReset() const
{
    if (!IsValid())
    {
        return;
    }
    MW05::GetField<std::uint8_t>(m_pNativeWidget, MW05::layout::HudBustedMeterVisible) = 0;
    MW05::GetField<std::uint32_t>(m_pNativeWidget, MW05::layout::HudBustedMeterProgress) = 0;
    MW05::GetField<std::uint8_t>(m_pNativeWidget, MW05::layout::HudBustedMeterReady) = 0;
    MW05::GetField<std::uint8_t>(m_pNativeWidget, MW05::layout::HudBustedMeterBusted) = 0;
    MW05::GetField<std::uint8_t>(m_pNativeWidget, MW05::layout::HudBustedMeterPreviousBusted) = 0;
}

void* CHudBustedMeter::GetInterface() const
{
    return ValidateInterface(
        m_pNativeWidget,
        MW05::address::vtable::BustedMeter,
        MW05::address::vtable::BustedMeterInterface,
        MW05::layout::HudBustedMeterSize
    );
}

CHudGetAwayMeter::CHudGetAwayMeter(native::HudGetAwayMeter* pNativeWidget) :
    m_pNativeWidget(pNativeWidget)
{
}

bool CHudGetAwayMeter::IsValid() const
{
    return GetInterface() != nullptr;
}

bool CHudGetAwayMeter::SetVisible(bool bVisible) const
{
    return CallInterfaceSlot(GetInterface(), MW05::slot::GetAwayMeterVisible, static_cast<std::uint32_t>(bVisible));
}

void CHudGetAwayMeter::Hide() const
{
    if (IsValid())
    {
        MW05::GetField<std::uint8_t>(m_pNativeWidget, MW05::layout::HudGetAwayMeterVisible) = 0;
    }
}

void* CHudGetAwayMeter::GetInterface() const
{
    return ValidateInterface(
        m_pNativeWidget,
        MW05::address::vtable::GetAwayMeter,
        MW05::address::vtable::GetAwayMeterInterface,
        MW05::layout::HudGetAwayMeterSize
    );
}

bool CHudHeatMeter::SetPursuitHeat(float fHeat) const
{
    if (!std::isfinite(fHeat) || fHeat < 0.0f)
    {
        return false;
    }
    // Constructor 0x59CEC0; array assignment 0x5A6A45. Both inputs must
    // be published: primary +0x3C overrides the ordinary +0x40 heat.
    void* pInterface = ValidateInterface(
        m_object,
        MW05::address::vtable::HudHeatMeter,
        MW05::address::vtable::HudHeatMeterInterface,
        MW05::layout::HudHeatMeterSize
    );
    using TSetHeat = void(NFSMOD_THISCALL*)(void*, float);
    if (!pInterface || GameMemory::GetVirtualFunction<TSetHeat>(pInterface, MW05::slot::HudHeatMeterSetHeat) !=
        reinterpret_cast<TSetHeat>(GameMemory::Rebase(MW05::address::function::HudHeatMeterSetHeat)) ||
        GameMemory::GetVirtualFunction<TSetHeat>(pInterface, MW05::slot::HudHeatMeterSetOverride) != reinterpret_cast<
            TSetHeat>(GameMemory::Rebase(MW05::address::function::HudHeatMeterSetOverride)))
    {
        return false;
    }
    return CallInterfaceSlot(pInterface, MW05::slot::HudHeatMeterSetHeat, fHeat) && CallInterfaceSlot(
               pInterface,
               MW05::slot::HudHeatMeterSetOverride,
               0.0f
           );
}

CHudWidgetArray::CHudWidgetArray(native::HudWidgetArray* pNativeHud) :
    m_pNativeHud(pNativeHud)
{
}

bool CHudWidgetArray::IsValid() const
{
    return GameMemory::IsReadable(m_pNativeHud, MW05::layout::HudWidgetPointerExtent) && HasVTable(
               m_pNativeHud,
               MW05::address::vtable::HudWidgetArray
           );
}

bool CHudWidgetArray::IsPresentationEnabled() const
{
    // HUD::Update 58CA50..58CA67 stores the native camera/context mask here.
    // A zero mask suppresses the stock HUD, including during rear view.
    return IsValid() && GameMemory::IsReadable(m_pNativeHud, MW05::layout::HudPresentationExtent) && (
               MW05::GetField<std::uint32_t>(m_pNativeHud, MW05::layout::HudCameraMask) | MW05::GetField<std::uint32_t>(
                   m_pNativeHud,
                   MW05::layout::HudContextMask
               )) != 0u;
}

native::HudWidgetArray* CHudWidgetArray::GetNativeObject() const
{
    return IsValid() ? m_pNativeHud : nullptr;
}

CHudGenericMessage CHudWidgetArray::GetGenericMessage() const
{
    return CHudGenericMessage(static_cast<native::HudGenericMessage*>(GetWidget(MW05::layout::HudGenericMessage)));
}

CHudPursuitBoard CHudWidgetArray::GetPursuitBoard() const
{
    return CHudPursuitBoard(static_cast<native::HudPursuitBoard*>(GetWidget(MW05::layout::HudPursuitBoard)));
}

bool CHudWidgetArray::SetPursuitHeat(float heat) const
{
    return CHudHeatMeter(static_cast<native::HudHeatMeter*>(GetWidget(MW05::layout::HudHeatMeter))).
    SetPursuitHeat(heat);
}

CHudBustedMeter CHudWidgetArray::GetBustedMeter() const
{
    return CHudBustedMeter(static_cast<native::HudBustedMeter*>(GetWidget(MW05::layout::HudBustedMeter)));
}

CHudGetAwayMeter CHudWidgetArray::GetGetAwayMeter() const
{
    return CHudGetAwayMeter(static_cast<native::HudGetAwayMeter*>(GetWidget(MW05::layout::HudGetAwayMeter)));
}

void* CHudWidgetArray::GetWidget(std::size_t nOffset) const
{
    if (!IsValid() || nOffset + sizeof(void*) > MW05::layout::HudWidgetPointerExtent)
    {
        return nullptr;
    }
    void* pWidget = MW05::GetField<void*>(m_pNativeHud, nOffset);
    return GameMemory::IsReadable(pWidget) ? pWidget : nullptr;
}
} // namespace NFSMODSDK::MW05
