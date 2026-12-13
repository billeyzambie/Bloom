#pragma once

#include "Handle.h"

template <class T> struct OwnedHandle
{
  private:
	Board *mBoard = HandleGetBoard();
	int mId = 0;

  public:
	OwnedHandle() = default;
	OwnedHandle(const T::Type &theType) 
		: mId(HandleDataArrayGetID(HandleDataArrayAlloc(theType)))
	{
	}
	OwnedHandle(const OwnedHandle &theCopied) = delete;
	OwnedHandle &operator=(const OwnedHandle &theCopied) = delete;
	OwnedHandle(OwnedHandle &&theMoved)
	{
		mId = theMoved.mId;
		theMoved.mId = 0;
	}
	OwnedHandle &operator=(OwnedHandle &&theMoved)
	{
		if (this == &theMoved)
			return *this;
		T *aT = TryGet();
		if (aT)
			aT->Die();
		mId = theMoved.mId;
		theMoved.mId = 0;
		return *this;
	}
	~OwnedHandle()
	{
		T *aT = TryGet();
		if (aT)
			aT->Die();
	}
	/// <summary>
	/// !IsNull() does not imply TryGet() != nullptr.
	/// The handled object could also be dead.
	/// </summary>
	bool IsNull()
	{
		return mId == 0;
	}
	/// <returns>nullptr if the Hander is null or the handled object is dead. 
	/// Returns a pointer to the handled object otherwise.</returns>
	T *TryGet()
	{
		Board *aBoard = HandleGetBoard();
		if (aBoard)
			mBoard = aBoard;
		return HandleDataArrayGet<T>(mId, mBoard);
	}
	T &Get()
	{
		T *aResult = TryGet();
		TOD_ASSERT(aResult);
		return *aResult;
	}
	T *operator->()
	{
		T *aResult = TryGet();
		TOD_ASSERT(aResult);
		return aResult;
	}
	operator T *()
	{
		return TryGet();
	}
	operator T &()
	{
		return Get();
	}
};