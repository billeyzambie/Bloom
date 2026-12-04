#include "Handle.h"

#include "../Lawn/Board.h"
#include "../LawnApp.h"

int HandleDataArrayGetID(Plant &theT)
{
	return gLawnApp->mBoard->mPlants.DataArrayGetID(&theT);
}

template <> Plant *HandleDataArrayGet(int theId)
{
	return gLawnApp->mBoard->mPlants.DataArrayTryToGet(theId);
}

int HandleDataArrayGetID(Zombie &theT)
{
	return gLawnApp->mBoard->mZombies.DataArrayGetID(&theT);
}

template <> Zombie *HandleDataArrayGet(int theId)
{
	return gLawnApp->mBoard->mZombies.DataArrayTryToGet(theId);
}

int HandleDataArrayGetID(Projectile &theT)
{
	return gLawnApp->mBoard->mProjectiles.DataArrayGetID(&theT);
}

template <> Projectile *HandleDataArrayGet(int theId)
{
	return gLawnApp->mBoard->mProjectiles.DataArrayTryToGet(theId);
}

int HandleDataArrayGetID(SeedPacket &theT)
{
	return gLawnApp->mBoard->mSeedPackets.DataArrayGetID(&theT);
}

SeedPacket &HandleDataArrayAlloc(const SeedType &theType)
{
	return *gLawnApp->mBoard->mSeedPackets.DataArrayAlloc(theType);
}

template <> SeedPacket *HandleDataArrayGet(int theId)
{
	return gLawnApp->mBoard->mSeedPackets.DataArrayTryToGet(theId);
}