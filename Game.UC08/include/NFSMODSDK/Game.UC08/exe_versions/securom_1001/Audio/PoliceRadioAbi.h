#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08::police_radio
{
namespace address
{
inline constexpr std::uintptr_t IsPlayerPursuit = 0x00417E50;
inline constexpr std::uintptr_t FindPrimaryPursuit = 0x007CB170;
inline constexpr std::uintptr_t SelectPursuits = 0x007CB1D0;
inline constexpr std::uintptr_t UpdatePursuitContext = 0x007DFD10;
inline constexpr std::uintptr_t SoundAI = 0x01298180;
inline constexpr std::uintptr_t SoundAIVtable = 0x00C27274;
inline constexpr std::uintptr_t UpdateContextCall = 0x007E2B4A;
inline constexpr std::uintptr_t UpdateParticipants = 0x007E0810;
inline constexpr std::uintptr_t UpdateParticipantsCall = 0x007E2B51;
inline constexpr std::uintptr_t UpdateTelemetry = 0x007DBF50;
inline constexpr std::uintptr_t UpdateTelemetryCall = 0x007E2B58;
inline constexpr std::uintptr_t PlayerSimableJump = 0x007C2C53;
// IPlayer's adjustor thunk has already subtracted 0x20 from ECX here.
// The target is a shared field getter, also used by the player port interface.
inline constexpr std::uintptr_t PlayerSimableReturn = 0x008F5200;
inline constexpr std::uintptr_t PlayerSimableThunk = 0x007C2C50;
inline constexpr std::uintptr_t PlayerPositionJump = 0x007C2CC3;
inline constexpr std::uintptr_t PlayerPositionReturn = 0x007C2C60;
inline constexpr std::uintptr_t PlayerPositionThunk = 0x007C2CC0;
inline constexpr std::uintptr_t RoadDirection = 0x007CFC50;
inline constexpr std::uintptr_t RoadName = 0x0088C8B0;
inline constexpr std::uintptr_t SpeechRoadMasks = 0x007C8AE0;
inline constexpr std::uintptr_t WitnessDescriptor = 0x00D68D20;
inline constexpr std::uintptr_t SpeechIntervalElapsed = 0x01296F50;
inline constexpr std::uintptr_t ReadSpeechIntervalElapsed = 0x007CD0BA;
inline constexpr std::uintptr_t SpeedToMph = 0x00BDA780;
inline constexpr std::uintptr_t QueueWitnessReport = 0x007D88A0;
inline constexpr std::uintptr_t WitnessSpeechCall = 0x007D89E6;
inline constexpr std::uintptr_t VehiclePaintDescription = 0x007CDD90;
inline constexpr std::uintptr_t DispatchDescriptionCall = 0x007D8BB2;
inline constexpr std::uintptr_t DispatchModelCall = 0x007D8C17;
inline constexpr std::uintptr_t DispatchDescription = 0x00D69390;
inline constexpr std::uintptr_t DispatchModel = 0x00D69320;
inline constexpr std::uintptr_t DispatchVoiceVtable = 0x00C26E9C;
inline constexpr std::uintptr_t SelectArrestActor = 0x007CB420;
inline constexpr std::uintptr_t CopVoiceArrestSlot = 0x00C27018;
inline constexpr std::uintptr_t CopVoiceVtable = 0x00C26F2C;
inline constexpr std::uintptr_t HeliVoiceVtable = 0x00C273BC;
inline constexpr std::uintptr_t HeliVoiceArrestSlot = 0x00C274A8;
inline constexpr std::uintptr_t QueueArrest = 0x007D9DF0;
inline constexpr std::uintptr_t ArrestSpeechCall = 0x007D9E55;
inline constexpr std::uintptr_t SubmitSpeech = 0x007D2220;
inline constexpr std::uintptr_t ArrestDescriptorLoad = 0x007D9E3E;
inline constexpr std::uintptr_t NearbyRacerSpeechFlag = 0x007E09C4;
inline constexpr std::uintptr_t InitPursuitGrammar = 0x007D9682;
inline constexpr std::uintptr_t SpotterGrammar = 0x007D9212;
inline constexpr std::uintptr_t LocationReportGrammar = 0x007D9724;
inline constexpr std::uintptr_t ServiceSlot = 0x00C2726C;
inline constexpr std::uintptr_t Service = 0x007E2AD0;
inline constexpr std::uintptr_t ResetContext = 0x007D74D0;
inline constexpr std::uintptr_t ResetContextBody = 0x007D751E;
inline constexpr std::uintptr_t ResetContextExit = 0x007D75F9;
inline constexpr std::uintptr_t ServiceSpeech = 0x007D5190;
inline constexpr std::uintptr_t CheckSpeech = 0x007CCF00;
inline constexpr std::uintptr_t CheckSpeechPursuing = 0x007CD3E5;
inline constexpr std::uintptr_t HashSpeechName = 0x00463B00;
inline constexpr std::uintptr_t FindSpeechEvent = 0x004A2790;
inline constexpr std::uintptr_t SpeechEventMap = 0x00D69478;
inline constexpr std::uintptr_t GameSpeech = 0x01296F30;
inline constexpr std::uintptr_t GameSpeechVtable = 0x00C2766C;
inline constexpr std::uintptr_t StopSpeech = 0x007D18D0;
inline constexpr std::uintptr_t StopSpeechBody = 0x007D1800;
inline constexpr std::uintptr_t QueueBackupArrives = 0x007D9A60;
inline constexpr std::uintptr_t BackupArrivesSpeechCall = 0x007D9A97;
inline constexpr std::uintptr_t BackupReplySpeechCall = 0x007D9B7A;
inline constexpr std::uintptr_t BackupArrivesDescriptor = 0x00D68DF8;
inline constexpr std::uintptr_t AddCop = 0x007DCB00;
inline constexpr std::uintptr_t RemoveCop = 0x007D3570;
inline constexpr std::uintptr_t UpdateCopVoice = 0x007CED20;
inline constexpr std::uintptr_t SetCopVoiceActive = 0x007CC0A0;
inline constexpr std::uintptr_t SetCopVoicePursuing = 0x007C9680;
inline constexpr std::uintptr_t SetCopVoiceSight = 0x007CBF10;
inline constexpr std::uintptr_t SetCopVoiceTargetPosition = 0x007CBF50;
inline constexpr std::uintptr_t ConstructCopVoice = 0x007CEBB0;
inline constexpr std::uintptr_t ConstructCopVoiceCall = 0x007DCE35;
// AddCop (0x007DCB00): EAX = vehicle key (IVehicle slot 0x6C); `cmp eax, FederalVehicleKey; jne`
// marks the federal unit category for the native AI police Porsche (pvehicle cop_car_por_06).
inline constexpr std::uintptr_t FederalVehicleCompare = 0x007DCB84;
inline constexpr std::uintptr_t SetCopVoiceType = 0x009B6980;
inline constexpr std::uintptr_t SetCopVoiceVariant = 0x007C9600;
inline constexpr std::uintptr_t ExchangeCopVoice = 0x007C9D40;
inline constexpr std::uintptr_t QueueUnitDisabled = 0x007DA7C0;
inline constexpr std::uintptr_t UnitDisabledSpeechCall = 0x007DA835;
inline constexpr std::uintptr_t Collision = 0x007D62C0;
inline constexpr std::uintptr_t CollisionSlot = 0x00C2722C;
inline constexpr std::uintptr_t ResolveCollisionSimable = 0x0041C1D0;
inline constexpr std::uintptr_t SpeechRequestActorStore = 0x007D2658;
} // namespace address
namespace layout
{
inline constexpr std::size_t PrimaryPursuit = 0x148;
inline constexpr std::size_t Flags = 0x4C;
inline constexpr std::size_t SuspectHeat = 0x118;
inline constexpr std::size_t SuspectSpeedMph = 0x120;
inline constexpr std::size_t ActorArrest = 0xEC;
inline constexpr std::size_t Dispatcher = 0xE8;
inline constexpr std::size_t SpeechDefinition = 0x19C;
// QueueArrest reads these fields from the current native speech definition.
inline constexpr std::size_t ArrestThreshold = 0x50;
inline constexpr std::size_t ArrestRank = 0x118;
inline constexpr std::size_t PlayerSimableThisAdjustment = 0x20;
inline constexpr std::size_t SimablePosition = 0x58;
inline constexpr std::size_t SimableAttributes = 0x44;
inline constexpr std::size_t PlayerPosition = 0x0C;
inline constexpr std::size_t ServiceInterface = 0x04;
inline constexpr std::size_t ContextServiceIdentifier = 0x44;
inline constexpr std::size_t SpeechServiceIdentifier = 0x48;
inline constexpr std::size_t RequestEvent = 0x08;
inline constexpr std::size_t RequestActor = 0x0C;
inline constexpr std::size_t ActiveSpeech = 0x9C;
inline constexpr std::size_t PendingSamples = 0x8C;
inline constexpr std::size_t VectorEnd = 0x04;
inline constexpr std::size_t StopSpeech = 0x54;
inline constexpr std::size_t VoiceActors = 0x50;
inline constexpr std::size_t ActorIdentity = 0x10;
inline constexpr std::size_t ActorUpdate = 0x54;
inline constexpr std::size_t ActorSetActive = 0x64;
inline constexpr std::size_t ActorSetPursuing = 0x74;
inline constexpr std::size_t ActorSetSight = 0x1E8;
inline constexpr std::size_t ActorSetTargetPosition = 0x1F8;
inline constexpr std::size_t ActorSetVoiceType = 0x3C;
inline constexpr std::size_t ActorSetVoiceVariant = 0x40;
inline constexpr std::size_t ActorExchangeVoice = 0x1D4;
inline constexpr std::size_t ActorBackupArrives = 0x100;
inline constexpr std::size_t ActorDisabled = 0x10C;
inline constexpr std::size_t VisiblePursuingUnits = 0x168;
inline constexpr std::size_t SimableOwnerHandle = 0x34;
inline constexpr std::size_t AIRoadNavigation = 0x60;
inline constexpr std::size_t RoadNavigationSize = 0x90; // RoadNav current edge index is uint16 +8E.
inline constexpr std::size_t CollisionInterface = 0x40;
inline constexpr std::size_t CollisionFirstBody = 0x3C;
inline constexpr std::size_t CollisionSecondBody = 0x4C;
} // namespace layout
struct VoiceMethod
{
    std::size_t slot;
    std::uintptr_t address;
};
inline constexpr std::array<VoiceMethod, 10> CopVoiceMethods = {{
    {layout::ActorUpdate, address::UpdateCopVoice},
    {layout::ActorSetActive, address::SetCopVoiceActive},
    {layout::ActorSetPursuing, address::SetCopVoicePursuing},
    {layout::ActorSetSight, address::SetCopVoiceSight},
    {layout::ActorSetTargetPosition, address::SetCopVoiceTargetPosition},
    {layout::ActorSetVoiceType, address::SetCopVoiceType},
    {layout::ActorSetVoiceVariant, address::SetCopVoiceVariant},
    {layout::ActorExchangeVoice, address::ExchangeCopVoice},
    {layout::ActorDisabled, address::QueueUnitDisabled},
    {layout::ActorBackupArrives, address::QueueBackupArrives},
}};
// Native voice type bit 1 and its first variant. Unit/channel IDs remain
// allocated by SoundAI; these two values select the player's voice persona.
inline constexpr unsigned PlayerVoiceType = 1;
inline constexpr unsigned PlayerVoiceVariant = 1;
inline constexpr unsigned FederalVehicleKey = 0x1458A450; // pvehicle/cop_car_por_06
inline constexpr unsigned FederalUnitCategory = 3; // 0x007DCC09, argument of the unit allocator 0x007D1C10
// 0x007DCB84: cmp eax, FederalVehicleKey (5 bytes); jne 0x007DCB92 (2 bytes).
inline constexpr std::array<unsigned char, 5> FederalVehicleCompareBytes = {0x3D, 0x50, 0xA4, 0x58, 0x14};
inline constexpr std::array<unsigned char, 2> FederalVehicleBranchBytes = {0x75, 0x07};
// UnitDisabled maps a zero native argument to its first report variant.
inline constexpr unsigned DisabledReportDefault = 0;
// Scalar direction/street inputs consumed synchronously by DispatchVoiceActor's
// native 911 builder. These are not Attrib instances or retained pointers.
inline constexpr std::array<std::size_t, 6> WitnessLocationFields = {0x1B8, 0x1BC, 0x1C0, 0x1C4, 0x1D8, 0x1DC};
inline constexpr unsigned WitnessReportKind = 1;
inline constexpr unsigned SpeechEventClass = 0xC593DD47;
inline constexpr unsigned WitnessEventCollection = 0xE6AE5A40;
inline constexpr unsigned SpeechMinimumIntervalAttribute = 0x793293DD;
inline constexpr unsigned SpeechVehicleClass = 0x4A97EC8F;
inline constexpr unsigned SpeechVehicleModelAttribute = 0x368A544C;
// Only audited suspect-data consumers. Keep native camera, sound listener,
// local-player identity and input readers outside these return addresses.
inline constexpr std::array<vehicle::EntrySignature, 23> SuspectSimableCalls = {{
    {0x007CFB7E, {0xFF, 0xD0}, 2}, // Pursuit outcome / perpetrator.
    {0x007CFC12, {0xFF, 0xD0}, 2}, // Native vehicle telemetry component.
    {0x007CFC79, {0xFF, 0xD0}, 2}, // Road-heading helper and its physics data.
    {0x007CFC8B, {0xFF, 0xD0}, 2}, {0x007CFCC7, {0xFF, 0xD0}, 2},
    {0x007CFCF3, {0xFF, 0xD0}, 2}, {0x007CFEF4, {0xFF, 0xD0}, 2}, // Collision / motion helper.
    {0x007CFF05, {0xFF, 0xD0}, 2}, {0x007CFF44, {0xFF, 0xD0}, 2},
    {0x007D002C, {0xFF, 0xD0}, 2},                                // Reverse-motion report.
    {0x007D040C, {0xFF, 0xD0}, 2},                                // Observer vehicle-state predicate.
    {0x007D3BBD, {0xFF, 0xD0}, 2},                                // Damage / collision report.
    {0x007D6FBC, {0xFF, 0xD0}, 2}, {0x007D6FD7, {0xFF, 0xD0}, 2}, // Offender/world collision identity.
    {0x007DBF98, {0xFF, 0xD0}, 2},                                // Vehicle and perpetrator interfaces.
    {0x007DBFB4, {0xFF, 0xD0}, 2}, {0x007DC0ED, {0xFF, 0xD0}, 2}, // Model attributes.
    {0x007DC11D, {0xFF, 0xD0}, 2}, {0x007DC248, {0xFF, 0xD0}, 2}, // Position and heading from physics.
    {0x007DC278, {0xFF, 0xD0}, 2}, {0x007E2C12, {0xFF, 0xD0}, 2}, // Observer update outside telemetry.
    {0x007E2C4A, {0xFF, 0xD0}, 2}, {0x007E2C82, {0xFF, 0xD0}, 2},
}};
inline constexpr std::array<vehicle::EntrySignature, 2> SuspectPositionCalls = {{
    {0x007DC22A, {0xFF, 0xD2}, 2}, // Location cached for radio reports.
    {0x007E1F42, {0xFF, 0xD2}, 2}, // Pursuit flow: distance from last known position.
}};
inline constexpr unsigned MultipleSuspects = 0x800;
// Same negative result as the native speech suppression branch at 7D236E.
inline constexpr int SpeechSuppressed = -6;
inline constexpr unsigned InvalidSpeechEvent = 0x197;
inline constexpr int SpeechRequestRejected = 2;
// CheckSpeech 7CD3E5..7CD404: optional "actor still pursuing" check.
// An arrest completion report remains valid after its unit returns to patrol.
inline constexpr int SpeechCheckPursuing = 0x80;
// Native scheduler vectors: submitted, prepared, playback-ready, deferred.
// D69464 is event history, so it must not be used as a queue-empty test.
inline constexpr std::array<std::uintptr_t, 4> SpeechQueues = {0x01297684, 0x01297698, 0x012976AC, 0x012976C0};
inline constexpr std::array<std::uintptr_t, 6> SpeechCheckCalls = {0x007CD5F0, 0x007D2813, 0x007D2940,
                                                                   0x007D29BA, 0x007D509E, 0x007D531D};
// Escape/search reports contradict an arrest, including already queued requests.
inline constexpr std::array<std::uintptr_t, 17> ArrestIncompatibleDescriptors = {
    0x00D68CD0, 0x00D68CD8, 0x00D68D78, 0x00D68D80, 0x00D68E48, 0x00D68E50, 0x00D68E58, 0x00D68E60, 0x00D68E80,
    0x00D68E88, 0x00D68EA0, 0x00D68EA8, 0x00D68EB0, 0x00D68EB8, 0x00D68EC0, 0x00D69020, 0x00D69030};
// An escaped offender still gets the stock outcome report, but a completed
// pursuit must not continue its quadrant/patrol and possible-suspect dialogue.
inline constexpr std::array<std::uintptr_t, 7> EndedSearchDescriptors = {0x00D68E48, 0x00D68E50, 0x00D68E58, 0x00D68E60,
                                                                         0x00D68EA0, 0x00D68EB8, 0x00D68EC0};
// All captured submitters for the incompatible descriptors above.
inline constexpr std::array<std::uintptr_t, 25> LossSpeechCalls = {
    0x007D56D0, 0x007D5780, 0x007D5924, 0x007D5944, 0x007D5964, 0x007D5984, 0x007D59A4, 0x007D59C4, 0x007D59E4,
    0x007D8E0B, 0x007D8E48, 0x007D8E88, 0x007D8F1A, 0x007D8F4A, 0x007D9DE5, 0x007D9EC5, 0x007DA2E4, 0x007DA8BC,
    0x007DA8EA, 0x007DA94C, 0x007DA9AC, 0x007DAA0C, 0x007DAA6C, 0x007DBD1C, 0x007DBEC2};
// Only SoundAI's six direct calls to the native player-pursuit predicate.
// Other subsystems retain the actual IPlayer association and AI classification.
inline constexpr std::array<std::uintptr_t, 6> PlayerPursuitCalls = {0x007CB1A4, 0x007CB1E3, 0x007CB208,
                                                                     0x007CB255, 0x007DFD45, 0x007DFD58};
// First-person reports require the speaking unit to be one collision body and
// the active offender to be the other. Generic Interrupt also has first-person
// collision lines: scenery/debris can trigger it without an InterruptRam event.
inline constexpr std::array<std::uintptr_t, 8> RamSpeechCalls = {
    0x007D7BBA, 0x007D7BEA, 0x007DACD4, 0x007DAD04, 0x007DAD34, 0x007DAD64, 0x007D7C24, 0x007D7C54};
inline constexpr std::array<std::uintptr_t, 7> RamDescriptors = {
    0x00D68EE0, 0x00D68EE8, 0x00D68EF0, 0x00D68EF8, 0x00D68F00, 0x00D68F08, 0x00D68ED8};
inline constexpr std::array<vehicle::EntrySignature, 56> EntrySignatures = {{
    {address::CheckSpeechPursuing, {0x80, 0x38, 0x00, 0x74, 0x1A, 0x84, 0xDB, 0x79, 0x16}, 9},
    {address::VehiclePaintDescription, {0x6A, 0xFF, 0x68, 0xE0, 0x53, 0xBB, 0x00}, 7},
    {address::DispatchDescriptionCall, {0xE8, 0x69, 0x96, 0xFF, 0xFF}, 5},
    {address::DispatchModelCall, {0xE8, 0x04, 0x96, 0xFF, 0xFF}, 5},
    {address::ReadSpeechIntervalElapsed, {0xF3, 0x0F, 0x10, 0x05, 0x50, 0x6F, 0x29, 0x01}, 8},
    {address::SpeechRoadMasks, {0x8B, 0x44, 0x24, 0x04, 0x83, 0xC0, 0xFF, 0x83, 0xF8, 0x4F}, 10},
    {address::QueueWitnessReport, {0x83, 0xEC, 0x20, 0x56, 0x8B, 0x35, 0x80, 0x81, 0x29, 0x01}, 10},
    {address::RoadName, {0x0F, 0xB7, 0x89, 0x8E, 0x00, 0x00, 0x00}, 7},
    {address::WitnessSpeechCall, {0xE8, 0x35, 0x98, 0xFF, 0xFF}, 5},
    {address::QueueBackupArrives, {0x83, 0xEC, 0x0C, 0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x0C}, 9},
    {address::BackupArrivesSpeechCall, {0xE8, 0x84, 0x87, 0xFF, 0xFF}, 5},
    {address::BackupReplySpeechCall, {0xE8, 0xA1, 0x86, 0xFF, 0xFF}, 5},
    {address::SpeechRequestActorStore, {0x8B, 0x54, 0x24, 0x6C, 0x6A, 0x00, 0x89, 0x56, 0x0C}, 9},
    {address::Collision, {0x81, 0xEC, 0xAC, 0x00, 0x00, 0x00, 0x53, 0x55}, 8},
    {address::ResolveCollisionSimable, {0xFF, 0x25, 0xCC, 0x1D, 0xDA, 0x01}, 6},
    {address::IsPlayerPursuit, {0x8B, 0x81, 0xCC, 0x00, 0x00, 0x00, 0x85, 0xC0}, 8},
    {address::FindPrimaryPursuit, {0x8B, 0x81, 0x48, 0x01, 0x00, 0x00, 0x85, 0xC0}, 8},
    {address::SelectPursuits, {0x83, 0xEC, 0x08, 0x53, 0x56, 0x8B, 0xF1}, 7},
    {address::UpdatePursuitContext, {0x6A, 0xFF, 0x68, 0x08, 0x5D, 0xBB, 0x00}, 7},
    {address::UpdateParticipants, {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8, 0x6A, 0xFF}, 8},
    {address::UpdateTelemetry, {0x6A, 0xFF, 0x68, 0x90, 0x5B, 0xBB, 0x00, 0x64}, 8},
    {address::PlayerSimableThunk, {0x83, 0xE9, 0x20, 0xE9, 0xA8, 0x25, 0x13, 0x00}, 8},
    {address::PlayerSimableReturn, {0x8B, 0x41, 0x18, 0xC3}, 4},
    {address::PlayerPositionThunk, {0x83, 0xE9, 0x20, 0xE9, 0x98, 0xFF, 0xFF, 0xFF}, 8},
    {address::PlayerPositionReturn,
     {0x83, 0x79, 0x18, 0x00, 0x74, 0x0A, 0x8B, 0x49, 0x18, 0x8B, 0x01, 0x8B, 0x50, 0x58, 0xFF, 0xE2},
     16},
    {address::RoadDirection, {0x83, 0xEC, 0x34, 0x53, 0x33, 0xDB, 0x39, 0x1D}, 8},
    {address::SelectArrestActor, {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8, 0x83, 0xEC}, 8},
    {address::QueueArrest, {0xA1, 0x80, 0x81, 0x29, 0x01, 0x8B, 0x90, 0x9C}, 8},
    {address::SubmitSpeech, {0x6A, 0xFF, 0xE9, 0x82, 0x07, 0xD7, 0xFF, 0x64}, 8},
    {address::ArrestDescriptorLoad, {0x68, 0xE0, 0x8D, 0xD6, 0x00}, 5},
    {address::NearbyRacerSpeechFlag, {0x81, 0x4E, 0x4C, 0x00, 0x08, 0x00, 0x00}, 7},
    {address::InitPursuitGrammar, {0xC1, 0xE8, 0x0B, 0x24, 0x01, 0xF6, 0xD8, 0x51}, 8},
    {address::SpotterGrammar, {0xC1, 0xE8, 0x0B, 0x24, 0x01, 0xF6, 0xD8, 0x51}, 8},
    {address::LocationReportGrammar, {0x8B, 0x40, 0x4C, 0xC1, 0xE8, 0x0B, 0x24, 0x01}, 8},
    {address::Service, {0xA1, 0x30, 0x6F, 0x29, 0x01, 0x85, 0xC0, 0x56}, 8},
    {address::ResetContext, {0x53, 0x56, 0x8B, 0xF1, 0xFF, 0x25, 0xBC, 0x95, 0xD9, 0x01}, 10},
    {address::ResetContextBody, {0xC7, 0x86, 0x50, 0x01, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00}, 10},
    {address::ResetContextExit, {0xC2, 0x04, 0x00}, 3},
    {address::ServiceSpeech, {0x6A, 0xFF, 0x68, 0xE0, 0x59, 0xBB, 0x00}, 7},
    {address::CheckSpeech, {0x6A, 0xFF, 0x68, 0x98, 0x52, 0xBB, 0x00}, 7},
    {address::HashSpeechName, {0xFF, 0x25, 0xF8, 0x5A, 0xD9, 0x01}, 6},
    {address::FindSpeechEvent, {0x8B, 0x41, 0x04, 0x8B, 0x49, 0x0C, 0x8D, 0x0C}, 8},
    {address::StopSpeech, {0xE9, 0x2B, 0xFF, 0xFF, 0xFF}, 5},
    {address::StopSpeechBody, {0x56, 0x8B, 0xF1, 0x83, 0xBE, 0xFC, 0x00, 0x00, 0x00, 0x00}, 10},
    {address::AddCop, {0x6A, 0xFF, 0x68, 0xBB, 0x5B, 0xBB, 0x00}, 7},
    {address::RemoveCop, {0x56, 0x8B, 0xF1, 0x8B, 0x46, 0x54, 0x2B, 0x46, 0x50}, 9},
    {address::UpdateCopVoice, {0x83, 0xEC, 0x24, 0x56, 0x8B, 0xF1}, 6},
    {address::SetCopVoiceActive, {0x8A, 0x44, 0x24, 0x04, 0x56, 0x8B, 0xF1}, 7},
    {address::SetCopVoicePursuing, {0x8A, 0x44, 0x24, 0x04, 0x88, 0x41, 0x36, 0xC2, 0x04, 0x00}, 10},
    {address::SetCopVoiceSight, {0x8A, 0x44, 0x24, 0x04, 0x88, 0x41, 0x3C, 0xC2, 0x04, 0x00}, 10},
    {address::SetCopVoiceTargetPosition, {0x8B, 0x44, 0x24, 0x04, 0xF3, 0x0F, 0x7E, 0x00}, 8},
    {address::ConstructCopVoice, {0x6A, 0xFF, 0x68, 0x68, 0x54, 0xBB, 0x00}, 7},
    {address::SetCopVoiceType, {0x8B, 0x44, 0x24, 0x04, 0x89, 0x41, 0x14, 0xC2, 0x04, 0x00}, 10},
    {address::SetCopVoiceVariant, {0x8B, 0x44, 0x24, 0x04, 0x89, 0x41, 0x18, 0xC2, 0x04, 0x00}, 10},
    {address::ExchangeCopVoice, {0x53, 0x55, 0x56, 0x8B, 0x74, 0x24, 0x10}, 7},
    {address::QueueUnitDisabled, {0x83, 0xEC, 0x0C, 0xA1, 0x80, 0x81, 0x29, 0x01}, 8},
}};
} // namespace NFSMODSDK::UC08::police_radio
