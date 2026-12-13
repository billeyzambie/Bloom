#pragma once

#include "InsertionList.h"
#include "Registry.h"


//struct T
//{
//	ListInsertion<T> mInsertion;
//	const GroupT *mGroup;
//	bool ExcludeFromSorting() const
//	{
//		return false;
//	}
//	int GetNumericalId() const
//	{
//		return 0;
//	}
//};
//
//struct GroupT
//{
//	ListInsertion<T> mInsertion;
//	bool ExcludeFromSorting() const
//	{
//		return false;
//	}
//	int GetNumericalId() const
//	{
//		return 0;
//	}
//};

template <class GroupT, class T> class InsertionListGroup
{
  private:
	InsertionList<GroupT> mGroups;
	std::vector<const T *> mResult;
	std::vector<int> mFirstPageByGroup;

  public:
	InsertionListGroup()
	{
		for (const GroupT *aGroup : *Registry<GroupT>::gInstance)
		{
			mGroups.Add(aGroup);
		}
		mFirstPageByGroup.resize(Registry<GroupT>::gInstance->GetNumOfTypes() + 1);
	}
	int PageCount() const
	{
		return mResult.size() / 8;
	}
	int GetFirstPageOf(const GroupT &theGroup) const
	{
		return mFirstPageByGroup[theGroup.GetNumericalId()];
	}
	int GetFirstPageOfNullGroup() const
	{
		return mFirstPageByGroup[Registry<GroupT>::gInstance->GetNumOfTypes()];
	}
	int GetFirstPageOf(const GroupT *theGroup) const
	{
		if (theGroup)
			return GetFirstPageOf(*theGroup);
		else
			return GetFirstPageOfNullGroup();
	}
	int GetFirstPageOf(const RegistryHolder<GroupT> &theGroup) const
	{
		return GetFirstPageOf(theGroup.Get());
	}
	void Refresh()
	{
		mResult.clear();
		mResult.reserve(Registry<T>::gInstance->GetNumOfTypes());

		mGroups.Refresh();

		std::vector<InsertionList<T>> aTsByGroup;

		int aNumOfGroupsInRegistry = Registry<GroupT>::gInstance->GetNumOfTypes();

		aTsByGroup.resize(aNumOfGroupsInRegistry + 1);

		for (const T *aT : *Registry<T>::gInstance)
		{
			const GroupT *aGroup = aT->mGroup;
			if (aGroup)
				aTsByGroup[aGroup->GetNumericalId()].Add(aT);
			else
				aTsByGroup[aNumOfGroupsInRegistry].Add(aT);
		}

		for (const GroupT *aGroup : mGroups)
		{
			int aNumId = aGroup->GetNumericalId();

			mFirstPageByGroup[aNumId] = mResult.size() / 8;

			InsertionList<T> &aList = aTsByGroup[aNumId];
			aList.Refresh();

			if (!aList.IsEmpty()) for (const T *aT : aList)
			{
				mResult.push_back(aT);
			}
			int aRemainder = aList.GetResultSize() % 8;
			if (aRemainder)
			{
				for (int i = 0; i < 8 - aRemainder; i++)
					mResult.push_back(nullptr);
			}
		}

		mFirstPageByGroup[aNumOfGroupsInRegistry] = mResult.size() / 8;
		InsertionList<T> &aList = aTsByGroup[aNumOfGroupsInRegistry];
		aList.Refresh();

		if (!aList.IsEmpty()) for (const T *aT : aList)
		{
			mResult.push_back(aT);
		}
		int aRemainder = aList.GetResultSize() % 8;
		if (aRemainder)
		{
			for (int i = 0; i < 8 - aRemainder; i++)
				mResult.push_back(nullptr);
		}
	}
	const T *operator[](size_t theIndex)
	{
		return mResult[theIndex];
	}
};