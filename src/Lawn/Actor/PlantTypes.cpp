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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_PEASHOOTER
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_SUNFLOWER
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
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW,
			.mOldSeedType = OldSeedType::SEED_CHERRYBOMB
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
			.mRefreshTime = SEED_RECHARGE_SLOW,
			.mOldSeedType = OldSeedType::SEED_WALLNUT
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
			.mRefreshTime = SEED_RECHARGE_SLOW,
			.mOldSeedType = OldSeedType::SEED_POTATOMINE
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_SNOWPEA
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_CHOMPER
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_REPEATER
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_PUFFSHROOM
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_SUNSHROOM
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_FUMESHROOM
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_GRAVEBUSTER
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
			.mRefreshTime = SEED_RECHARGE_SLOW,
			.mOldSeedType = OldSeedType::SEED_HYPNOSHROOM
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_SCAREDYSHROOM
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
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW,
			.mOldSeedType = OldSeedType::SEED_ICESHROOM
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
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW,
			.mOldSeedType = OldSeedType::SEED_DOOMSHROOM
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_LILYPAD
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
			.mRefreshTime = SEED_RECHARGE_SLOW,
			.mOldSeedType = OldSeedType::SEED_SQUASH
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_THREEPEATER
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
			.mRefreshTime = SEED_RECHARGE_SLOW,
			.mOldSeedType = OldSeedType::SEED_TANGLEKELP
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
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW,
			.mOldSeedType = OldSeedType::SEED_JALAPENO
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_SPIKEWEED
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_TORCHWOOD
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
			.mRefreshTime = SEED_RECHARGE_SLOW,
			.mOldSeedType = OldSeedType::SEED_TALLNUT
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
			.mRefreshTime = SEED_RECHARGE_SLOW,
			.mOldSeedType = OldSeedType::SEED_SEASHROOM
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
			.mRefreshTime = SEED_RECHARGE_SLOW,
			.mOldSeedType = OldSeedType::SEED_PLANTERN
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_CACTUS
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_BLOVER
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_SPLITPEA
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_STARFRUIT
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
			.mRefreshTime = SEED_RECHARGE_SLOW,
			.mOldSeedType = OldSeedType::SEED_PUMPKINSHELL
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_MAGNETSHROOM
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_CABBAGEPULT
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_FLOWERPOT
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_KERNELPULT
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_INSTANT_COFFEE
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_GARLIC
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_UMBRELLA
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
			.mRefreshTime = SEED_RECHARGE_SLOW,
			.mOldSeedType = OldSeedType::SEED_MARIGOLD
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_MELONPULT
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
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW,
			.mOldSeedType = OldSeedType::SEED_GATLINGPEA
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
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW,
			.mOldSeedType = OldSeedType::SEED_TWINSUNFLOWER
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
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW,
			.mOldSeedType = OldSeedType::SEED_GLOOMSHROOM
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
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW,
			.mOldSeedType = OldSeedType::SEED_CATTAIL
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
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW,
			.mOldSeedType = OldSeedType::SEED_WINTERMELON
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
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW,
			.mOldSeedType = OldSeedType::SEED_GOLD_MAGNET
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
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW,
			.mOldSeedType = OldSeedType::SEED_SPIKEROCK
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
			.mRefreshTime = SEED_RECHARGE_VERY_SLOW,
			.mOldSeedType = OldSeedType::SEED_COBCANNON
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_IMITATER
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
			.mRefreshTime = SEED_RECHARGE_SLOW,
			.mOldSeedType = OldSeedType::SEED_EXPLODE_O_NUT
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
			.mRefreshTime = SEED_RECHARGE_SLOW,
			.mOldSeedType = OldSeedType::SEED_GIANT_WALLNUT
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
			.mRefreshTime = SEED_RECHARGE_SLOW,
			.mOldSeedType = OldSeedType::SEED_SPROUT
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
			.mRefreshTime = SEED_RECHARGE_FAST,
			.mOldSeedType = OldSeedType::SEED_LEFTPEATER
		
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