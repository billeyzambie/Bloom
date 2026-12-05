#include "PlantTypes.h"
#include "Plant.h"
#include "../Registries.h"
#include "../../Sexy.TodLib/Reanimation/ReanimationTypes.h"

namespace PlantTypes
{

const auto &PEASHOOTER = RegisterTypeOf<Plant>(
	"PVZ", "PEASHOOTER",
	{
		.mLaunchRate = 150
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::PEASHOOTER;
		theType.MakeSimpleSeedType({
			.mSunCost = 100,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &SUNFLOWER = RegisterTypeOf<Plant>(
	"PVZ", "SUNFLOWER",
	{
		.mLaunchRate = 2500
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::SUNFLOWER;
		theType.MakeSimpleSeedType({
			.mSunCost = 50,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &CHERRY_BOMB = RegisterTypeOf<Plant>(
	"PVZ", "CHERRY_BOMB",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::CHERRY_BOMB;
		theType.MakeSimpleSeedType({
			.mSunCost = 150,
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW
		});
	}
);

const auto &WALL_NUT = RegisterTypeOf<Plant>(
	"PVZ", "WALL_NUT",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::WALL_NUT;
		theType.MakeSimpleSeedType({
			.mSunCost = 50,
			.mRefreshTime = SEED_RECHARGE_SLOW
		});
	}
);

const auto &POTATO_MINE = RegisterTypeOf<Plant>(
	"PVZ", "POTATO_MINE",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::POTATO_MINE;
		theType.MakeSimpleSeedType({
			.mSunCost = 25,
			.mRefreshTime = SEED_RECHARGE_SLOW
		});
	}
);

const auto &SNOW_PEA = RegisterTypeOf<Plant>(
	"PVZ", "SNOW_PEA",
	{
		.mLaunchRate = 150
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::SNOW_PEA;
		theType.MakeSimpleSeedType({
			.mSunCost = 175,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &CHOMPER = RegisterTypeOf<Plant>(
	"PVZ", "CHOMPER",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::CHOMPER;
		theType.MakeSimpleSeedType({
			.mSunCost = 150,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &REPEATER = RegisterTypeOf<Plant>(
	"PVZ", "REPEATER",
	{
		.mLaunchRate = 150
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::REPEATER;
		theType.MakeSimpleSeedType({
			.mSunCost = 200,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &PUFF_SHROOM = RegisterTypeOf<Plant>(
	"PVZ", "PUFF_SHROOM",
	{
		.mLaunchRate = 150
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::PUFF_SHROOM;
		theType.MakeSimpleSeedType({
			.mSunCost = 0,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &SUN_SHROOM = RegisterTypeOf<Plant>(
	"PVZ", "SUN_SHROOM",
	{
		.mLaunchRate = 2500
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::SUN_SHROOM;
		theType.MakeSimpleSeedType({
			.mSunCost = 25,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &FUME_SHROOM = RegisterTypeOf<Plant>(
	"PVZ", "FUME_SHROOM",
	{
		.mLaunchRate = 150
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::FUME_SHROOM;
		theType.MakeSimpleSeedType({
			.mSunCost = 75,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &GRAVE_BUSTER = RegisterTypeOf<Plant>(
	"PVZ", "GRAVE_BUSTER",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::FUME_SHROOM;
		theType.MakeSimpleSeedType({
			.mSunCost = 75,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &HYPNO_SHROOM = RegisterTypeOf<Plant>(
	"PVZ", "HYPNO_SHROOM",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::HYPNO_SHROOM;
		theType.MakeSimpleSeedType({
			.mSunCost = 75,
			.mRefreshTime = SEED_RECHARGE_SLOW
		});
	}
);

const auto &SCAREDY_SHROOM = RegisterTypeOf<Plant>(
	"PVZ", "SCAREDY_SHROOM",
	{
		.mLaunchRate = 150
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::SCAREDY_SHROOM;
		theType.MakeSimpleSeedType({
			.mSunCost = 25,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &ICE_SHROOM = RegisterTypeOf<Plant>(
	"PVZ", "ICE_SHROOM",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::ICE_SHROOM;
		theType.MakeSimpleSeedType({
			.mSunCost = 75,
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW
		});
	}
);

const auto &DOOM_SHROOM = RegisterTypeOf<Plant>(
	"PVZ", "DOOM_SHROOM",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::DOOM_SHROOM;
		theType.MakeSimpleSeedType({
			.mSunCost = 125,
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW
		});
	}
);

const auto &LILY_PAD = RegisterTypeOf<Plant>(
	"PVZ", "LILY_PAD",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::LILY_PAD;
		theType.MakeSimpleSeedType({
			.mSunCost = 25,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &SQUASH = RegisterTypeOf<Plant>(
	"PVZ", "SQUASH",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::SQUASH;
		theType.MakeSimpleSeedType({
			.mSunCost = 50,
			.mRefreshTime = SEED_RECHARGE_SLOW
		});
	}
);

const auto &THREEPEATER = RegisterTypeOf<Plant>(
	"PVZ", "THREEPEATER",
	{
		.mLaunchRate = 150
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::THREEPEATER;
		theType.MakeSimpleSeedType({
			.mSunCost = 125,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &TANGLE_KELP = RegisterTypeOf<Plant>(
	"PVZ", "TANGLE_KELP",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::TANGLE_KELP;
		theType.MakeSimpleSeedType({
			.mSunCost = 25,
			.mRefreshTime = SEED_RECHARGE_SLOW
		});
	}
);

const auto &JALAPENO = RegisterTypeOf<Plant>(
	"PVZ", "JALAPENO",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::JALAPENO;
		theType.MakeSimpleSeedType({
			.mSunCost = 125,
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW
		});
	}
);

const auto &SPIKEWEED = RegisterTypeOf<Plant>(
	"PVZ", "SPIKEWEED",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::SPIKEWEED;
		theType.MakeSimpleSeedType({
			.mSunCost = 100,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &TORCHWOOD = RegisterTypeOf<Plant>(
	"PVZ", "TORCHWOOD",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::TORCHWOOD;
		theType.MakeSimpleSeedType({
			.mSunCost = 175,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &TALL_NUT = RegisterTypeOf<Plant>(
	"PVZ", "TALL_NUT",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::TALL_NUT;
		theType.MakeSimpleSeedType({
			.mSunCost = 125,
			.mRefreshTime = SEED_RECHARGE_SLOW
		});
	}
);

const auto &SEA_SHROOM = RegisterTypeOf<Plant>(
	"PVZ", "SEA_SHROOM",
	{
		.mLaunchRate = 150
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::SEA_SHROOM;
		theType.MakeSimpleSeedType({
			.mSunCost = 0,
			.mRefreshTime = SEED_RECHARGE_SLOW
		});
	}
);

const auto &PLANTERN = RegisterTypeOf<Plant>(
	"PVZ", "PLANTERN",
	{
		.mLaunchRate = 2500
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::PLANTERN;
		theType.MakeSimpleSeedType({
			.mSunCost = 25,
			.mRefreshTime = SEED_RECHARGE_SLOW
		});
	}
);

const auto &CACTUS = RegisterTypeOf<Plant>(
	"PVZ", "CACTUS",
	{
		.mLaunchRate = 150
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::CACTUS;
		theType.MakeSimpleSeedType({
			.mSunCost = 125,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &BLOVER = RegisterTypeOf<Plant>(
	"PVZ", "BLOVER",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::BLOVER;
		theType.MakeSimpleSeedType({
			.mSunCost = 100,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &SPLIT_PEA = RegisterTypeOf<Plant>(
	"PVZ", "SPLIT_PEA",
	{
		.mLaunchRate = 150
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::SPLIT_PEA;
		theType.MakeSimpleSeedType({
			.mSunCost = 125,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &STARFRUIT = RegisterTypeOf<Plant>(
	"PVZ", "STARFRUIT",
	{
		.mLaunchRate = 150
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::STARFRUIT;
		theType.MakeSimpleSeedType({
			.mSunCost = 125,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &PUMPKIN = RegisterTypeOf<Plant>(
	"PVZ", "PUMPKIN",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::PUMPKIN;
		theType.MakeSimpleSeedType({
			.mSunCost = 125,
			.mRefreshTime = SEED_RECHARGE_SLOW
		});
	}
);

const auto &MAGNET_SHROOM = RegisterTypeOf<Plant>(
	"PVZ", "MAGNET_SHROOM",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::MAGNET_SHROOM;
		theType.MakeSimpleSeedType({
			.mSunCost = 100,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &CABBAGE_PULT = RegisterTypeOf<Plant>(
	"PVZ", "CABBAGE_PULT",
	{
		.mLaunchRate = 300
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::CABBAGE_PULT;
		theType.MakeSimpleSeedType({
			.mSunCost = 100,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &FLOWER_POT = RegisterTypeOf<Plant>(
	"PVZ", "FLOWER_POT",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::FLOWER_POT;
		theType.MakeSimpleSeedType({
			.mSunCost = 25,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &KERNEL_PULT = RegisterTypeOf<Plant>(
	"PVZ", "KERNEL_PULT",
	{
		.mLaunchRate = 300
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::KERNEL_PULT;
		theType.MakeSimpleSeedType({
			.mSunCost = 100,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &COFFEE_BEAN = RegisterTypeOf<Plant>(
	"PVZ", "COFFEE_BEAN",
	{
		.mIsFlying = true
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::COFFEE_BEAN;
		theType.MakeSimpleSeedType({
			.mSunCost = 75,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &GARLIC = RegisterTypeOf<Plant>(
	"PVZ", "GARLIC",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::GARLIC;
		theType.MakeSimpleSeedType({
			.mSunCost = 50,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &UMBRELLA_LEAF = RegisterTypeOf<Plant>(
	"PVZ", "UMBRELLA_LEAF",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::UMBRELLA_LEAF;
		theType.MakeSimpleSeedType({
			.mSunCost = 100,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &MARIGOLD = RegisterTypeOf<Plant>(
	"PVZ", "MARIGOLD",
	{
		.mLaunchRate = 250
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::MARIGOLD;
		theType.MakeSimpleSeedType({
			.mSunCost = 50,
			.mRefreshTime = SEED_RECHARGE_SLOW
		});
	}
);

const auto &MELON_PULT = RegisterTypeOf<Plant>(
	"PVZ", "MELON_PULT",
	{
		.mLaunchRate = 300
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::MELON_PULT;
		theType.MakeSimpleSeedType({
			.mSunCost = 300,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &GATLING_PEA = RegisterTypeOf<Plant>(
	"PVZ", "GATLING_PEA",
	{
		.mLaunchRate = 150
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::GATLING_PEA;
		theType.MakeSimpleSeedType({
			.mSunCost = 250,
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW
		});
	}
);

const auto &TWIN_SUNFLOWER = RegisterTypeOf<Plant>(
	"PVZ", "TWIN_SUNFLOWER",
	{
		.mLaunchRate = 2500
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::TWIN_SUNFLOWER;
		theType.MakeSimpleSeedType({
			.mSunCost = 150,
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW
		});
	}
);

const auto &GLOOM_SHROOM = RegisterTypeOf<Plant>(
	"PVZ", "GLOOM_SHROOM",
	{
		.mLaunchRate = 200
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::TWIN_SUNFLOWER;
		theType.MakeSimpleSeedType({
			.mSunCost = 150,
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW
		});
	}
);

const auto &CATTAIL = RegisterTypeOf<Plant>(
	"PVZ", "CATTAIL",
	{
		.mLaunchRate = 150
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::TWIN_SUNFLOWER;
		theType.MakeSimpleSeedType({
			.mSunCost = 225,
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW
		});
	}
);

const auto &WINTER_MELON =  RegisterTypeOf<Plant>(
	"PVZ", "WINTER_MELON",
	{
		.mLaunchRate = 300
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::WINTER_MELON;
		theType.MakeSimpleSeedType({
			.mSunCost = 200,
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW
		});
	}
);

const auto &GOLD_MAGNET = RegisterTypeOf<Plant>(
	"PVZ", "GOLD_MAGNET",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::GOLD_MAGNET;
		theType.MakeSimpleSeedType({
			.mSunCost = 50,
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW
		});
	}
);

const auto &SPIKEROCK = RegisterTypeOf<Plant>(
	"PVZ", "SPIKEROCK",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::SPIKEROCK;
		theType.MakeSimpleSeedType({
			.mSunCost = 125,
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW
		});
	}
);

const auto &COB_CANNON = RegisterTypeOf<Plant>(
	"PVZ", "COB_CANNON",
	{
		.mLaunchRate = 600
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::COB_CANNON;
		theType.MakeSimpleSeedType({
			.mSunCost = 500,
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW
		});
	}
);

const auto &IMITATER = RegisterTypeOf<Plant>(
	"PVZ", "IMITATER",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::IMITATER;
		theType.MakeSimpleSeedType({
			.mSunCost = 0,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &EXPLODE_O_NUT = RegisterTypeOf<Plant>(
	"PVZ", "EXPLODE_O_NUT",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::WALL_NUT;
		theType.MakeSimpleSeedType({
			.mSunCost = 50,
			.mRefreshTime = SEED_RECHARGE_SLOW
		});
	}
);

const auto &GIANT_WALL_NUT = RegisterTypeOf<Plant>(
	"PVZ", "GIANT_WALL_NUT",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::WALL_NUT;
		theType.MakeSimpleSeedType({
			.mSunCost = 0,
			.mRefreshTime = SEED_RECHARGE_SLOW
		});
	}
);

const auto &SPROUT = RegisterTypeOf<Plant>(
	"PVZ", "SPROUT",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::ZEN_GARDEN_SPROUT;
		theType.MakeSimpleSeedType({
			.mSunCost = 0,
			.mRefreshTime = SEED_RECHARGE_SLOW
		});
	}
);

const auto &LEFTPEATER = RegisterTypeOf<Plant>(
	"PVZ", "LEFTPEATER",
	{
		.mLaunchRate = 150
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::REPEATER;
		theType.MakeSimpleSeedType({
			.mSunCost = 200,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const auto &CUSTOM_TEST = RegisterTypeOf<Plant>(
	"PVZ", "CUSTOM_TEST",
	{
	},
	[](PlantType &theType)
	{
		theType.mBaseReanim = ReanimationTypes::GOLD_BLOOM;
		theType.MakeSimpleSeedType({
			.mSunCost = 150,
			.mRefreshTime = SEED_RECHARGE_FAST
		});
	}
);

const PlantType &FromOldSeedType(int theSeedType)
{
	TOD_ASSERT(theSeedType < OldSeedType::NUM_SEED_TYPES, "SeedType is not a plant type, or a modded plant type somehow got converted to a SeedType and back.");
	TOD_ASSERT(theSeedType >= 0, "SeedType was unexpectedly SEED_NONE");
	return Registries::PLANTS.GetByNumericalId(theSeedType);
}

const PlantType *FromOptionalOldSeedType(int theSeedType)
{
	if (theSeedType == -1)
		return nullptr;
	if (theSeedType >= OldSeedType::NUM_SEED_TYPES)
		return nullptr;
	return &Registries::PLANTS.GetByNumericalId(theSeedType);
}

} // namespace PlantTypes