#pragma once

#include "../BloomLib/BloomType.h"
#include "../BloomLib/EventList.h"
#include "../BloomLib/ListInsertion.h"

class LawnApp;
class PlayerInfo;
class StoreScreen;

class BLOOM_API StoreItemGroup final : public BloomType
{
  public:
	typedef StoreItemGroup Type;
	typedef Type RegistryType;
	template <class T> using TypeT = Type;

	struct Attributes
	{
		bool mUnavailable = false;
		int mUnlockLevel = 1;
	};
	struct ModifierContext
	{
		const StoreItemGroup &mStoreItemGroupType;
		const LawnApp &mLawnApp;
		const PlayerInfo &mPlayerInfo;
		Attributes &mAttributes;
	};
	PatchHolder<StoreItemGroup> *mPatchHolder = nullptr;
	Attributes mAttributeBaseValues;
	Attributes mAttributes;
	EventList<ModifierContext> mModifiers;
	ListInsertion<StoreItemGroup> mInsertion;
	StoreItemGroup(
		const std::string &theModName, const std::string &theTypeName,
		const Attributes &theAttributes = {}
	);
	virtual void CopyFrom(const StoreItemGroup &theOther);
	void Update(const LawnApp &theLawnApp);
	bool ExcludeFromSorting() const;
	ListInsertion<StoreItemGroup> GetInsertion() const;
};

typedef StoreItemGroup::Attributes StoreItemGroupAttributes;
typedef StoreItemGroup::ModifierContext StoreItemGroupModifierContext;