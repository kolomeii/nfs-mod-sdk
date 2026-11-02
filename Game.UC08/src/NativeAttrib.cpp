#include <NFSMODSDK/Game.UC08/Types/NativeClasses.h>
#include <NFSMODSDK/Game.UC08/Abi/Mission.h>

#include <NFSMODSDK/Game.UC08/NativeFunction.h>
#include <NFSMODSDK/Game.UC08/NativeMemory.h>

namespace NFSMODSDK::UC08
{

Attrib::Instance::Instance(std::uintptr_t constructor, unsigned key)
{
    NativeFunction<functions::AttribConstructor>{constructor}(this, key, 0);
}

Attrib::Instance::~Instance()
{
    functions::DestroyAttrib(this);
}

Attrib::Instance::Instance(const void* collection)
{
    functions::ConstructAttribInstance(this, collection, 0);
}

const void* Attrib::Instance::FindCollection(unsigned classKey, unsigned key)
{
    return functions::FindAttribCollection(classKey, key);
}

bool Attrib::Instance::Has(std::size_t bytes) const
{
    return m_collection && IsReadable(m_data, bytes);
}

const void* Attrib::Instance::GetAttribute(unsigned key, std::size_t bytes, unsigned index) const
{
    const auto* data = m_collection ? functions::GetAttribData(this, key, index) : nullptr;
    return IsReadable(data, bytes) ? data : nullptr;
}

Attrib::Gen::gameplay::gameplay(unsigned key) : Instance(FindCollection(mission::GameplayClass, key)) {}

RaceType Attrib::Gen::gameplay::GetEventType() const
{
    const auto* type = static_cast<const std::int32_t*>(GetAttribute(mission::EventTypeAttribute, sizeof(std::int32_t)));
    return type ? static_cast<RaceType>(*type) : RaceType::None;
}

Attrib::Gen::presetride::presetride(unsigned key) : Instance(address::ConstructPresetRideAttrib, key) {}

unsigned Attrib::Gen::presetride::GetVehicleKey() const
{
    const auto* reference = static_cast<const unsigned*>(GetAttribute(preset::VehicleAttribute, layout::AttribRefSize));
    return reference && reference[0] == preset::VehicleClass ? reference[1] : 0;
}

Attrib::Gen::pvehicle::pvehicle(unsigned key) : Instance(address::ConstructVehicleAttrib, key) {}

unsigned Attrib::Gen::pvehicle::GetFrontendKey() const
{
    return Has(layout::VehicleFrontendKey + sizeof(unsigned))
               ? ReadMemory<unsigned>(m_data + layout::VehicleFrontendKey)
               : 0;
}

Attrib::Gen::frontend::frontend(unsigned key) : Instance(address::ConstructFrontendAttrib, key) {}

unsigned Attrib::Gen::frontend::GetPrice() const
{
    return Has(layout::FrontendPrice + sizeof(unsigned)) ? ReadMemory<unsigned>(m_data + layout::FrontendPrice) : 0;
}
} // namespace NFSMODSDK::UC08
