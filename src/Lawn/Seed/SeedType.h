#pragma once

#include "../../BloomLib/BloomType.h"
#include "../ConstEnums.h"

class SeedPacket;
class LawnApp;

class BLOOM_API SeedType final : public BloomType
{
  public:
	static constexpr size_t INSTANCE_MAX_SIZE = -1;
	struct Attributes
	{
	};
	PatchHolder<SeedType> *mPatchHolder = nullptr;
	Attributes mAttributeBaseValues;
	Attributes mAttributes;
	ResourcePath mFile;
	bool mNoAtlas = false;
	bool mPlantHasSeparateHead = false;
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

	static const SeedType &FromOldSeedType(OldSeedType theOldSeedType);
};

typedef SeedType::Attributes SeedPacketAttributes;