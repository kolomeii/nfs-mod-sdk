#pragma once

#include <NFSMODSDK/Game.UC08/ExecutableProfile.h>
#include <NFSMODSDK/Game.UC08/Vehicle/VehicleAbi.h>

namespace NFSMODSDK::UC08::pursuit_hud
{
namespace address
{
inline constexpr std::uintptr_t ReadInteger = NFSMODSDK::UC08::address::GetDALInt;
inline constexpr std::uintptr_t RestorePauseTreeCall = 0x005B0BAB;
inline constexpr std::uintptr_t EventUpdate = 0x005CDBA0;
inline constexpr std::uintptr_t EventUpdateSlot = 0x00BFA0BC;
inline constexpr std::uintptr_t EventVtable = 0x00BFA0B8;
inline constexpr std::uintptr_t HeatVtable = 0x00BFA0A0;
inline constexpr std::uintptr_t HeatUpdate = 0x005C4140;
inline constexpr std::uintptr_t HeatUpdateSlot = 0x00BFA0A4;
inline constexpr std::uintptr_t IsHeatSuppressed = 0x006019D0;
inline constexpr std::uintptr_t HeatShowHide = 0x005C4210;
inline constexpr std::uintptr_t HeatShowHideSlot = 0x00BFA0A8;
inline constexpr std::uintptr_t ManagerVtable = 0x00BFA004;
inline constexpr std::uintptr_t GetMask = 0x005CA0D0;
inline constexpr std::uintptr_t GetMaskCall = 0x005D5203;
inline constexpr std::uintptr_t ConstructData = 0x0051ACC0;
inline constexpr std::uintptr_t BindData = 0x005264C0;
inline constexpr std::uintptr_t UpdateData = 0x005262C0;
inline constexpr std::uintptr_t UpdateDataSlot = 0x00BE7EF4;
inline constexpr std::uintptr_t UpdateVehicleQuery = 0x005262DF;
inline constexpr std::uintptr_t BindVehicleQuery = 0x005264E8;
inline constexpr std::uintptr_t ReadFloat = NFSMODSDK::UC08::address::GetDALFloat;
inline constexpr std::uintptr_t ReadHeatCall = 0x005C4163;
inline constexpr std::uintptr_t Animate = 0x0054D510;
inline constexpr std::uintptr_t IsAnimation = 0x0054D610;
inline constexpr std::uintptr_t SetText = 0x005A3530;
inline constexpr std::uintptr_t TextFormat = 0x00BF9678;
inline constexpr std::uintptr_t FindObject = 0x005858A0;
inline constexpr std::uintptr_t SetVisible = 0x0054D4E0;
inline constexpr std::uintptr_t PeekAction = 0x006820B0;
inline constexpr std::uintptr_t PeekHUDActionCall = 0x005CD936;
inline constexpr std::uintptr_t GenericUpdate = 0x005CCF00;
inline constexpr std::uintptr_t GenericUpdateSlot = 0x00BF9CC0;
inline constexpr std::uintptr_t SetObjectColor = NFSMODSDK::UC08::address::SetObjectColor;
}
// Only pause construction/initialization reads a restricted event type.
// RaceInformation and the HUD manager must keep the actual native event type.
inline constexpr std::array<std::uintptr_t, 3> MenuEventTypeCalls = {0x00597E74, 0x00598245, 0x005A433F};
namespace layout
{
inline constexpr std::size_t PlayerHUD = 0x20;
inline constexpr std::size_t PlayerIndex = 0x1C;
inline constexpr std::size_t ManagerActionQueue = 0x34;
inline constexpr std::size_t ManagerPlayer = 0x2C;
inline constexpr std::size_t ManagerEvent = 0x344;
inline constexpr std::size_t ManagerHeat = 0x350;
inline constexpr std::size_t HeatGroup = 0x2C;
inline constexpr std::size_t HeatLevel = 0x38;
inline constexpr std::size_t Mask = 0x18;
inline constexpr std::size_t Group = 0x28;
inline constexpr std::size_t Label = 0x2C;
inline constexpr std::size_t Package = 0x10;
inline constexpr std::size_t DataSize = 0x50;
inline constexpr std::size_t DataPlayer = 0x08;
inline constexpr std::size_t DataValues = 0x10;
inline constexpr std::size_t ValueSize = 0x40;
inline constexpr std::size_t PursuitHeat = 0xF4;
inline constexpr std::size_t GenericInterface = 0x28;
inline constexpr std::size_t GenericPrimaryGroup = 0x38;
inline constexpr std::array<std::size_t, 2> GenericPrimaryLabels = {0x3C, 0x40};
inline constexpr std::size_t MessageGroupObject = 0x228;
inline constexpr std::size_t ObjectColor = 0x2C; // Pointer to four integer channels, low byte first.
inline constexpr std::size_t ObjectFlags = 0x1C; // FEObject flags written by SetVisible.
}
inline constexpr std::uint64_t DrivingMask = 0x80C0;
inline constexpr std::uint64_t PursuitMask = 0x200;
inline constexpr unsigned ShowAnimation = 0x5A8E4EBE;
inline constexpr unsigned VisibleAnimation = 0x03826A28;
inline constexpr unsigned HideAnimation = 0x0016A259;
inline constexpr unsigned HeatShowAnimation = 0x001744B3;
inline constexpr int UninitializedHeatLevel = -1;
inline constexpr unsigned CopDisabledMessage = 0x3D6F3BF5; // HUD_COP_IMMOBILIZED.
inline constexpr std::array<unsigned, 14> CopDestroyedMessages = {
    CopDisabledMessage, 0x1BAAC57F, 0x4ED00512, 0x4EE07213, 0x65E97524,
    0x902311DA, 0x9BFD379F, 0x9BFD6AD3, 0xF49A550A, // HUD_COPDESTROYED_* (Global).
    0x0E9D4AA2, 0x415F8D87, 0xC3D8C8F5, 0xD3A76A52, 0xD812BEC3}; // HUD_*_COP_IMMOBILIZED (InGame).
// RaceOverMessage uses this animation at 5C90B9; our message expires through
// GenericMessage's timed kind instead of waiting for that animation to finish.
inline constexpr unsigned ResultAnimation = 0x8AB83EDB;
inline constexpr int ResultPriority = 3;
inline constexpr int ArrestDisplaySeconds = 5;
inline constexpr unsigned ArrestColorRGB = 0x0040E070;
inline constexpr unsigned HeatField = 0x7D6;
inline constexpr unsigned HeatHiddenState = 2;
inline constexpr unsigned HeatVisibleState = 0;
inline constexpr unsigned HeatHideAnimation = 0x00009E99;
// HeatMeter constructor (.securom 1DADDA2): +28 HEAT_METER_GROUP (whole meter with its frame),
// +2C HEAT_METER (bar), +30 MULTIPLYER_GROUP (level text), +34 HEAT_ICON_GROUP. ShowHide drives only
// the bar. HEAT_METER_GROUP has no hide animation, so patrol hides it with SetVisible (54D4E0: bit 0 of +1C).
inline constexpr unsigned ObjectHiddenFlag = 1;
inline constexpr unsigned EventKeyObject = 0x5DF;
inline constexpr std::array<vehicle::EntrySignature, 20> EntrySignatures = {{
    {address::RestorePauseTreeCall, {0xE8, 0x90, 0x66, 0xFE, 0xFF}, 5},
    {address::GenericUpdate, {0x56, 0x6A, 0x01, 0x8B, 0xF1}, 5},
    {address::SetObjectColor, {0x83, 0xEC, 0x10, 0x56, 0x8B, 0x74, 0x24, 0x18}, 8},
    {address::ReadInteger, {0x80, 0x79, 0x49, 0x00, 0x74, 0x11}, 6},
    {address::EventUpdate, {0x56, 0x8B, 0xF1, 0x8B, 0x0D, 0x40, 0xAB, 0xDF}, 8},
    {address::GetMask, {0x83, 0xEC, 0x24, 0x53, 0x55, 0x56, 0x8B, 0xD9}, 8},
    {address::ConstructData, {0x0F, 0x57, 0xC0, 0x8B, 0xC1, 0x33, 0xC9}, 7},
    {address::BindData, {0x8B, 0x44, 0x24, 0x08, 0x57, 0x8B, 0xF9}, 7},
    {address::UpdateData, {0x51, 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x08}, 7},
    {address::ReadFloat, {0x80, 0x79, 0x49, 0x00, 0x74, 0x15}, 6},
    {address::HeatUpdate, {0x56, 0x57, 0x8B, 0xF1, 0x8B, 0x4C, 0x24, 0x0C}, 8},
    {address::IsHeatSuppressed, {0xF6, 0x05, 0xE0, 0xF6, 0xDA, 0x00, 0x06, 0x0F, 0x95, 0xC0, 0xC3}, 11},
    {address::HeatShowHide, {0x51, 0x56, 0x6A, 0xFF, 0x6A, 0xFF}, 6},
    {address::Animate, {0x57, 0x8B, 0x7C, 0x24, 0x08}, 5},
    {address::IsAnimation, {0x8B, 0x44, 0x24, 0x04, 0x85, 0xC0}, 6},
    {address::SetText, {0x6A, 0xFF, 0xE9, 0x9F, 0x70, 0xE8, 0xFF}, 7},
    {address::GetMaskCall, {0xE8, 0xC8, 0x4E, 0xFF, 0xFF}, 5},
    {address::FindObject, {0xFF, 0x25, 0x24, 0xD5, 0xD9, 0x01}, 6},
    {address::SetVisible, {0x8B, 0x44, 0x24, 0x04, 0x85, 0xC0, 0x74, 0x1E}, 8},
    {address::PeekAction, {0x83, 0x79, 0x04, 0x00, 0x7E, 0x13}, 6},
}};
}
