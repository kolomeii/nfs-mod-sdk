#pragma once

#include <NFSMODSDK/Game.UC08/Vehicle/CarTypes.h>
#include <NFSMODSDK/Game.UC08/Frontend/MenuTree.h>
#include <NFSMODSDK/Game.UC08/Layouts.h>
#include <NFSMODSDK/Game.UC08/Race/RaceType.h>
#include <cstdint>
#include <NFSMODSDK/Game.UC08/Frontend/FEObject.h>

namespace NFSMODSDK::UC08
{
namespace Attrib
{
class Instance
{
public:
    ~Instance();
    Instance(const Instance&) = delete;
    Instance& operator=(const Instance&) = delete;
    bool Has(std::size_t bytes) const;

protected:
    Instance(std::uintptr_t constructor, unsigned key);
    explicit Instance(const void* collection);
    static const void* FindCollection(unsigned classKey, unsigned key);
    const void* GetAttribute(unsigned key, std::size_t bytes, unsigned index = 0) const;
    void* m_collection = nullptr;
    unsigned char* m_data = nullptr;
    unsigned m_words[2]{};
};
namespace Gen
{
class gameplay final : public Instance
{
public:
    explicit gameplay(unsigned key);
    NFSMODSDK::UC08::RaceType GetEventType() const;
};
class presetride final : public Instance
{
public:
    explicit presetride(unsigned key);
    unsigned GetVehicleKey() const;
};
class pvehicle final : public Instance
{
public:
    explicit pvehicle(unsigned key);
    unsigned GetFrontendKey() const;
};
class frontend final : public Instance
{
public:
    explicit frontend(unsigned key);
    unsigned GetPrice() const;
};
} // namespace Gen
static_assert(sizeof(Instance) == NFSMODSDK::UC08::layout::AttribInstanceSize);
static_assert(sizeof(Gen::gameplay) == NFSMODSDK::UC08::layout::AttribInstanceSize);
static_assert(sizeof(Gen::pvehicle) == NFSMODSDK::UC08::layout::AttribInstanceSize);
static_assert(sizeof(Gen::frontend) == NFSMODSDK::UC08::layout::AttribInstanceSize);
static_assert(sizeof(Gen::presetride) == NFSMODSDK::UC08::layout::AttribInstanceSize);
} // namespace Attrib
} // namespace NFSMODSDK::UC08
