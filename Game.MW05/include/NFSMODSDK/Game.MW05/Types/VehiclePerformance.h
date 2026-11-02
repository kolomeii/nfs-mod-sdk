#pragma once

namespace NFSMODSDK::MW05
{
// Three-float result of the IVehicle performance slot and native opponent generation.
struct VehiclePerformance
{
    float topSpeed = 0.0f;
    float handling = 0.0f;
    float acceleration = 0.0f;
};

static_assert(sizeof(VehiclePerformance) == 3 * sizeof(float));
} // namespace NFSMODSDK::MW05
