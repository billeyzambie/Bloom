#include "Handle.h"

#include "../Lawn/Board.h"
#include "../LawnApp.h"

Board *HandleGetBoard()
{
	return gLawnApp->mBoard;
}

int HandleDataArrayGetID(Plant &theT)
{
	return gLawnApp->mBoard->mPlants.DataArrayGetID(&theT);
}

template <> Plant *HandleDataArrayGet(int theId, Board *theBoard)
{
	return theBoard->mPlants.DataArrayTryToGet(theId);
}

int HandleDataArrayGetID(Zombie &theT)
{
	return gLawnApp->mBoard->mZombies.DataArrayGetID(&theT);
}

template <> Zombie *HandleDataArrayGet(int theId, Board *theBoard)
{
	return theBoard->mZombies.DataArrayTryToGet(theId);
}

int HandleDataArrayGetID(Projectile &theT)
{
	return gLawnApp->mBoard->mProjectiles.DataArrayGetID(&theT);
}

template <> Projectile *HandleDataArrayGet(int theId, Board *theBoard)
{
	return theBoard->mProjectiles.DataArrayTryToGet(theId);
}

int HandleDataArrayGetID(SeedPacket &theT)
{
	return gLawnApp->mBoard->mSeedPackets.DataArrayGetID(&theT);
}

template <> SeedPacket *HandleDataArrayGet(int theId, Board *theBoard)
{
	return theBoard->mSeedPackets.DataArrayTryToGet(theId);
}

SeedPacket &HandleDataArrayAlloc(const SeedType &theType)
{
	return *gLawnApp->mBoard->mSeedPackets.DataArrayAlloc(theType);
}