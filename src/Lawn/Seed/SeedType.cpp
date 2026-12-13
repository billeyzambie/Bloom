#include "SeedType.h"

#include "SeedPacket.h"
#include "../../Sexy.TodLib/TodDebug.h"
#include "../Registries.h"

SeedType::SeedType(
	const std::string &theModName,
	const std::string &theTypeName,
	const Attributes &theAttributes
)
	: BloomType(theModName, theTypeName),
	mAttributeBaseValues(theAttributes), mAttributes(theAttributes)
{
}

SeedType::operator OldSeedType() const
{
	int aNumId = GetNumericalId();
	TOD_ASSERT(aNumId <= OldSeedType::SEED_ZOMBIE_IMP, "Unhandled modded SeedType");
	return (OldSeedType)aNumId;
}

void SeedType::CopyFrom(const SeedType &theOther)
{
	mAttributeBaseValues = theOther.mAttributeBaseValues;
	mPlantType = theOther.mPlantType;
}

void SeedType::Update(const LawnApp &theLawnApp)
{
	//goofy
	mAttributes = mAttributeBaseValues;
}

SeedPacket *SeedType::Instantiate(void *theBuffer) const
{
	return new (theBuffer) SeedPacket(*this);
}

SeedPacket *SeedType::MoveInstance(void *theDestinationBuffer, void *theSourceBuffer) const
{
	return new (theDestinationBuffer) SeedPacket(std::move(*reinterpret_cast<SeedPacket *>(theSourceBuffer)));
}

const SeedType &SeedType::FromOldSeedType(int theOldSeedType)
{
	return Registries::SEEDS.GetByNumericalId(theOldSeedType);
}