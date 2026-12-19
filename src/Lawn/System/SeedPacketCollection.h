#pragma once

#include "../../BloomLib/Bloom.h"
#include "../../BloomLib/InsertionContainerList.h"
#include "../Seed/SeedPacket.h"

class LawnApp;

struct SeedPacketGroup
{
	InsertionContainerList<SeedPacket> mSeedPackets;
};

class BLOOM_API SeedPacketCollection
{
  private:
	std::vector<SeedPacketGroup> mGroups;
	std::vector<SeedPacket *> mResult;

  public:
	LawnApp *mLawnApp;

	SeedPacketCollection(LawnApp *theLawnApp);
	void Reset();
	int RowCount() const;
	void Refresh();
	std::span<SeedPacket *const> GetResult();
};