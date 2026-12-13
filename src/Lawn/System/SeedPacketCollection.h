#pragma once

#include "../../BloomLib/Bloom.h"
#include "../../BloomLib/InsertionList.h"
#include "../Seed/SeedPacket.h"

class BLOOM_API SeedPacketCollection
{
  private:
  public:
	SeedPacketCollection();
	int RowCount() const;
	void Refresh();
	const SeedPacket *operator[](size_t theIndex);
};