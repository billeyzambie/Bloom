#pragma once

#include "Bloom.h"
#include "../Sexy.TodLib/TodDebug.h"

class Board;

class Plant;
class Zombie;
class Projectile;
class SeedPacket;
class SeedType;

BLOOM_API Board *HandleGetBoard();

template <class T> T *HandleDataArrayGet(int theId, Board *theBoard) = delete;

BLOOM_API int HandleDataArrayGetID(Plant &theT);
template <> BLOOM_API Plant *HandleDataArrayGet<Plant>(int theId, Board *theBoard);

BLOOM_API int HandleDataArrayGetID(Zombie &theT);
template <> BLOOM_API Zombie *HandleDataArrayGet<Zombie>(int theId, Board *theBoard);

BLOOM_API int HandleDataArrayGetID(Projectile &theT);
template <> BLOOM_API Projectile *HandleDataArrayGet<Projectile>(int theId, Board *theBoard);

BLOOM_API int HandleDataArrayGetID(SeedPacket &theT);
BLOOM_API SeedPacket &HandleDataArrayAlloc(const SeedType &theType);
template <> BLOOM_API SeedPacket *HandleDataArrayGet<SeedPacket>(int theId, Board *theBoard);

template <class T> struct Handle
{
  private:
	Board *mBoard = HandleGetBoard();
	int mId = 0;

  public:
	Handle() = default;
	Handle(T &theT) 
		: mId(HandleDataArrayGetID(theT))
	{
	}
	/// <summary>
	/// !IsNull() does not imply TryGet() != nullptr.
	/// The handler could also be dead.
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