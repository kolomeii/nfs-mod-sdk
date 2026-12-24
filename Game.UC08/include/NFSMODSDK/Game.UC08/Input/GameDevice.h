#pragma once

#include <NFSMODSDK/Game.UC08/Input/InputAbi.h>

namespace NFSMODSDK::UC08
{
struct InputBinding
{
    unsigned kind = input::Unbound;
    unsigned code = 0;
    unsigned flags = 0;
};

struct InputChannel
{
    unsigned kind;
    unsigned nameHash;
    float* previous;
    float* current;
};

static_assert(sizeof(InputBinding) == 12);
static_assert(sizeof(InputChannel) == 16);

// Borrowed input device; use from the native input phase.
class GameDevice
{
public:
    static GameDevice* Get(int port);
    void Initialize();
    void Update();
    bool IsSuppressed() const;
    bool IsCapturing() const;
    unsigned GetCaptureChannel() const;
    unsigned GetCaptureSlot() const;
    unsigned GetCaptureDeviceType() const;
    int GetCaptureController() const;
    void SetCustomChannel(unsigned index, const char* name, float value, bool initialize);
    unsigned GetControlCount(unsigned deviceType, int controller);
    InputBinding* GetBinding(unsigned deviceType, unsigned row, bool primary, int controller);
    void BeginRebind(unsigned deviceType, unsigned channel, bool primary, int controller);
    void ClearBinding(unsigned deviceType, unsigned row, bool primary, int controller);
    void AssignBinding(const void* event, const InputBinding* binding);
    void ResetKeyboardDefaults();
};

class PCControllerSettings
{
public:
    void Store();
};
}
