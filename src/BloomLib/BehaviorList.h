#pragma once

#include <array>
#include <vector>
#include <type_traits>

#include "PolymorphicWrapper.h"
#include "BehaviorTypeList.h"
#include "RegistryTypeHolder.h"
//#include "../Lawn/Projectile/ProjectileBehavior.h"

template <class T> class BehaviorList
{
  private:
	//Better way that doesn't use heap allocation maybe later
	std::vector<PolymorphicWrapper<T>> mBehaviors;
  
  public:
	BehaviorList() = default;
	BehaviorList(const BehaviorList &theCopied) = delete;
	BehaviorList(BehaviorList &&theMoved) noexcept = default;
	BehaviorList &operator=(const BehaviorList &theCopied) = delete;
	BehaviorList &operator=(BehaviorList &&theMoved) noexcept = default;
	void Initialize(const T::Owner::Type &theOwnerType)
	{
		TOD_ASSERT(mBehaviors.empty());
		mBehaviors.resize(theOwnerType.mBehaviors.GetBehaviorTypes().size());
		for (size_t i = 0; i < mBehaviors.size(); i++)
		{
			const T::Type *aType = theOwnerType.mBehaviors.GetBehaviorTypes()[i];
			mBehaviors[i].Initialize(*aType);
		}
	}
	std::span<PolymorphicWrapper<T>> Get()
	{
		return mBehaviors;
	}
	T *Get(const T::Type &theType)
	{
		for (auto &aBehavior : mBehaviors)
		{
			if (aBehavior->mType == theType)
				return &*aBehavior;
		}
		return nullptr;
	}
	template <class S, template <class> class TypeOfS>
	S *Get(const TypeOfS<S> &theType)
	{
		for (auto &aBehavior : mBehaviors)
		{
			if (aBehavior->mType == theType)
				return static_cast<S *>(&*aBehavior);
		}
		return nullptr;
	}
	template <class S> S *Get(
		const RegistryTypeHolder<S, typename T::Type> &theType
	)
	{
		return Get<S>(theType.Get());
	}
	//template <class S> S *Get(const TypeOf<S> &theType)
	//{
	//	for (auto &aBehavior : mBehaviors)
	//	{
	//		if (aBehavior->mType == theType)
	//			return static_cast<S *>(&*aBehavior);
	//	}
	//	return nullptr;
	//}

	template <class ContextT> void Fire(void (T::*theFunction)(ContextT &), ContextT &theContext)
	{
		for (auto &aBehavior : mBehaviors)
		{
			if constexpr (requires() { theContext.mCanceled; })
			{
				if (theContext.mCanceled)
					return;
			}
			(aBehavior->*theFunction)(theContext);
		}
	}
};