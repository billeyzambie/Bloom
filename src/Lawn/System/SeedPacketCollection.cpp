#include "SeedPacketCollection.h"
#include "../Registries.h"

SeedPacketCollection::SeedPacketCollection()
{
	Registry<PlantType> &aPlantRegistry = Registries::PLANTS;

	///mPossibleSeeds.reserve(aPlantRegistry.GetNumOfTypes());

	for (const PlantType *aPlantType : aPlantRegistry)
	{
		const SeedType *aSeedType = aPlantType->mBaseSeedType;
		//if (aSeedType)
		//	mPossibleSeeds.emplace_back(*aSeedType);
	}
}

int SeedPacketCollection::RowCount() const
{
	return 0;
	//return mResult.size() / 8;
}

void SeedPacketCollection::Refresh()
{
	
}

const SeedPacket *SeedPacketCollection::operator[](size_t theIndex)
{
	return 0;
	//return mResult[theIndex];
}