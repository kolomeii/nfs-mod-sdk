#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>

namespace NFSMODSDK::MW05
{
// Simulation activity is unrelated to career GActivity/script events.
// Objects and intrusive nodes are borrowed for the current callback only.
class Attachable final
{
public:
    static bool IsUsableObject(native::SimInterface* object);
    static Attachable Resolve(native::SimInterface* object);

    native::SimAttachable* GetNativeObject() const
    {
        return m_object;
    }

private:
    explicit Attachable(native::SimAttachable* object) :
        m_object(object)
    {
    }

    native::SimAttachable* m_object;
};

class SimActivity final
{
public:
    explicit SimActivity(native::IActivity* activity) :
        m_activity(activity)
    {
    }

    bool Contains(Attachable object) const;
    bool Attach(native::SimInterface* object) const;
    bool Detach(native::SimInterface* object) const;

private:
    native::IActivity* m_activity;
};
} // namespace NFSMODSDK::MW05
