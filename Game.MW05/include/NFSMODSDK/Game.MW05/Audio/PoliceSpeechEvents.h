#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Audio/PoliceSpeechSpec.h>

#include <array>
#include <cstdint>

namespace NFSMODSDK::MW05
{
enum class SpeechDelivery : std::uint8_t
{
    ContextNotReady,
    QueueBusy,
    NativeRejected,
    Unsupported,
    MissingSpeechData,
    Accepted
};

using MW05::PoliceSpeechEvent;
using MW05::PoliceSpeechSpec;

const PoliceSpeechSpec& GetPoliceSpeechSpec(PoliceSpeechEvent event);
const char* GetSpeechDeliveryName(SpeechDelivery result);
}
