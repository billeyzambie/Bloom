#pragma once

#include "../../BloomLib/BloomType.h"
#include "../../ConstEnums.h"

class SeedPacket;
class LawnApp;
class PlantType;

//Seed recharge can be any integer, 
//but it's recommended to make it one of these for consistency with vanilla
enum
{
	SEED_RECHARGE_INSTANT = 0,
	SEED_RECHARGE_FAST = 750,
	SEED_RECHARGE_SLOW = 3000,
	SEED_RECHARGE_VERY_SLOW = 5000
};

struct SeedAttributes
{
	int mSunCost = 100;
	int mRefreshTime = SEED_RECHARGE_FAST;	
	OldSeedType mOldSeedType = OldSeedType::SEED_WALLNUT;
};

class BLOOM_API SeedType final : public BloomType
{
  public:
	static constexpr size_t INSTANCE_MAX_SIZE = -1;
	typedef SeedAttributes Attributes;
	PatchHolder<SeedType> *mPatchHolder = nullptr;
	Attributes mAttributeBaseValues;
	Attributes mAttributes;
	const PlantType *mPlantType = nullptr;
	SeedType(
		const std::string &theModName,
		const std::string &theTypeName,
		const Attributes &theAttributes
	);
	operator OldSeedType() const;
	virtual void CopyFrom(const SeedType &theOther);
	void Update(const LawnApp &theLawnApp);
	SeedPacket *Instantiate(void *theBuffer) const;
	SeedPacket *MoveInstance(void *theDestinationBuffer, void *theSourceBuffer) const;

	static const SeedType &FromOldSeedType(int theOldSeedType);
};