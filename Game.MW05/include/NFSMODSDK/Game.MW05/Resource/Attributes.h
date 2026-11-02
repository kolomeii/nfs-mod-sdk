#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>
#include <array>
#include <cstdint>

namespace NFSMODSDK::MW05
{
class AttributeCollection final
{
public:
    explicit AttributeCollection(native::AttributeCollection* object = nullptr) :
        m_object(object)
    {
    }

    static AttributeCollection Find(std::uint32_t type, std::uint32_t key);
    bool IsValid() const;
    std::uint32_t GetKey() const;

    native::AttributeCollection* GetNativeObject() const
    {
        return m_object;
    }

private:
    native::AttributeCollection* m_object;
};

class AttributeInstance final
{
public:
    explicit AttributeInstance(native::AttributeInstance* object) :
        m_object(object)
    {
    }

    AttributeCollection GetCollection() const;
    bool AssignCollection(AttributeCollection collection) const;
    const std::uint32_t* Get(std::uint32_t key, unsigned index) const;

private:
    native::AttributeInstance* m_object;
};
} // namespace NFSMODSDK::MW05
