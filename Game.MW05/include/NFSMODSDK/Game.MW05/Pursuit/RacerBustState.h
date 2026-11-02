#pragma once
namespace NFSMODSDK::MW05
{
class IVehicle;

// Secondary native interface. Never overlay a C++ vtable or own its lifetime.
class IRacerBustState final
{
public:
    static IRacerBustState Find(const IVehicle& vehicle);
    bool IsValid() const;
    bool CanCommit() const;
    bool IsReady() const;
    bool Commit() const;
    float GetProgress() const;
    bool SetProgress(float progress) const;

private:
    void* m_object = nullptr;
};
} // namespace NFSMODSDK::MW05
