#include "PlantType.h"
#include "Plant.h"
#include "../Sexy.TodLib/TodDebug.h"
#include "../Registries.h"
#include "../Seed/SeedPacket.h"

PlantType::PlantType(
	const std::string &theModName,
	const std::string &theTypeName,
	const Attributes &theAttributes
)
	: BloomType(theModName, theTypeName),
	mAttributeBaseValues(theAttributes), mAttributes(theAttributes)
{
}

PlantType::operator OldSeedType() const
{
	int aNumId = GetNumericalId();
	TOD_ASSERT(aNumId < OldSeedType::NUM_SEED_TYPES, "Unhandled modded PlantType");
	return (OldSeedType)aNumId;
}

void PlantType::CopyFrom(const PlantType &theOther)
{
	mAttributeBaseValues = theOther.mAttributeBaseValues;
	mBaseReanim = theOther.mBaseReanim;
	mBaseSeedType = theOther.mBaseSeedType;
}

void PlantType::MakeSimpleSeedType(const SeedAttributes &theAttributes)
{
	TOD_ASSERT(!mBaseSeedType);
	mBaseSeedType = RegisterTypeOf<SeedPacket>(
		mResourceId.CreateNamespaceString(),
		mResourceId.CreateBarePathString(),
		theAttributes,
		[=](SeedType &theType)
		{
			theType.mPlantType = this;
		}
	);
}

void PlantType::Update(const LawnApp &theLawnApp)
{
	//goofy
	mAttributes = mAttributeBaseValues;
}

Plant *PlantType::Instantiate(void *theBuffer) const
{
	return new (theBuffer) Plant(*this);
}

Plant *PlantType::MoveInstance(void *theDestinationBuffer, void *theSourceBuffer) const
{
	return new (theDestinationBuffer) Plant(std::move(*reinterpret_cast<Plant*>(theSourceBuffer)));
}