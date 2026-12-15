#include "SeedTypes.h"
#include "SeedPacket.h"
#include "../Registries.h"

namespace SeedTypes
{

const auto &BEGHOULED_BUTTON_SHUFFLE = RegisterTypeOf<SeedPacket>(
	"PVZ", "BEGHOULED_BUTTON_SHUFFLE",
	{
		.mSunCost = 100,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_BEGHOULED_BUTTON_SHUFFLE
	}
);

const auto &BEGHOULED_BUTTON_CRATER = RegisterTypeOf<SeedPacket>(
	"PVZ", "BEGHOULED_BUTTON_CRATER",
	{
		.mSunCost = 200,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_BEGHOULED_BUTTON_CRATER
	}
);

const auto &SLOT_MACHINE_SUN = RegisterTypeOf<SeedPacket>(
	"PVZ", "SLOT_MACHINE_SUN",
	{
		.mSunCost = 0,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_SLOT_MACHINE_SUN
	}
);

const auto &SLOT_MACHINE_DIAMOND = RegisterTypeOf<SeedPacket>(
	"PVZ", "SLOT_MACHINE_DIAMOND",
	{
		.mSunCost = 0,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_SLOT_MACHINE_DIAMOND
	}
);

const auto &ZOMBIQUARIUM_SNORKEL = RegisterTypeOf<SeedPacket>(
	"PVZ", "ZOMBIQUARIUM_SNORKEL",
	{
		.mSunCost = 100,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_ZOMBIQUARIUM_SNORKLE
	}
);

const auto &ZOMBIQUARIUM_TROPHY = RegisterTypeOf<SeedPacket>(
	"PVZ", "ZOMBIQUARIUM_TROPHY",
	{
		.mSunCost = 1000,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_ZOMBIQUARIUM_TROPHY
	}
);

const auto &BASIC_ZOMBIE = RegisterTypeOf<SeedPacket>(
	"PVZ", "BASIC_ZOMBIE",
	{
		.mSunCost = 50,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_ZOMBIE_NORMAL
	}
);

const auto &CONEHEAD_ZOMBIE = RegisterTypeOf<SeedPacket>(
	"PVZ", "CONEHEAD_ZOMBIE",
	{
		.mSunCost = 75,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_ZOMBIE_TRAFFIC_CONE
	}
);

const auto &POLE_VAULTER_ZOMBIE = RegisterTypeOf<SeedPacket>(
	"PVZ", "POLE_VAULTER_ZOMBIE",
	{
		.mSunCost = 75,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_ZOMBIE_POLEVAULTER
	}
);

const auto &BUCKETHEAD_ZOMBIE = RegisterTypeOf<SeedPacket>(
	"PVZ", "BUCKETHEAD_ZOMBIE",
	{
		.mSunCost = 125,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_ZOMBIE_PAIL
	}
);

const auto &LADDER_ZOMBIE = RegisterTypeOf<SeedPacket>(
	"PVZ", "LADDER_ZOMBIE",
	{
		.mSunCost = 150,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_ZOMBIE_LADDER
	}
);

const auto &DIGGER_ZOMBIE = RegisterTypeOf<SeedPacket>(
	"PVZ", "DIGGER_ZOMBIE",
	{
		.mSunCost = 125,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_ZOMBIE_DIGGER
	}
);

const auto &BUNGEE_ZOMBIE = RegisterTypeOf<SeedPacket>(
	"PVZ", "BUNGEE_ZOMBIE",
	{
		.mSunCost = 125,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_ZOMBIE_BUNGEE
	}
);

const auto &FOOTBALL_ZOMBIE = RegisterTypeOf<SeedPacket>(
	"PVZ", "FOOTBALL_ZOMBIE",
	{
		.mSunCost = 175,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_ZOMBIE_FOOTBALL
	}
);

const auto &BALLOON_ZOMBIE = RegisterTypeOf<SeedPacket>(
	"PVZ", "BALLOON_ZOMBIE",
	{
		.mSunCost = 150,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_ZOMBIE_BALLOON
	}
);

const auto &SCREEN_DOOR_ZOMBIE = RegisterTypeOf<SeedPacket>(
	"PVZ", "SCREEN_DOOR_ZOMBIE",
	{
		.mSunCost = 100,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_ZOMBIE_SCREEN_DOOR
	}
);

const auto &ZOMBONI = RegisterTypeOf<SeedPacket>(
	"PVZ", "ZOMBONI",
	{
		.mSunCost = 175,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_ZOMBONI
	}
);

const auto &POGO_ZOMBIE = RegisterTypeOf<SeedPacket>(
	"PVZ", "POGO_ZOMBIE",
	{
		.mSunCost = 200,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_ZOMBIE_POGO
	}
);

const auto &DANCER_ZOMBIE = RegisterTypeOf<SeedPacket>(
	"PVZ", "DANCER_ZOMBIE",
	{
		.mSunCost = 350,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_ZOMBIE_DANCER
	}
);

const auto &GARGANTUAR = RegisterTypeOf<SeedPacket>(
	"PVZ", "GARGANTUAR",
	{
		.mSunCost = 300,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_ZOMBIE_GARGANTUAR
	}
);

const auto &IMP = RegisterTypeOf<SeedPacket>(
	"PVZ", "IMP",
	{
		.mSunCost = 50,
		.mRefreshTime = SEED_RECHARGE_INSTANT,
		.mOldSeedType = OldSeedType::SEED_ZOMBIE_IMP
	}
);

} // namespace SeedTypes