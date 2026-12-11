#ifndef __CURSOROBJECT_H__
#define __CURSOROBJECT_H__

#include "GameObject.h"
#include "../BloomLib/Handle.h"

class SeedPacket;

class CursorObject : public GameObject
{
  public:
	OldSeedType mType;
	OldSeedType mImitaterType;
	CursorType mCursorType;
	Handle<SeedPacket> mSeedPacket;
	CoinID mCoinID;
	PlantID mGlovePlantID;
	PlantID mDuplicatorPlantID;
	PlantID mCobCannonPlantID;
	int mHammerDownCounter;
	ReanimationID mReanimCursorID;

  public:
	CursorObject();

	/// @brief Update the object
	void Update();
	/// @brief Draw the object
	void Draw(Graphics *g);
	/// @brief Destroy the object, it can't be used after this
	void Die();
};

class CursorPreview : public GameObject
{
  public:
	int mGridX;
	int mGridY;

  public:
	CursorPreview();

	/// @brief Update the preview
	void Update();
	/// @brief Draw the preview
	void Draw(Graphics *g);
};

#endif
