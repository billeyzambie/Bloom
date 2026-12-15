#pragma once

#include "../../BloomLib/BloomType.h"

#include "../../ConstEnums.h"

class Plant;
class LawnApp;
class ReanimationType;
class SeedType;
struct SeedAttributes;

struct PlantAttributes
{
	int mWidth = 80;
	int mHeight = 80;
	int mMaxHealth = 300;
	int mLaunchRate = 150;
	bool mIsFlying : 1 = false;
	bool mIsAquatic : 1 = false;
};

class BLOOM_API PlantType final : public BloomType
{
  public:
	static constexpr size_t INSTANCE_MAX_SIZE = -1;
	PatchHolder<PlantType> *mPatchHolder = nullptr;
	typedef PlantAttributes Attributes;
	Attributes mAttributeBaseValues;
	Attributes mAttributes;
	const ReanimationType *mBaseReanim = nullptr;
	const SeedType *mBaseSeedType = nullptr;
	PlantType(
		const std::string &theModName,
		const std::string &theTypeName,
		const Attributes &theAttributes
	);
	operator OldSeedType() const;
	virtual void CopyFrom(const PlantType &theOther);
	void Update(const LawnApp &theLawnApp);
	void MakeSimpleSeedType(const SeedAttributes &theAttributes);
	Plant *Instantiate(void *theBuffer) const;
	Plant *MoveInstance(void *theDestinationBuffer, void *theSourceBuffer) const;
};