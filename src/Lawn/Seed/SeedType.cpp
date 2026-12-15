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
	//TOD_ASSERT(GetNumericalId() <= OldSeedType::SEED_ZOMBIE_IMP, "Unhandled modded SeedType");
	TOD_ASSERT(mAttributes.mOldSeedType != OldSeedType::SEED_NONE);
	return mAttributes.mOldSeedType;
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
	static std::vector<const SeedType *> aSeedTypes;
	if (aSeedTypes.empty())
	{
		aSeedTypes.resize(OldSeedType::SEED_ZOMBIE_IMP + 1);
		for (const SeedType *aSeedType : Registries::SEEDS)
		{
			if (aSeedType->mResourceId.NamespaceView() == "PVZ")
				aSeedTypes[aSeedType->mAttributes.mOldSeedType] = aSeedType;
		}
	}
	return *aSeedTypes[theOldSeedType];
}