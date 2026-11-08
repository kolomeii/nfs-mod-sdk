#include <NFSMODSDK/Game.MW05/Frontend/FEngScreenMetadata.h>
#include <NFSMODSDK/Game.MW05/Common.h>
#include <NFSMODSDK/Game.MW05/Frontend/FEngResourceAbi.h>
#include <NFSMODSDK/Game.MW05/MW05.h>

namespace NFSMODSDK::MW05
{
namespace
{
using namespace MW05::abi::feng_resource;
} // namespace
static_assert(sizeof(MW05::FEngScreenConstructorData) == 12);
static_assert(sizeof(MW05::FEngScreenFactoryRecord) == 8);

bool FEngScreenMetadata::IsValid() const
{
    return GameMemory::IsReadable(m_object, kMetadataFactoryRecordOffset + sizeof(void*));
}

MW05::FEngScreenFactoryRecord* FEngScreenMetadata::GetFactory() const
{
    return IsValid() ? MW05::GetField<MW05::FEngScreenFactoryRecord*>(m_object, kMetadataFactoryRecordOffset) : nullptr;
}

void FEngScreenMetadata::SetFactory(MW05::FEngScreenFactoryRecord* factory) const
{
    if (IsValid())
    {
        MW05::GetField<MW05::FEngScreenFactoryRecord*>(m_object, kMetadataFactoryRecordOffset) = factory;
    }
}

native::FrontendScreen* FEngScreenMetadata::GetScreen() const
{
    return IsValid() ? MW05::GetField<native::FrontendScreen*>(m_object, kMetadataScreenOffset) : nullptr;
}

void FEngScreenMetadata::SetScreen(native::FrontendScreen* screen) const
{
    if (IsValid())
    {
        MW05::GetField<native::FrontendScreen*>(m_object, kMetadataScreenOffset) = screen;
    }
}

const char* FEngResourceChunk::GetPackageName() const
{
    const auto* const pChunk = reinterpret_cast<const std::uint8_t*>(m_object);
    if (!GameMemory::IsReadable(pChunk, kResourcePayloadOffset + kPackageNameOffset + 1u) || *reinterpret_cast<const
            std::uint32_t*>(pChunk) != kUncompressedResourceChunk)
    {
        return nullptr;
    }
    const auto* const pPayload = pChunk + kResourcePayloadOffset;
    if (*reinterpret_cast<const std::uint32_t*>(pPayload + kFEngSignatureOffset) != kFEngChunkSignature || *
        reinterpret_cast<const std::uint32_t*>(pPayload + kPackageSignatureOffset) != kPackageHeaderSignature || *
        reinterpret_cast<const std::uint32_t*>(pPayload + kPackageVersionOffset) < kMinimumPackageVersion)
    {
        return nullptr;
    }
    return reinterpret_cast<const char*>(pPayload + kPackageNameOffset);
}
} // namespace NFSMODSDK::MW05
