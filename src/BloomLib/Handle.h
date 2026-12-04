#pragma once

#include "Bloom.h"
#include "../Sexy.TodLib/TodDebug.h"

class Plant;
class Zombie;
class Projectile;
class SeedPacket;
class SeedType;

template <class T> T *HandleDataArrayGet(int theId) = delete;

BLOOM_API int HandleDataArrayGetID(Plant &theT);
template <> BLOOM_API Plant *HandleDataArrayGet<Plant>(int theId);

BLOOM_API int HandleDataArrayGetID(Zombie &theT);
template <> BLOOM_API Zombie *HandleDataArrayGet<Zombie>(int theId);

BLOOM_API int HandleDataArrayGetID(Projectile &theT);
template <> BLOOM_API Projectile *HandleDataArrayGet<Projectile>(int theId);

BLOOM_API int HandleDataArrayGetID(SeedPacket &theT);
template <> BLOOM_API SeedPacket *HandleDataArrayGet<SeedPacket>(int theId);
BLOOM_API SeedPacket &HandleDataArrayAlloc(const SeedType &theType);

template <class T> struct Handle
{
  private:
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
		return HandleDataArrayGet<T>(mId);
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