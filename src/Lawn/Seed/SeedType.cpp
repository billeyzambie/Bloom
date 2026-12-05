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
	mFile = {
		mResourceId.NamespaceView(),
		"reanim/" + mResourceId.CreateBarePathString() + ".reanim"
	};
}

SeedType::operator OldSeedType() const
{
	int aNumId = GetNumericalId();
	TOD_ASSERT(aNumId < OldSeedType::NUM_SEED_TYPES, "Unhandled modded SeedType");
	return (OldSeedType)aNumId;
}

void SeedType::CopyFrom(const SeedType &theOther)
{
	mAttributeBaseValues = theOther.mAttributeBaseValues;
	mFile = theOther.mFile;
	mNoAtlas = theOther.mNoAtlas;
	mPlantHasSeparateHead = theOther.mPlantHasSeparateHead;
}

void SeedType::Update(const LawnApp &theLawnApp)
{
	//goofy
	mAttributes = mAttributeBaseValues;
}

SeedPacket *SeedType::Instantiate(void *theBuffer) const
{
	return nullptr;
	//return new (theBuffer) SeedPacket(*this);
}

SeedPacket *SeedType::MoveInstance(void *theDestinationBuffer, void *theSourceBuffer) const
{
	return nullptr;
	//return new (theDestinationBuffer) SeedPacket(std::move(*reinterpret_cast<SeedPacket *>(theSourceBuffer)));
}

const SeedType &SeedType::FromOldSeedType(int theOldSeedType)
{
	return Registries::SEEDS.GetByNumericalId(theOldSeedType);
}