#pragma once
#include <NFSMODSDK/Game.MW05/Common.h>

namespace NFSMODSDK::MW05
{
class SmsContext final
{
public:
    static SmsContext Get();
    bool CanQueue() const;
    bool Queue(unsigned id) const;

private:
    explicit SmsContext(native::SmsContext* object) :
        m_object(object)
    {
    }

    native::SmsContext* m_object;
};
} // namespace NFSMODSDK::MW05
