#pragma once

namespace NFSMODSDK::UC08::exe_versions::steam_1001
{
enum class Host
{
    Other,
    UnsupportedSteam,
    Steam1001
};

Host IdentifyHost();
bool VerifyLightRuntime();
bool HasActiveLocalVehicle();
bool ResetLocalVehicleEmergencyLights();
bool LocalVehicleHasEmergencyLights(const void* vehicle);
bool ToggleLocalVehicleEmergencyLights(bool& enabled);
}
