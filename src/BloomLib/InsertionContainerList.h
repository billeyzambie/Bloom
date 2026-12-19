#pragma once

#include <vector>
#include <algorithm>
#include <span>
#include <memory>

#include "Bloom.h"
#include "BillFunctional.h"
#include "EventPriority.h"
#include "ListInsertion.h"
//#include "BehaviorTypeList.h"

//struct T
//{
//	ListInsertion<T> mInsertion;
//	bool ExcludeFromSorting() const
//	{
//		return false;
//	}
//};

#include "../Lawn/Seed/SeedPacket.h"

template <class T> class BLOOM_API InsertionContainerList
{
  public:
	struct Insertor
	{
		std::unique_ptr<T> mT;
		ListInsertion<T> mInsertion;
		
		Insertor() = default;
		Insertor(std::unique_ptr<T> theT, ListInsertion<T> theInsertion) 
			: mT(std::move(theT)), mInsertion(theInsertion)
		{
		}

		Insertor(Insertor &&theMoved) noexcept = default;
		Insertor &operator=(Insertor &&theMoved) noexcept = default;

		Insertor(const Insertor &theCopied) 
			: mInsertion(theCopied.mInsertion)
		{
			mT = std::make_unique<T>(*theCopied.mT);
		}
		Insertor &operator=(const Insertor &theCopied)
		{
			mT = std::make_unique<T>(*theCopied.mT);
			mInsertion = theCopied.mInsertion;

			return *this;
		}
	};

  private:
	std::vector<Insertor> mInsertors;
	std::vector<T *> mResult;
	int mTabSize;

  public:
	InsertionContainerList(int theTabSize = 8)
		: mTabSize(theTabSize)
	{
		mInsertors.reserve(theTabSize);
		mResult.reserve(theTabSize);
	}
	T &Add(const T::Type &theType, const ListInsertion<T> &theInsertion = {})
	{
		T *aT = new T(theType);
		mInsertors.emplace_back(std::unique_ptr<T>{aT}, theInsertion);
		return *aT;
	}
	void Clear()
	{
		mInsertors.clear();
	}
	size_t GetResultSize()
	{
		return mResult.size();
	}
	bool IsEmpty()
	{
		return mResult.empty();
	}
	std::span<T *const> GetResult()
	{
		return mResult;
	}
	T *const *begin()
	{
		return mResult.size() ? &mResult[0] : nullptr;
	}
	T *const *end()
	{
		return mResult.size() ? &mResult[mResult.size() - 1] + 1 : nullptr;
	}
	void Refresh()
	{
		std::stable_sort(mInsertors.begin(), mInsertors.end(), [](const Insertor &theInsertor, const Insertor &theOtherInsertor) {
			return theInsertor.mInsertion.mPriority > theOtherInsertor.mInsertion.mPriority;
		});

		mResult.clear();
		mResult.reserve(mInsertors.size());

		for (const Insertor &anInsertor : mInsertors)
		{
			if (!anInsertor.mT->IsUnlocked())
				continue;

			const ListInsertion<T> &anInsertion = anInsertor.mInsertion;

			T *aT = anInsertor.mT.get();

			switch (anInsertion.mType)
			{
			case ListInsertionType::FIRST:
			{
				mResult.insert(mResult.begin(), aT);
				break;
			}

			case ListInsertionType::AFTER: 
			{
				auto anIterator = std::find_if(mResult.begin(), mResult.end(), [&](const T *theT) {
					return theT == anInsertion.mT; 
				});
				if (anIterator != mResult.end())
					mResult.insert(anIterator + 1, aT);
				else
					mResult.push_back(aT);
				break;
			}

			case ListInsertionType::AFTER_PREDICATE:
			{
				auto anIterator = std::find_if(mResult.begin(), mResult.end(), [&](const T *theT) {
					return anInsertion.mPredicate(*theT); 
				});
				if (anIterator != mResult.end())
					mResult.insert(anIterator + 1, aT);
				else
					mResult.push_back(aT);
				break;
			}

			case ListInsertionType::BEFORE:
			{
				auto anIterator = std::find_if(mResult.begin(), mResult.end(), [&](const T *theT) {
					return theT == anInsertion.mT; 
				});
				if (anIterator != mResult.end())
					mResult.insert(anIterator, aT);
				else
					mResult.push_back(aT);
				break;
			}

			case ListInsertionType::BEFORE_PREDICATE:
			{
				auto anIterator = std::find_if(mResult.begin(), mResult.end(), [&](const T *theT) {
					return anInsertion.mPredicate(*theT); 
				});
				if (anIterator != mResult.end())
					mResult.insert(anIterator, aT);
				else
					mResult.push_back(aT);
				break;
			}

			case ListInsertionType::LAST: 
			{
				mResult.push_back(aT);
				break;
			}

			}
		}

	}
};