#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

namespace NFSMODSDK::UC08::exe_versions::steam_1001::minimap
{
inline constexpr std::uintptr_t UpdatePlayerMarkerCall = 0x005D0D28;
inline constexpr std::uintptr_t UpdatePlayerMarker = 0x005C6C80;
// Minimap in ECX, vehicle on the stack; the update pops the vehicle argument.
inline constexpr std::array<unsigned char, 3> UpdatePlayerArguments = {0x53, 0x8B, 0xCE};
inline constexpr std::size_t PlayerMarkerOffset = 0x90;
// Stock police marker update: Minimap in ECX, packed color in EAX.
inline constexpr std::uintptr_t FlashColorCall = 0x005CCC7B;
inline constexpr std::uintptr_t GetFlashColor = 0x005C1F20;
inline constexpr std::array<unsigned char, 9> GetFlashColorPrefix = {
    0x8B, 0x89, 0xD0, 0x00, 0x00, 0x00, 0x83, 0xF9, 0x02};
// Final color application: cdecl (object, packedColor), after native flashing.
inline constexpr std::uintptr_t SetPlayerColorCall = 0x005C6D1E;
inline constexpr std::array<unsigned char, 5> SetPlayerColorCallSignature = {0xE8, 0xFD, 0x70, 0xF8, 0xFF};
inline constexpr std::uintptr_t SetObjectColor = 0x0054DE20;
inline constexpr std::array<unsigned char, 5> UpdatePlayerPrefix = {0x53, 0x56, 0x57, 0x8B, 0xF9};
inline constexpr std::array<unsigned char, 8> ColorArguments = {0x8B, 0x8F, 0x90, 0x00, 0x00, 0x00, 0x53, 0x51};
inline constexpr std::array<unsigned char, 8> SetObjectColorPrefix = {0x83, 0xEC, 0x10, 0x56, 0x8B, 0x74, 0x24, 0x18};

// Stock police markers: Minimap in ECX, one vehicle argument (ret 4).
inline constexpr std::uintptr_t UpdatePoliceMarkersCall = 0x005D0D4C;
inline constexpr std::uintptr_t UpdatePoliceMarkers = 0x005CCA20;
inline constexpr std::uintptr_t UpdatePoliceMarkersReturn = 0x005CCD48;
// The native pool returns a borrowed marker in EAX, or null when the pool is full.
inline constexpr std::uintptr_t AcquireMarkerCall = 0x005CCC4F;
inline constexpr std::uintptr_t AcquireMarker = 0x005C19E0;
inline constexpr std::uintptr_t AcquireMarkerReturns = 0x005C1A50;
// Coordinates and texture are cdecl. Placement takes five stack arguments (ret 14h).
inline constexpr std::uintptr_t VehicleCoordinatesCall = 0x005CCB6A;
inline constexpr std::uintptr_t GetVehicleCoordinates = 0x005CC170;
inline constexpr std::uintptr_t SetMarkerTextureCall = 0x005CCD02;
inline constexpr std::uintptr_t SetMarkerTexture = 0x0054DED0;
inline constexpr std::uintptr_t PlaceMarkerCall = 0x005CCD1B;
inline constexpr std::uintptr_t PlaceMarker = 0x005C1B90;
inline constexpr std::uintptr_t PlaceMarkerReturn = 0x005C1F12;
inline constexpr std::array<unsigned char, 6> UpdatePoliceMarkersPrefix = {0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8};
inline constexpr std::array<unsigned char, 9> AcquireMarkerPrefix = {
    0x56, 0x8B, 0xF1, 0x8B, 0x86, 0xD8, 0x00, 0x00, 0x00};
inline constexpr std::array<unsigned char, 7> PlaceMarkerPrefix = {0x83, 0xEC, 0x20, 0x8B, 0x44, 0x24, 0x24};
inline constexpr std::array<unsigned char, 8> VehicleCoordinatesPrefix = {0x83, 0xEC, 0x0C, 0x56, 0x8B, 0x74, 0x24, 0x1C};
inline constexpr std::array<unsigned char, 6> SetMarkerTexturePrefix = {0x8B, 0x44, 0x24, 0x04, 0x85, 0xC0};
inline constexpr std::array<unsigned char, 17> PlaceMarkerArguments = {
    0x6A, 0x01, 0x6A, 0x00, 0x57, 0x8D, 0x54, 0x24, 0x2C, 0x52, 0x8D, 0x44, 0x24, 0x28, 0x50, 0x8B, 0xCB};
}
