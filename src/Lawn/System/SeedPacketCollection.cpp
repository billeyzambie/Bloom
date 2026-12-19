#include "SeedPacketCollection.h"
#include "../Registries.h"
#include "../System/PlayerInfo.h"
#include "../StoreItem/Behaviors/SeedPacketStoreItemBehavior.h"
#include "../Actor/Plant.h"
#include "../Actor/PlantTypes.h"
#include "../../LawnApp.h"

SeedPacketCollection::SeedPacketCollection(LawnApp *theLawnApp) 
	: mLawnApp(theLawnApp)
{
}

void SeedPacketCollection::Reset()
{
	mGroups.clear();
	mResult.clear();

	mGroups.resize(3);

	//eventually seed packet groups will have behaviors and registries
	SeedPacketGroup &anAdventureGroup = mGroups[0];
	SeedPacketGroup &aStoreNonUpgradeGroup = mGroups[1];
	SeedPacketGroup &aStoreUpgradeGroup = mGroups[2];

	for (int i = 0; i < NUM_LEVELS; i++)
	{
		OldSeedType anOldSeedType = mLawnApp->GetAwardSeedForLevel(i);
		if (anOldSeedType == OldSeedType::SEED_NONE)
			continue;
		anAdventureGroup.mSeedPackets.Add(SeedType::FromOldSeedType(anOldSeedType));
	}

	for (StoreItem &aStoreItem : mLawnApp->mPlayerInfo->mStoreItemData)
	{
		for (StoreItemBehavior &aBehavior : aStoreItem.mBehaviors.Get())
		{
			//dynamic cast will be replaced by class tags eventually
			auto *aPacketBehavior = dynamic_cast<SeedPacketStoreItemBehavior *>(&aBehavior);
			if (aPacketBehavior)
			{
				OldSeedType anOldSeedType 
					= static_cast<const SeedPacketStoreItemBehaviorType &>(
						aPacketBehavior->mType
					).mSeedType;

				if (Plant::IsUpgrade(PlantTypes::FromOldSeedType(anOldSeedType)))
					aStoreUpgradeGroup.mSeedPackets.Add(SeedType::FromOldSeedType(anOldSeedType));
				else if (anOldSeedType != OldSeedType::SEED_IMITATER)
					aStoreNonUpgradeGroup.mSeedPackets.Add(SeedType::FromOldSeedType(anOldSeedType));

				break;
			}
		}
	}

	Refresh();
}

int SeedPacketCollection::RowCount() const
{
	return mResult.size() / 8;
}

void SeedPacketCollection::Refresh()
{
	mResult.clear();

	for (SeedPacketGroup &aGroup : mGroups)
	{
		aGroup.mSeedPackets.Refresh();

		for (SeedPacket *aPacket : aGroup.mSeedPackets)
		{
			mResult.push_back(aPacket);
		}

		int aRemainder = aGroup.mSeedPackets.GetResultSize() % 8;
		if (aRemainder) for (int i = 0; i < 8 - aRemainder; i++)
		{
			mResult.push_back(nullptr);
		}
	}

	for (size_t i = 0; i < mResult.size(); i++)
	{	
		SeedPacket *aSeedPacket = mResult[i];

		if (!aSeedPacket)
			continue;

		aSeedPacket->mX = i % 8 * 52;
		aSeedPacket->mY = i / 8 * 78;
	}
}

std::span<SeedPacket *const> SeedPacketCollection::GetResult()
{
	return mResult;
}