#include <NFSMODSDK/Game.UC08/Input/GameDevice.h>
#include <NFSMODSDK/Game.UC08/Frontend/FEControllerOptionsScreenPC.h>
#include <NFSMODSDK/Game.UC08/Input/InputDispatch.h>
#include <NFSMODSDK/Game.UC08/NativeMemory.h>

namespace NFSMODSDK::UC08
{
namespace
{
namespace ia = input::address;
#ifdef NFSMODSDK_HAS_UC08_STEAM_INPUT
namespace si = NFSMODSDK::UC08::exe_versions::steam_1001::input;
#else
namespace si = ia;
#endif
namespace il = input::layout;
const input::InputFunction<void*(__cdecl*)()> GetInputManager{ia::GetManager, si::GetManager};
const input::InputFunction<void(__thiscall*)(GameDevice*)> InitializeDevice{ia::InitializeDevice, si::InitializeDevice};
const input::InputFunction<void(__thiscall*)(GameDevice*)> UpdateDevice{ia::UpdateDevice, si::UpdateDevice};
const input::InputFunction<bool(__thiscall*)(void*)> IsDeviceSuppressed{ia::DeviceSuppressed, si::DeviceSuppressed};
const input::InputFunction<unsigned(__thiscall*)(GameDevice*, unsigned, int)> NativeGetControlCount{ia::GetControlCount, si::GetControlCount};
const input::InputFunction<InputBinding*(__thiscall*)(GameDevice*, unsigned, unsigned, bool, int)> NativeGetBinding{ia::GetBinding, si::GetBinding};
const input::InputFunction<void(__thiscall*)(GameDevice*, unsigned, unsigned, bool, int)> NativeBeginRebind{ia::BeginRebind, si::BeginRebind};
const input::InputFunction<void(__thiscall*)(GameDevice*, unsigned, unsigned, bool, int)> NativeClearBinding{ia::ClearBinding, si::ClearBinding};
const input::InputFunction<void(__thiscall*)(GameDevice*, const void*, const InputBinding*)> NativeAssignBinding{ia::AssignBinding, si::AssignBinding};
const input::InputFunction<void(__thiscall*)(GameDevice*)> KeyboardDefaults{ia::KeyboardDefaults, si::KeyboardDefaults};
const input::InputFunction<void(__thiscall*)(PCControllerSettings*)> StoreSettings{ia::StoreSettings, si::StoreSettings};
const input::InputFunction<unsigned(__cdecl*)(const char*)> HashChannelName{ia::HashChannelName, si::HashChannelName};
const input::InputFunction<void(__thiscall*)(FE::FEControllerOptionsScreenPC*)> NativeBackupBindings{ia::BackupBindings, si::BackupBindings};
const input::InputFunction<std::uintptr_t(__thiscall*)(FE::FEControllerOptionsScreenPC*, unsigned)> DestroyOptions{ia::DestroyOptions, si::DestroyOptions};
}

GameDevice* GameDevice::Get(int port)
{
    auto* manager = GetInputManager();
    if (!manager || port < 0 || static_cast<unsigned>(port) >= *Field<unsigned>(manager, il::ManagerDeviceCount))
    {
        return nullptr;
    }
    return Field<GameDevice*>(manager, il::ManagerDevices)[port];
}
void GameDevice::Initialize()
{
    InitializeDevice(this);
}
void GameDevice::Update()
{
    UpdateDevice(this);
}
bool GameDevice::IsSuppressed() const
{
    return *Field<unsigned>(this, il::DeviceSuppressed) != 0 ||
           IsDeviceSuppressed(reinterpret_cast<void*>(Rebase(input::SelectInputAddress(ia::DeviceSuppressionOwner, si::DeviceSuppressionOwner))));
}
bool GameDevice::IsCapturing() const
{
    return *Field<bool>(this, il::DeviceCapturing);
}
unsigned GameDevice::GetCaptureChannel() const
{
    return *Field<unsigned>(this, il::CaptureChannel);
}
unsigned GameDevice::GetCaptureSlot() const
{
    return *Field<unsigned>(this, il::CaptureSlot);
}
unsigned GameDevice::GetCaptureDeviceType() const
{
    return *Field<unsigned>(this, il::CaptureDeviceType);
}
int GameDevice::GetCaptureController() const
{
    return *Field<int>(this, il::CaptureController);
}

void GameDevice::SetCustomChannel(unsigned index, const char* name, float value, bool initialize)
{
    if (index < input::StockChannels || index >= input::ChannelCapacity)
    {
        return;
    }
    auto* channels = *Field<InputChannel*>(this, il::DeviceChannels);
    auto* previous = *Field<float*>(this, il::DevicePrevious);
    auto* current = *Field<float*>(this, il::DeviceCurrent);
    channels[index] = {input::ChannelValueKind, HashChannelName(name), previous + index, current + index};
    previous[index] = initialize ? value : current[index];
    current[index] = value;
    auto& count = *Field<unsigned>(this, il::DeviceChannelCount);
    if (count <= index)
    {
        count = index + 1;
    }
}
unsigned GameDevice::GetControlCount(unsigned type, int controller)
{
    return NativeGetControlCount(this, type, controller);
}
InputBinding* GameDevice::GetBinding(unsigned type, unsigned row, bool primary, int controller)
{
    return NativeGetBinding(this, type, row, primary, controller);
}
void GameDevice::BeginRebind(unsigned type, unsigned channel, bool primary, int controller)
{
    NativeBeginRebind(this, type, channel, primary, controller);
}
void GameDevice::ClearBinding(unsigned type, unsigned row, bool primary, int controller)
{
    NativeClearBinding(this, type, row, primary, controller);
}
void GameDevice::AssignBinding(const void* event, const InputBinding* binding)
{
    NativeAssignBinding(this, event, binding);
}
void GameDevice::ResetKeyboardDefaults()
{
    KeyboardDefaults(this);
}
void PCControllerSettings::Store()
{
    StoreSettings(this);
}
FE::FEControllerOptionsScreenPC* FE::FEControllerOptionsScreenPC::GetInstance()
{
    return ReadPreferred<FEControllerOptionsScreenPC*>(input::SelectInputAddress(ia::OptionsSingleton, si::OptionsSingleton));
}
unsigned FE::FEControllerOptionsScreenPC::GetDeviceType() const
{
    return *Field<unsigned>(this, il::OptionsDeviceType);
}
void FE::FEControllerOptionsScreenPC::BackupBindings()
{
    NativeBackupBindings(this);
}
bool FE::FEControllerOptionsScreenPC::HasAcceptedChanges() const
{
    return *Field<bool>(this, il::OptionsDirty);
}
std::uintptr_t FE::FEControllerOptionsScreenPC::Destroy(unsigned flags)
{
    return DestroyOptions(this, flags);
}
}
