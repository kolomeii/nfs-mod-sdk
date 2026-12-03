#include <NFSMODSDK/Game.UC08/Input/GameDevice.h>
#include <NFSMODSDK/Game.UC08/Frontend/FEControllerOptionsScreenPC.h>
#include <NFSMODSDK/Game.UC08/NativeFunction.h>
#include <NFSMODSDK/Game.UC08/NativeMemory.h>

namespace NFSMODSDK::UC08
{
namespace
{
namespace ia = input::address;
namespace il = input::layout;
const NativeFunction<void*(__cdecl*)()> GetInputManager{ia::GetManager};
const NativeFunction<void(__thiscall*)(GameDevice*)> InitializeDevice{ia::InitializeDevice};
const NativeFunction<void(__thiscall*)(GameDevice*)> UpdateDevice{ia::UpdateDevice};
const NativeFunction<bool(__thiscall*)(void*)> IsDeviceSuppressed{ia::DeviceSuppressed};
const NativeFunction<unsigned(__thiscall*)(GameDevice*, unsigned, int)> NativeGetControlCount{ia::GetControlCount};
const NativeFunction<InputBinding*(__thiscall*)(GameDevice*, unsigned, unsigned, bool, int)> NativeGetBinding{ia::GetBinding};
const NativeFunction<void(__thiscall*)(GameDevice*, unsigned, unsigned, bool, int)> NativeBeginRebind{ia::BeginRebind};
const NativeFunction<void(__thiscall*)(GameDevice*, unsigned, unsigned, bool, int)> NativeClearBinding{ia::ClearBinding};
const NativeFunction<void(__thiscall*)(GameDevice*, const void*, const InputBinding*)> NativeAssignBinding{ia::AssignBinding};
const NativeFunction<void(__thiscall*)(GameDevice*)> KeyboardDefaults{ia::KeyboardDefaults};
const NativeFunction<void(__thiscall*)(PCControllerSettings*)> StoreSettings{ia::StoreSettings};
const NativeFunction<unsigned(__cdecl*)(const char*)> HashChannelName{ia::HashChannelName};
const NativeFunction<void(__thiscall*)(FE::FEControllerOptionsScreenPC*)> NativeBackupBindings{ia::BackupBindings};
const NativeFunction<std::uintptr_t(__thiscall*)(FE::FEControllerOptionsScreenPC*, unsigned)> DestroyOptions{
    ia::DestroyOptions};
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
           IsDeviceSuppressed(reinterpret_cast<void*>(Rebase(ia::DeviceSuppressionOwner)));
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
    return ReadPreferred<FEControllerOptionsScreenPC*>(ia::OptionsSingleton);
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
