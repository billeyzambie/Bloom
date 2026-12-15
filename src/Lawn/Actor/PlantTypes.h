#pragma once

#include "PlantType.h"
#include "../../BloomLib/RegistryTypeHolder.h"

namespace PlantTypes
{

extern BLOOM_API const RegistryHolder<PlantType> &PEASHOOTER;
extern BLOOM_API const RegistryHolder<PlantType> &SUNFLOWER;
extern BLOOM_API const RegistryHolder<PlantType> &CHERRY_BOMB;
extern BLOOM_API const RegistryHolder<PlantType> &WALL_NUT;
extern BLOOM_API const RegistryHolder<PlantType> &POTATO_MINE;
extern BLOOM_API const RegistryHolder<PlantType> &SNOW_PEA;
extern BLOOM_API const RegistryHolder<PlantType> &CHOMPER;
extern BLOOM_API const RegistryHolder<PlantType> &REPEATER;
extern BLOOM_API const RegistryHolder<PlantType> &PUFF_SHROOM;
extern BLOOM_API const RegistryHolder<PlantType> &SUN_SHROOM;
extern BLOOM_API const RegistryHolder<PlantType> &FUME_SHROOM;
extern BLOOM_API const RegistryHolder<PlantType> &GRAVE_BUSTER;
extern BLOOM_API const RegistryHolder<PlantType> &HYPNO_SHROOM;
extern BLOOM_API const RegistryHolder<PlantType> &SCAREDY_SHROOM;
extern BLOOM_API const RegistryHolder<PlantType> &ICE_SHROOM;
extern BLOOM_API const RegistryHolder<PlantType> &DOOM_SHROOM;
extern BLOOM_API const RegistryHolder<PlantType> &LILY_PAD;
extern BLOOM_API const RegistryHolder<PlantType> &SQUASH;
extern BLOOM_API const RegistryHolder<PlantType> &THREEPEATER;
extern BLOOM_API const RegistryHolder<PlantType> &TANGLE_KELP;
extern BLOOM_API const RegistryHolder<PlantType> &JALAPENO;
extern BLOOM_API const RegistryHolder<PlantType> &SPIKEWEED;
extern BLOOM_API const RegistryHolder<PlantType> &TORCHWOOD;
extern BLOOM_API const RegistryHolder<PlantType> &TALL_NUT;
extern BLOOM_API const RegistryHolder<PlantType> &SEA_SHROOM;
extern BLOOM_API const RegistryHolder<PlantType> &PLANTERN;
extern BLOOM_API const RegistryHolder<PlantType> &CACTUS;
extern BLOOM_API const RegistryHolder<PlantType> &BLOVER;
extern BLOOM_API const RegistryHolder<PlantType> &SPLIT_PEA;
extern BLOOM_API const RegistryHolder<PlantType> &STARFRUIT;
extern BLOOM_API const RegistryHolder<PlantType> &PUMPKIN;
extern BLOOM_API const RegistryHolder<PlantType> &MAGNET_SHROOM;
extern BLOOM_API const RegistryHolder<PlantType> &CABBAGE_PULT;
extern BLOOM_API const RegistryHolder<PlantType> &FLOWER_POT;
extern BLOOM_API const RegistryHolder<PlantType> &KERNEL_PULT;
extern BLOOM_API const RegistryHolder<PlantType> &COFFEE_BEAN;
extern BLOOM_API const RegistryHolder<PlantType> &GARLIC;
extern BLOOM_API const RegistryHolder<PlantType> &UMBRELLA_LEAF;
extern BLOOM_API const RegistryHolder<PlantType> &MARIGOLD;
extern BLOOM_API const RegistryHolder<PlantType> &MELON_PULT;
extern BLOOM_API const RegistryHolder<PlantType> &GATLING_PEA;
extern BLOOM_API const RegistryHolder<PlantType> &TWIN_SUNFLOWER;
extern BLOOM_API const RegistryHolder<PlantType> &GLOOM_SHROOM;
extern BLOOM_API const RegistryHolder<PlantType> &CATTAIL;
extern BLOOM_API const RegistryHolder<PlantType> &WINTER_MELON;
extern BLOOM_API const RegistryHolder<PlantType> &GOLD_MAGNET;
extern BLOOM_API const RegistryHolder<PlantType> &SPIKEROCK;
extern BLOOM_API const RegistryHolder<PlantType> &COB_CANNON;
extern BLOOM_API const RegistryHolder<PlantType> &IMITATER;
extern BLOOM_API const RegistryHolder<PlantType> &EXPLODE_O_NUT;
extern BLOOM_API const RegistryHolder<PlantType> &GIANT_WALL_NUT;
extern BLOOM_API const RegistryHolder<PlantType> &SPROUT;
extern BLOOM_API const RegistryHolder<PlantType> &LEFTPEATER;

extern BLOOM_API const RegistryHolder<PlantType> &CUSTOM_TEST;

const PlantType &FromOldSeedType(int theSeedType);
const PlantType *FromOptionalOldSeedType(int theSeedType);

} // namespace PlantTypes