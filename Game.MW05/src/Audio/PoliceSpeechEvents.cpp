#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Audio/PoliceSpeechEvents.h>
#include <NFSMODSDK/Game.MW05/Audio/PoliceSpeechAbi.h>

namespace NFSMODSDK::MW05
{
const PoliceSpeechSpec& GetPoliceSpeechSpec(PoliceSpeechEvent event)
{
    return MW05::abi::PoliceSpeech::Reports[static_cast<unsigned>(event)];
}

const char* GetSpeechDeliveryName(SpeechDelivery result)
{
    switch (result)
    {
    case SpeechDelivery::ContextNotReady:
        return "context-not-ready";
    case SpeechDelivery::QueueBusy:
        return "queue-busy";
    case SpeechDelivery::NativeRejected:
        return "native-rejected";
    case SpeechDelivery::Unsupported:
        return "unsupported-native-method";
    case SpeechDelivery::MissingSpeechData:
        return "missing-speech-data";
    case SpeechDelivery::Accepted:
        return "accepted";
    }
    return "unknown";
}
}
