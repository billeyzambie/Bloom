#include "../Board.h"
#include "../Cutscene.h"
#include "../Challenge.h"
#include "../Actor/PlantTypes.h"
#include "../Seed/SeedPacket.h"
#include "../ResourceInclude.h"
#include "../../LawnApp.h"
#include "../CursorObject.h"
#include "../../Resources.h"
#include "../MessageWidget.h"
#include "../../SexyAppFramework/Font.h"
#include "../../Sexy.TodLib/FilterEffect.h"
#include "../../SexyAppFramework/SexyMatrix.h"

bool mIgnorePacketSpriteScale = false;

SeedPacket::SeedPacket(const SeedType &theType) 
	: GameObject(GameObjectType::OBJECT_TYPE_SEEDPACKET),
	mType(theType)
{
	mApp = gLawnApp;
	mAttributes = mType.mAttributes;
	mDead = false;
	mSlotMachiningPosition = 0.0f;
	mImitaterType = OldSeedType::SEED_NONE;
	mIndex = -1;
	mSlotMachiningNextSeed = OldSeedType::SEED_NONE;
	mWidth = 50;
	mHeight = 70;
	mRefreshCounter = 0;
	mRefreshTime = 0;
	mRefreshing = false;
	mActive = true;
	mOffsetX = 0;
	mSlotMachineCountDown = 0;
	mSlotMachiningNextSeed = OldSeedType::SEED_NONE;
	mTimesUsed = 0;
}

SeedPacket &SeedPacket::operator=(const SeedPacket &theCopied)
{
	this->~SeedPacket();
	new (this) SeedPacket(theCopied);
	return *this;
}

SeedPacket &SeedPacket::operator=(SeedPacket &&theMoved) noexcept
{
	if (this == &theMoved)
		return *this;

	this->~SeedPacket();
	new (this) SeedPacket(std::move(theMoved));
	return *this;
}

void SeedPacket::Sync(BoundedSync &theSync)
{
	theSync.SyncBytes(&mX, sizeof(GameObject) - offsetof(GameObject, mX));
	theSync.SyncBytes(&mDead, sizeof(SeedPacket) - offsetof(SeedPacket, mDead));
	theSync.SyncBytes(&mAttributes.mSunCost, sizeof(SeedAttributes) - offsetof(SeedAttributes, mSunCost));
}

void SeedPacket::Die()
{
	mDead = true;
}

bool SeedPacket::IsUnlocked()
{
	return mApp->SeedTypeAvailable(mType);
}

void SeedPacket::PickNextSlotMachineSeed()
{
	int aPeasCount = mBoard->CountPlantByType(PlantTypes::PEASHOOTER);

	OldSeedType SLOT_SEED_TYPES[] = {OldSeedType::SEED_SUNFLOWER,
								  OldSeedType::SEED_PEASHOOTER,
								  OldSeedType::SEED_SNOWPEA,
								  OldSeedType::SEED_WALLNUT,
								  OldSeedType::SEED_SLOT_MACHINE_SUN,
								  OldSeedType::SEED_SLOT_MACHINE_DIAMOND};

	int aSeedsCount = 0;
	TodWeightedArray aSeedWeightArray[(int)OldSeedType::NUM_SEED_TYPES];
	for (int i = 0; i < LENGTH(SLOT_SEED_TYPES); i++)
	{
		OldSeedType aSeedType = SLOT_SEED_TYPES[i];

		int aWeight = 100;
		if (aSeedType == OldSeedType::SEED_PEASHOOTER)
		{
			aWeight = TodAnimateCurve(0, 5, aPeasCount, 200, 100, TodCurves::CURVE_LINEAR);
		}
		else if (aSeedType == OldSeedType::SEED_SLOT_MACHINE_DIAMOND)
		{
			aWeight = 30;
		}

		if (mIndex == 2 && aSeedType != OldSeedType::SEED_SLOT_MACHINE_DIAMOND)
		{
			if (aSeedType == mBoard->mSeedBank->mSeedPackets[0]->mSlotMachiningNextSeed ||
				aSeedType == mBoard->mSeedBank->mSeedPackets[1]->mSlotMachiningNextSeed)
			{
				aWeight += aWeight / 2;
			}
		}

		aSeedWeightArray[aSeedsCount].mItem = (int)aSeedType;
		aSeedWeightArray[aSeedsCount].mWeight = aWeight;
		aSeedsCount++;
	}

	mSlotMachiningNextSeed = (OldSeedType)TodPickFromWeightedArray(aSeedWeightArray, aSeedsCount);
}

void SeedPacket::SlotMachineStart()
{
	mSlotMachineCountDown = 300;
	mSlotMachiningPosition = 0.0f;
	PickNextSlotMachineSeed();
}

void SeedPacket::FlashIfReady()
{
	if (!CanPickUp() || mApp->mEasyPlantingCheat)
		return;

	if (!mBoard->HasConveyorBeltSeedBank())
	{
		int aRenderPosition = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_UI_BOTTOM, 0, 2);
		mApp->AddTodParticle(mX + mBoard->mSeedBank->mX,
							 mY + mBoard->mSeedBank->mY,
							 aRenderPosition,
							 ParticleEffect::PARTICLE_SEED_PACKET_FLASH);
	}

	if (mBoard->mTutorialState == TutorialState::TUTORIAL_LEVEL_1_REFRESH_PEASHOOTER)
	{
		mBoard->SetTutorialState(TutorialState::TUTORIAL_LEVEL_1_PICK_UP_PEASHOOTER);
	}
	else if (mBoard->mTutorialState == TutorialState::TUTORIAL_LEVEL_2_REFRESH_SUNFLOWER &&
			 mType == OldSeedType::SEED_SUNFLOWER)
	{
		mBoard->SetTutorialState(TutorialState::TUTORIAL_LEVEL_2_PICK_UP_SUNFLOWER);
	}
	else if (mBoard->mTutorialState == TutorialState::TUTORIAL_MORESUN_REFRESH_SUNFLOWER &&
			 mType == OldSeedType::SEED_SUNFLOWER)
	{
		mBoard->SetTutorialState(TutorialState::TUTORIAL_MORESUN_PICK_UP_SUNFLOWER);
	}
}

void SeedPacket::Activate()
{
	mActive = true;
}

void SeedPacket::Deactivate()
{
	mActive = false;
	mRefreshCounter = 0;
	mRefreshTime = 0;
	mRefreshing = false;
}

void SeedPacket::SetActivate(bool theActive)
{
	if (theActive)
	{
		Activate();
	}
	else
	{
		Deactivate();
	}
}

void SeedPacket::Update()
{
	mAttributes = mType.mAttributes;
	if (mImitaterType != OldSeedType::SEED_NONE)
		mAttributes = SeedType::FromOldSeedType(mImitaterType).mAttributes;
	
	if (gLawnApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED ||
		gLawnApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST)
	{
		if (mType.GetNumericalId() == OldSeedType::SEED_REPEATER)
		{
			mAttributes.mSunCost = 1000;
		}
		else if (mType.GetNumericalId() == OldSeedType::SEED_FUMESHROOM)
		{
			mAttributes.mSunCost = 500;
		}
		else if (mType.GetNumericalId() == OldSeedType::SEED_TALLNUT)
		{
			mAttributes.mSunCost = 250;
		}
	}

	const PlantType *aPlantType = mType.mPlantType;

	if (aPlantType && Plant::IsUpgrade(*aPlantType) && mApp->IsSurvivalEndless(mApp->mGameMode))
	{
		mAttributes.mSunCost += mBoard->CountPlantByType(*aPlantType) * 50;
	}

	if (mApp->mGameScene != GameScenes::SCENE_PLAYING)
	{
		return;
	}

	if (mBoard->mMainCounter == 0)
	{
		FlashIfReady();
	}

	if (!mActive && mRefreshing)
	{
		mRefreshCounter++;
		if (mRefreshCounter > mRefreshTime)
		{
			mRefreshCounter = 0;
			mRefreshing = false;
			Activate();
			FlashIfReady();
		}
	}

	if (mSlotMachineCountDown > 0)
	{
		mSlotMachineCountDown--;
		float aFlipsPerSecont =
			TodAnimateCurveFloat(SLOT_MACHINE_TIME, 0, mSlotMachineCountDown, 6.0f, 2.0f, TodCurves::CURVE_LINEAR);
		mSlotMachiningPosition += aFlipsPerSecont * 0.01f;

		if (mSlotMachiningPosition >= 1.0f)
		{
			//mType = mSlotMachiningNextSeed;
			//TODO
			if (mSlotMachineCountDown == 0)
			{
				Activate();
				mSlotMachiningPosition = 0.0f;
			}
			else
			{
				mSlotMachiningPosition -= 1.0f;
				PickNextSlotMachineSeed();
			}
		}
		else if (mSlotMachineCountDown == 0)
		{
			mSlotMachineCountDown = 1;
		}
	}
}

void SeedPacketDrawSeed(Graphics *g,
						float x,
						float y,
						OldSeedType theSeedType,
						OldSeedType theImitaterType,
						float theOffsetX,
						float theOffsetY,
						float theScale)
{
	Image *aImage = IMAGE_PACKET_PLANTS;
	OldSeedType aSeedType = theSeedType;
	if (theSeedType == OldSeedType::SEED_IMITATER && theImitaterType != OldSeedType::SEED_NONE)
	{
		aSeedType = theImitaterType;
		FilterEffect aFilterEffect = FilterEffect::FILTER_EFFECT_WASHED_OUT;
		if (theImitaterType == OldSeedType::SEED_HYPNOSHROOM || theImitaterType == OldSeedType::SEED_SQUASH ||
			theImitaterType == OldSeedType::SEED_POTATOMINE || theImitaterType == OldSeedType::SEED_GARLIC ||
			theImitaterType == OldSeedType::SEED_LILYPAD)
			aFilterEffect = FilterEffect::FILTER_EFFECT_LESS_WASHED_OUT;
		aImage = FilterEffectGetImage(aImage, aFilterEffect);
	}

	if (aSeedType == OldSeedType::SEED_POTATOMINE && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 0, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == OldSeedType::SEED_CHOMPER && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 1, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == OldSeedType::SEED_HYPNOSHROOM && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 2, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == OldSeedType::SEED_TALLNUT && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 3, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == OldSeedType::SEED_BLOVER && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 4, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == OldSeedType::SEED_PUMPKINSHELL && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 5, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == OldSeedType::SEED_TWINSUNFLOWER && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 6, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == OldSeedType::SEED_COBCANNON && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 7, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == OldSeedType::SEED_CABBAGEPULT && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 8, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == OldSeedType::SEED_KERNELPULT && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 9, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == OldSeedType::SEED_MELONPULT && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 10, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == OldSeedType::SEED_WINTERMELON && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 11, 0, g->mScaleX, g->mScaleY);
	}
	else if (aSeedType == OldSeedType::SEED_SPIKEROCK && g->mScaleX <= 1.0f)
	{
		TodDrawImageCelScaledF(g, aImage, x, y, 12, 0, g->mScaleX, g->mScaleY);
	}
	else
	{
		Graphics aSeedG(*g);
		aSeedG.mScaleX = theScale * g->mScaleX;
		aSeedG.mScaleY = theScale * g->mScaleY;
		Plant::DrawSeedType(
			&aSeedG, theSeedType, theImitaterType, DrawVariation::VARIATION_NORMAL, x + theOffsetX, y + theOffsetY);
	}
}

static void DrawSeedPacket(Graphics *g,
					float x,
					float y,
					SeedPacket &theSeedPacket,
					float thePercentDark,
					int theGrayness,
					bool theDrawCost)
{
	const SeedType *aSeedType = &theSeedPacket.mType;
	if (aSeedType->mPlantType == PlantTypes::IMITATER && theSeedPacket.mImitaterType != OldSeedType::SEED_NONE)
	{
		aSeedType = &SeedType::FromOldSeedType(theSeedPacket.mImitaterType);
	}

	if (theGrayness != 255)
	{
		g->SetColor(Color(theGrayness, theGrayness, theGrayness));
		g->SetColorizeImages(true);
	}
	else if (thePercentDark > 0)
	{
		g->SetColor(Color(128, 128, 128, 255));
		g->SetColorizeImages(true);
	}

	const PlantType *aPlantType = aSeedType->mPlantType;

	int aPacketBackground = theSeedPacket.mType == OldSeedType::SEED_IMITATER					 ? 0
							: aPlantType && Plant::IsUpgrade(*aPlantType)							 ? 1
							: *aSeedType == OldSeedType::SEED_BEGHOULED_BUTTON_CRATER	 ? 3
							: *aSeedType == OldSeedType::SEED_BEGHOULED_BUTTON_SHUFFLE ? 4
							: *aSeedType == OldSeedType::SEED_SLOT_MACHINE_SUN		 ? 5
							: *aSeedType == OldSeedType::SEED_SLOT_MACHINE_DIAMOND	 ? 6
							: *aSeedType == OldSeedType::SEED_ZOMBIQUARIUM_SNORKLE	 ? 7
							: *aSeedType == OldSeedType::SEED_ZOMBIQUARIUM_TROPHY		 ? 8
																					 : 2;

	if (g->mScaleX > 1 && !mIgnorePacketSpriteScale)
	{
		TodDrawImageCelScaledF(g, Sexy::IMAGE_SEEDPACKET_LARGER, x, y, 0, 0, g->mScaleX * 0.5f, g->mScaleY * 0.5f);
	}
	else
	{
		if (!mIgnorePacketSpriteScale)
			g->SetLinearBlend(false);
		TodDrawImageCelScaledF(g, Sexy::IMAGE_SEEDS, x, y, aPacketBackground, 0, g->mScaleX, g->mScaleY);
	}
	g->SetLinearBlend(true);

	float aScale = 0.5f;
	bool aDrawSeedInMiddle = true;
	float aOffsetX = 5.0f;
	float aOffsetY = 8.0f;
	switch (*aSeedType)
	{
	case OldSeedType::SEED_TALLNUT:
		aScale = 0.3f;
		aOffsetX = 12.0f;
		aOffsetY = 22.0f;
		break;

	case OldSeedType::SEED_INSTANT_COFFEE:
		aScale = 0.55f;
		aOffsetX = 0;
		aOffsetY = 9.0f;
		break;

	case OldSeedType::SEED_COBCANNON:
		aScale = 0.26f;
		aOffsetX = 6.0f;
		aOffsetY = 22.0f;
		break;

	case OldSeedType::SEED_CACTUS:
		aOffsetX = 9.0f;
		aOffsetY = 13.0f;
		break;

	case OldSeedType::SEED_POTATOMINE:
		aScale = 0.4f;
		aOffsetX = 8.0f;
		aOffsetY = 12.0f;
		break;

	case OldSeedType::SEED_MAGNETSHROOM:
		aOffsetY = 12.0f;
		break;

	case OldSeedType::SEED_FUMESHROOM:
	case OldSeedType::SEED_PUMPKINSHELL:
	case OldSeedType::SEED_CHOMPER:
	case OldSeedType::SEED_DOOMSHROOM:
	case OldSeedType::SEED_SQUASH:
	case OldSeedType::SEED_HYPNOSHROOM:
	case OldSeedType::SEED_SPIKEWEED:
	case OldSeedType::SEED_SPIKEROCK:
	case OldSeedType::SEED_PLANTERN:
	case OldSeedType::SEED_TORCHWOOD:
	case OldSeedType::SEED_TANGLEKELP:
		aScale = 0.4f;
		aOffsetX = 8.0f;
		aOffsetY = 12.0f;
		break;

	case OldSeedType::SEED_TWINSUNFLOWER:
	case OldSeedType::SEED_GLOOMSHROOM:
		aScale = 0.45f;
		aOffsetX = 7.0f;
		aOffsetY = 14.0f;
		break;

	case OldSeedType::SEED_CATTAIL:
		aScale = 0.45f;
		aOffsetX = 8.0f;
		aOffsetY = 13.0f;
		break;

	case OldSeedType::SEED_UMBRELLA:
		aScale = 0.5f;
		aOffsetX = 5.0f;
		aOffsetY = 10.0f;
		break;

	case OldSeedType::SEED_KERNELPULT:
		aScale = 0.4f;
		aOffsetX = 13.0f;
		aOffsetY = 14.0f;
		break;

	case OldSeedType::SEED_CABBAGEPULT:
		aScale = 0.4f;
		aOffsetX = 15.0f;
		aOffsetY = 14.0f;
		break;

	case OldSeedType::SEED_MELONPULT:
	case OldSeedType::SEED_WINTERMELON:
		aScale = 0.35f;
		aOffsetX = 18.0f;
		aOffsetY = 19.0f;
		break;

	case OldSeedType::SEED_GRAVEBUSTER:
		aScale = 0.4f;
		aOffsetX = 10.0f;
		aOffsetY = 15.0f;
		break;

	case OldSeedType::SEED_SPLITPEA:
		aScale = 0.45f;
		aOffsetX = 12.0f;
		aOffsetY = 12.0f;
		break;

	case OldSeedType::SEED_BLOVER:
		aScale = 0.4f;
		aOffsetX = 8.0f;
		aOffsetY = 17.0f;
		break;

	case OldSeedType::SEED_STARFRUIT:
		aScale = 0.5f;
		aOffsetX = 6.0f;
		aOffsetY = 8.0f;
		break;

	case OldSeedType::SEED_THREEPEATER:
		aScale = 0.5f;
		aOffsetX = 5.0f;
		aOffsetY = 10.0f;
		break;

	case OldSeedType::SEED_GATLINGPEA:
		aScale = 0.5f;
		aOffsetX = 2.0f;
		aOffsetY = 8.0f;
		break;

	case OldSeedType::SEED_ZOMBIE_NORMAL:
	case OldSeedType::SEED_ZOMBIE_TRAFFIC_CONE:
	case OldSeedType::SEED_ZOMBIE_PAIL:
	case OldSeedType::SEED_ZOMBIE_DANCER:
		aScale = 0.35f;
		aOffsetX = -3.0f;
		aOffsetY = -7.0f;
		break;

	case OldSeedType::SEED_ZOMBIE_POLEVAULTER:
		aScale = 0.35f;
		aOffsetX = -8.0f;
		aOffsetY = -12.0f;
		break;

	case OldSeedType::SEED_ZOMBIE_LADDER:
	case OldSeedType::SEED_ZOMBIE_DIGGER:
	case OldSeedType::SEED_ZOMBIE_SCREEN_DOOR:
	case OldSeedType::SEED_ZOMBIE_POGO:
		aScale = 0.35f;
		aOffsetX = -3.0f;
		aOffsetY = -10.0f;
		break;

	case OldSeedType::SEED_ZOMBIE_BUNGEE:
		aScale = 0.3f;
		aOffsetX = 1.0f;
		aOffsetY = -1.0f;
		break;

	case OldSeedType::SEED_ZOMBIE_FOOTBALL:
		aScale = 0.33f;
		aOffsetX = -7.0f;
		aOffsetY = -9.0f;
		break;

	case OldSeedType::SEED_ZOMBIE_BALLOON:
		aScale = 0.35f;
		aOffsetX = -3.0f;
		aOffsetY = -5.0f;
		break;

	case OldSeedType::SEED_ZOMBIE_IMP:
		aScale = 0.4f;
		aOffsetX = -12.0f;
		aOffsetY = -17.0f;
		break;

	case OldSeedType::SEED_ZOMBONI:
		aScale = 0.23f;
		aOffsetX = 12.0f;
		aOffsetY = 3.0f;
		break;

	case OldSeedType::SEED_ZOMBIE_GARGANTUAR:
		aScale = 0.23f;
		aOffsetX = 4.0f;
		aOffsetY = 3.0f;
		break;

	case OldSeedType::SEED_BEGHOULED_BUTTON_SHUFFLE:
	case OldSeedType::SEED_BEGHOULED_BUTTON_CRATER:
	case OldSeedType::SEED_SLOT_MACHINE_SUN:
	case OldSeedType::SEED_SLOT_MACHINE_DIAMOND:
	case OldSeedType::SEED_ZOMBIQUARIUM_SNORKLE:
	case OldSeedType::SEED_ZOMBIQUARIUM_TROPHY:
		aDrawSeedInMiddle = false;
		break;
	}
	if (((LawnApp *)gSexyAppBase)->mGameMode == GameMode::GAMEMODE_CHALLENGE_BIG_TIME)
	{
		if (*aSeedType == OldSeedType::SEED_WALLNUT || *aSeedType == OldSeedType::SEED_SUNFLOWER ||
			*aSeedType == OldSeedType::SEED_MARIGOLD)
		{
			aOffsetX = 16.0f;
			aOffsetY = 34.0f;
		}
	}
	if (*aSeedType == OldSeedType::SEED_GIANT_WALLNUT)
	{
		aScale *= 0.75f;
		aOffsetX = 52.0f;
		aOffsetY = 58.0f;
	}
	aOffsetX = g->mScaleX * aOffsetX;
	aOffsetY = g->mScaleY * (aOffsetY + 1.0f);
	if (aDrawSeedInMiddle)
	{
		SeedPacketDrawSeed(g, x, y, theSeedPacket.mType, theSeedPacket.mImitaterType, aOffsetX, aOffsetY, aScale);
	}

	if (thePercentDark > 0.0f)
	{
		int aDarknessHeight = FloatRoundToInt(68.0f * thePercentDark) + 2;
		Graphics aPlantG(*g);
		aPlantG.SetColor(Color(64, 64, 64, 255));
		aPlantG.SetColorizeImages(true);
		aPlantG.ClipRect(x, y, SEED_PACKET_WIDTH * aPlantG.mScaleX, aDarknessHeight * aPlantG.mScaleY);
		TodDrawImageCelScaledF(
			&aPlantG, Sexy::IMAGE_SEEDS, x, y, aPacketBackground, 0, aPlantG.mScaleX, aPlantG.mScaleY);
		if (aDrawSeedInMiddle)
		{
			SeedPacketDrawSeed(&aPlantG, x, y, theSeedPacket.mType, theSeedPacket.mImitaterType, aOffsetX, aOffsetY, aScale);
		}
	}

	if (theDrawCost)
	{
		SexyString aCostStr = StrFormat("%d", theSeedPacket.mAttributes.mSunCost);

		Font *aTextFont = Sexy::FONT_PICO129;
		int aTextOffsetX = 32 - aTextFont->StringWidth(aCostStr);
		int aTextOffsetY = aTextFont->GetAscent() + 54;
		if (g->mScaleX == 1.0f && g->mScaleY == 1.0f)
		{
			TodDrawString(g, aCostStr, x + aTextOffsetX, y + aTextOffsetY, aTextFont, Color::Black, DS_ALIGN_LEFT);
		}
		else
		{
			SexyMatrix3 aMatrix;
			TodScaleTransformMatrix(
				aMatrix, aTextOffsetX * g->mScaleX + x + g->mTransX, aTextOffsetY * g->mScaleY + y+ g->mTransY, g->mScaleX, g->mScaleY);
			if (g->mScaleX > 1.8f)
			{
				g->SetLinearBlend(false);
			}
			TodDrawStringMatrix(g, aTextFont, aMatrix, aCostStr, Color::Black);
			g->SetLinearBlend(true);
		}
	}

	g->SetColorizeImages(false);
}

void SeedPacket::Draw(Graphics *g)
{
	float aPercentDark = 0.0f;
	if (!mActive)
	{
		if (mRefreshTime == 0)
		{
			aPercentDark = 1.0f;
		}
		else
		{
			aPercentDark = (float)(mRefreshTime - mRefreshCounter) / (float)mRefreshTime;
		}
	}

	if (mSlotMachineCountDown > 0)
	{
		int aOffsetY = FloatRoundToInt(-mHeight * mSlotMachiningPosition);

		Graphics aClipG(*g);
		aClipG.ClipRect(0, 0, mWidth, mHeight);

		DrawSeedPacket(&aClipG, 0.0f, aOffsetY, *this, 0.0f, 128, false);
		DrawSeedPacket(
			//TODO: fix next seed packet in slot machine
			&aClipG, 0.0f, mHeight + aOffsetY, *this, 0.0f, 128, false);
	}
	else
	{
		OldSeedType aUseSeedType = mType;
		if (mType == OldSeedType::SEED_IMITATER && mImitaterType != OldSeedType::SEED_NONE)
		{
			aUseSeedType = mImitaterType;
		}

		bool aDrawCost = true;
		if (mBoard && mBoard->HasConveyorBeltSeedBank() || mApp->IsSlotMachineLevel())
		{
			aDrawCost = false;
		}
		int aCost = mAttributes.mSunCost;

		int aGrayness = 255;
		if ((mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED && !mActive) ||
			(mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST && !mActive))
		{
			aGrayness = 64;
		}
		else if (mBoard && mApp->mGameScene != GameScenes::SCENE_PLAYING)
		{
			aGrayness = mBoard->mSeedBank->mCutSceneDarken;
			aPercentDark = 0.0f;
		}
		else if (mBoard && mBoard->mTutorialState == TutorialState::TUTORIAL_LEVEL_1_PICK_UP_PEASHOOTER &&
				 mBoard->mTutorialTimer == -1 && mType == OldSeedType::SEED_PEASHOOTER)
		{
			aGrayness = GetFlashingColor(mBoard->mMainCounter, 75).mRed;
		}
		else if (mBoard && mBoard->mTutorialState == TutorialState::TUTORIAL_LEVEL_2_PICK_UP_SUNFLOWER &&
				 mType == OldSeedType::SEED_SUNFLOWER)
		{
			aGrayness = GetFlashingColor(mBoard->mMainCounter, 75).mRed;
		}
		else if (mBoard && mBoard->mTutorialState == TutorialState::TUTORIAL_MORESUN_PICK_UP_SUNFLOWER &&
				 mType == OldSeedType::SEED_SUNFLOWER)
		{
			aGrayness = GetFlashingColor(mBoard->mMainCounter, 75).mRed;
		}
		else if (mBoard && mBoard->mTutorialState == TutorialState::TUTORIAL_WHACK_A_ZOMBIE_PICK_SEED)
		{
			aGrayness = GetFlashingColor(mBoard->mMainCounter, 75).mRed;
		}
		else if (mApp->mEasyPlantingCheat)
		{
			aPercentDark = 0.0f;
		}
		else if (mBoard && ((!mBoard->CanTakeSunMoney(aCost) && aDrawCost) || aPercentDark > 1.0f ||
				 !mBoard->PlantingRequirementsMet(aUseSeedType)))
		{
			aGrayness = 128;
		}

		DrawSeedPacket(g, mOffsetX, 0.0f, *this, aPercentDark, aGrayness, aDrawCost);
	}
}

bool SeedPacket::CanPickUp()
{
	if (mBoard->mPaused || mApp->mGameScene != GameScenes::SCENE_PLAYING || mType == OldSeedType::SEED_NONE)
	{
		return false;
	}

	OldSeedType aUseSeedType = mType;
	if (mType == OldSeedType::SEED_IMITATER && mImitaterType != OldSeedType::SEED_NONE)
	{
		aUseSeedType = mImitaterType;
	}

	if (mApp->IsSlotMachineLevel())
	{
		return false;
	}

	if (!mApp->mEasyPlantingCheat)
	{
		if (!mActive)
		{
			return false;
		}

		int aCost = mAttributes.mSunCost;
		if (!mBoard->CanTakeSunMoney(aCost) && !mBoard->HasConveyorBeltSeedBank())
		{
			return false;
		}

		if (!mBoard->PlantingRequirementsMet(aUseSeedType))
		{
			return false;
		}

#if LAWN_USE_UNFINISHED_GAMEPAD_SUPPORT
		if (mApp->UsingGamepad() && mBoard->HasConveyorBeltSeedBank() && mX + mOffsetX >= 570)
		{
			return false;
		}
#endif
	}

	return true;
}

void SeedPacket::MouseDown(int x, int y, int theClickCount)
{
	if (mBoard->mPaused || mApp->mGameScene != GameScenes::SCENE_PLAYING || mType == OldSeedType::SEED_NONE)
	{
		return;
	}

	if (mApp->IsSlotMachineLevel())
	{
		if (!mBoard->mAdvice->IsBeingDisplayed())
		{
			mBoard->DisplayAdvice(
				"[ADVICE_SLOT_MACHINE_PULL]", MessageStyle::MESSAGE_STYLE_HINT_TALL_FAST, AdviceType::ADVICE_NONE);
		}
		mBoard->mChallenge->mSlotMachineRollCount = std::min(mBoard->mChallenge->mSlotMachineRollCount, 2);
		return;
	}

	OldSeedType aUseSeedType = mType;
	if (mType == OldSeedType::SEED_IMITATER && mImitaterType != OldSeedType::SEED_NONE)
	{
		aUseSeedType = mImitaterType;
	}

	if (!mApp->mEasyPlantingCheat)
	{
		if (!mActive)
		{
			mApp->PlaySample(SOUND_BUZZER);
			if (mApp->IsFirstTimeAdventureMode() && mBoard->mLevel == 1 &&
				mBoard->mHelpDisplayed[(int)AdviceType::ADVICE_CLICK_ON_SUN])
			{
				mBoard->DisplayAdvice("[ADVICE_SEED_REFRESH]",
									  MessageStyle::MESSAGE_STYLE_TUTORIAL_LEVEL1,
									  AdviceType::ADVICE_SEED_REFRESH);
			}
			return;
		}

		int aCost = mAttributes.mSunCost;
		if (!mBoard->CanTakeSunMoney(aCost) && !mBoard->HasConveyorBeltSeedBank())
		{
			mApp->PlaySample(SOUND_BUZZER);
			mBoard->mOutOfMoneyCounter = 70;
			if (mApp->IsFirstTimeAdventureMode() && mBoard->mLevel == 1 &&
				mBoard->mHelpDisplayed[(int)AdviceType::ADVICE_CLICK_ON_SUN])
			{
				mBoard->DisplayAdvice("[ADVICE_CANT_AFFORD_PLANT]",
									  MessageStyle::MESSAGE_STYLE_TUTORIAL_LEVEL1,
									  AdviceType::ADVICE_CANT_AFFORD_PLANT);
			}
			return;
		}

		if (!mBoard->PlantingRequirementsMet(aUseSeedType))
		{
			mApp->PlaySample(SOUND_BUZZER);
			if (aUseSeedType == OldSeedType::SEED_GATLINGPEA)
			{
				mBoard->DisplayAdvice("[ADVICE_PLANT_NEEDS_REPEATER]",
									  MessageStyle::MESSAGE_STYLE_HINT_LONG,
									  AdviceType::ADVICE_PLANT_NEEDS_REPEATER);
			}
			else if (aUseSeedType == OldSeedType::SEED_WINTERMELON)
			{
				mBoard->DisplayAdvice("[ADVICE_PLANT_NEEDS_MELONPULT]",
									  MessageStyle::MESSAGE_STYLE_HINT_LONG,
									  AdviceType::ADVICE_PLANT_NEEDS_MELONPULT);
			}
			else if (aUseSeedType == OldSeedType::SEED_TWINSUNFLOWER)
			{
				mBoard->DisplayAdvice("[ADVICE_PLANT_NEEDS_SUNFLOWER]",
									  MessageStyle::MESSAGE_STYLE_HINT_LONG,
									  AdviceType::ADVICE_PLANT_NEEDS_SUNFLOWER);
			}
			else if (aUseSeedType == OldSeedType::SEED_SPIKEROCK)
			{
				mBoard->DisplayAdvice("[ADVICE_PLANT_NEEDS_SPIKEWEED]",
									  MessageStyle::MESSAGE_STYLE_HINT_LONG,
									  AdviceType::ADVICE_PLANT_NEEDS_SPIKEWEED);
			}
			else if (aUseSeedType == OldSeedType::SEED_COBCANNON)
			{
				mBoard->DisplayAdvice("[ADVICE_PLANT_NEEDS_KERNELPULT]",
									  MessageStyle::MESSAGE_STYLE_HINT_LONG,
									  AdviceType::ADVICE_PLANT_NEEDS_KERNELPULT);
			}
			else if (aUseSeedType == OldSeedType::SEED_GOLD_MAGNET)
			{
				mBoard->DisplayAdvice("[ADVICE_PLANT_NEEDS_MAGNETSHROOM]",
									  MessageStyle::MESSAGE_STYLE_HINT_LONG,
									  AdviceType::ADVICE_PLANT_NEEDS_MAGNETSHROOM);
			}
			else if (aUseSeedType == OldSeedType::SEED_GLOOMSHROOM)
			{
				mBoard->DisplayAdvice("[ADVICE_PLANT_NEEDS_FUMESHROOM]",
									  MessageStyle::MESSAGE_STYLE_HINT_LONG,
									  AdviceType::ADVICE_PLANT_NEEDS_FUMESHROOM);
			}
			else if (aUseSeedType == OldSeedType::SEED_CATTAIL)
			{
				mBoard->DisplayAdvice("[ADVICE_PLANT_NEEDS_LILYPAD]",
									  MessageStyle::MESSAGE_STYLE_HINT_LONG,
									  AdviceType::ADVICE_PLANT_NEEDS_LILYPAD);
			}
			else
			{
				TOD_ASSERT();
			}

			return;
		}

#if LAWN_USE_UNFINISHED_GAMEPAD_SUPPORT
		if (mApp->UsingGamepad() && mBoard->HasConveyorBeltSeedBank() && mX + mOffsetX >= 570)
		{
			mApp->PlaySample(SOUND_BUZZER);
			return;
		}
#endif
	}

	mBoard->ClearAdvice(AdviceType::ADVICE_CANT_AFFORD_PLANT);
	mBoard->ClearAdvice(AdviceType::ADVICE_PLANT_NEEDS_REPEATER);
	mBoard->ClearAdvice(AdviceType::ADVICE_PLANT_NEEDS_MELONPULT);
	mBoard->ClearAdvice(AdviceType::ADVICE_PLANT_NEEDS_SUNFLOWER);
	mBoard->ClearAdvice(AdviceType::ADVICE_PLANT_NEEDS_KERNELPULT);
	mBoard->ClearAdvice(AdviceType::ADVICE_PLANT_NEEDS_SPIKEWEED);
	mBoard->ClearAdvice(AdviceType::ADVICE_PLANT_NEEDS_MAGNETSHROOM);
	mBoard->ClearAdvice(AdviceType::ADVICE_PLANT_NEEDS_FUMESHROOM);
	mBoard->ClearAdvice(AdviceType::ADVICE_PLANT_NEEDS_LILYPAD);

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED ||
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST)
	{
		mBoard->mChallenge->BeghouledPacketClicked(this);
	}
	else if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIQUARIUM)
	{
		mBoard->mChallenge->ZombiquariumPacketClicked(this);
	}
	else
	{
		mBoard->mCursorObject->mType = mType;
		mBoard->mCursorObject->mImitaterType = mImitaterType;
		mBoard->mCursorObject->mCursorType = CursorType::CURSOR_TYPE_PLANT_FROM_BANK;
		mBoard->mCursorObject->mSeedPacket = *this;
		mApp->PlaySample(SOUND_SEEDLIFT);

		if (mBoard->mTutorialState == TutorialState::TUTORIAL_LEVEL_1_PICK_UP_PEASHOOTER)
		{
			mBoard->SetTutorialState(TutorialState::TUTORIAL_LEVEL_1_PLANT_PEASHOOTER);
		}
		else if (mBoard->mTutorialState == TutorialState::TUTORIAL_LEVEL_2_PICK_UP_SUNFLOWER)
		{
			if (mType == OldSeedType::SEED_SUNFLOWER)
			{
				mBoard->SetTutorialState(TutorialState::TUTORIAL_LEVEL_2_PLANT_SUNFLOWER);
			}
			else
			{
				mBoard->SetTutorialState(TutorialState::TUTORIAL_LEVEL_2_REFRESH_SUNFLOWER);
			}
		}
		else if (mBoard->mTutorialState == TutorialState::TUTORIAL_MORESUN_PICK_UP_SUNFLOWER)
		{
			if (mType == OldSeedType::SEED_SUNFLOWER)
			{
				mBoard->SetTutorialState(TutorialState::TUTORIAL_MORESUN_PLANT_SUNFLOWER);
			}
			else
			{
				mBoard->SetTutorialState(TutorialState::TUTORIAL_MORESUN_REFRESH_SUNFLOWER);
			}
		}
		else if (mBoard->mTutorialState == TutorialState::TUTORIAL_WHACK_A_ZOMBIE_PICK_SEED ||
				 mBoard->mTutorialState == TutorialState::TUTORIAL_WHACK_A_ZOMBIE_BEFORE_PICK_SEED)
		{
			mBoard->SetTutorialState(TutorialState::TUTORIAL_WHACK_A_ZOMBIE_COMPLETED);
		}

		Deactivate();
	}
}

void SeedPacket::WasPlanted()
{
	TOD_ASSERT(mType != OldSeedType::SEED_NONE);

	if (mBoard->HasConveyorBeltSeedBank())
	{
		mBoard->mSeedBank->RemoveSeed(mIndex);
	}
	else if (mApp->IsSlotMachineLevel())
	{
		Deactivate();
	}
	else if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_LAST_STAND &&
			 mBoard->mChallenge->mChallengeState != ChallengeState::STATECHALLENGE_LAST_STAND_ONSLAUGHT)
	{
		mTimesUsed++;
		mActive = true;
		FlashIfReady();
	}
	else
	{
		mTimesUsed++;
		mRefreshing = true;
		mRefreshTime = mAttributes.mRefreshTime;
	}
}

bool SeedPacket::MouseHitTest(int theX, int theY, HitResult *theHitResult)
{
	if (mSlotMachineCountDown > 0 || mType == OldSeedType::SEED_NONE)
	{
		theHitResult->mObject = nullptr;
		theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_NONE;
		return false;
	}

	if (theX >= mX + mOffsetX && theX < mX + mOffsetX + mWidth && theY >= mY && theY < mY + mHeight)
	{
		theHitResult->mObject = this;
		theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_SEEDPACKET;
		return true;
	}

	theHitResult->mObject = nullptr;
	theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_NONE;
	return false;
}

SeedBank::SeedBank() : GameObject(GameObjectType::OBJECT_TYPE_NONE)
{
	mWidth = IMAGE_SEEDBANK->GetWidth();
	mHeight = IMAGE_SEEDBANK->GetHeight();

	mNumPackets = 0;
	mConveyorBeltCounter = 0;
	mCutSceneDarken = 255;
#if LAWN_USE_UNFINISHED_GAMEPAD_SUPPORT
	mIndexGamepad  = 0;
	mAxisProgress  = 0.0f;
#endif
}

void SeedBank::Draw(Graphics *g)
{
	if (mBoard->mCutScene && mBoard->mCutScene->IsBeforePreloading())
	{
		return;
	}

	if (mApp->mGameScene != GameScenes::SCENE_PLAYING)
	{
		g->mTransX -= mBoard->mX;
		g->mTransY -= mBoard->mY;
	}

	if (mApp->IsSlotMachineLevel())
	{
		g->DrawImage(IMAGE_SUNBANK, 0, 0);
	}
	else if (mBoard->HasConveyorBeltSeedBank())
	{
		g->DrawImage(IMAGE_CONVEYORBELT_BACKDROP, 83, 0);
		g->DrawImageCel(IMAGE_CONVEYORBELT, 90, 63, mConveyorBeltCounter / 4 % 6);
		g->SetClipRect(90, 0, 501, BOARD_HEIGHT);
	}
	else
	{
		int aExtraWidth = mBoard->GetSeedBankExtraWidth();
		Rect theSrcRect(IMAGE_SEEDBANK->mWidth - aExtraWidth - 12, 0, aExtraWidth + 12, IMAGE_SEEDBANK->mHeight);
		g->DrawImage(IMAGE_SEEDBANK, 0, 0);
		g->DrawImage(IMAGE_SEEDBANK, IMAGE_SEEDBANK->mWidth - 12, 0, theSrcRect);
	}

#if LAWN_USE_UNFINISHED_GAMEPAD_SUPPORT
	g->PushState();
	//g->SetScale(1.1f, 1.1f, 0.0f, 0.0f);
	if (mApp->mGameScene == GameScenes::SCENE_PLAYING && mApp->mGamepads[0] != nullptr)
	{

		mAxisProgress += mApp->mGamepads[0]->GetRightAxisXPosition() * 0.5;
		if (mAxisProgress < -0.95f)
		{
			mIndexGamepad--;
			mAxisProgress = 0.0f;
		}
		else if (mAxisProgress > 0.95f)
		{
			mIndexGamepad++;
			mAxisProgress = 0.0f;
		}
		if (mNumPackets > 0)
			mIndexGamepad = std::clamp(mIndexGamepad, 0, mNumPackets - 1);
		
		if (mApp->UsingGamepad())
		{
			SeedPacket *aSeedPacket = &mSeedPackets[mIndexGamepad];
			if (aSeedPacket->mType != SeedType::SEED_NONE)
			{
				g->DrawImage(Sexy::IMAGE_SEED_SELECTOR, aSeedPacket->mX + aSeedPacket->mOffsetX - 5, 3);
			}
		}
	}
	g->PopState();
#endif
	mIgnorePacketSpriteScale = true;
	for (int i = 0; i < mNumPackets; i++)
	{
#if LAWN_USE_UNFINISHED_GAMEPAD_SUPPORT 
		g->PushState();
		if (i == mIndexGamepad && mApp->mGameScene == GameScenes::SCENE_PLAYING)
		{
			//g->SetScale(1.1f, 1.1f, 0.0f, 0.0f);
		}
#endif
		SeedPacket *aSeedPacket = mSeedPackets[i];
		if (aSeedPacket && aSeedPacket->BeginDraw(g))
		{
			aSeedPacket->Draw(g);
			aSeedPacket->EndDraw(g);
		}
#if LAWN_USE_UNFINISHED_GAMEPAD_SUPPORT
		g->PopState();
#endif
	}
	mIgnorePacketSpriteScale = false;

	g->ClearClipRect();
	if (mApp->IsSlotMachineLevel() && mY > -IMAGE_SEEDBANK->GetHeight())
	{
		g->DrawImage(IMAGE_SLOTMACHINE_OVERLAY, 189, -2);
	}

	if (!mBoard->HasConveyorBeltSeedBank())
	{
		SexyString aMoneyLabel = StrFormat("%d", std::max(mBoard->mSunMoney, 0));
		Color aMoneyColor(0, 0, 0);
		if (mBoard->mOutOfMoneyCounter > 0 && mBoard->mOutOfMoneyCounter % 20 < 10)
		{
			aMoneyColor = Color(255, 0, 0);
		}

		TodDrawString(
			g, aMoneyLabel, 34, 78, FONT_CONTINUUMBOLD14, aMoneyColor, DrawStringJustification::DS_ALIGN_CENTER);
	}

	if (mApp->mGameScene != GameScenes::SCENE_PLAYING)
	{
		g->mTransX += mBoard->mX;
		g->mTransY += mBoard->mY;
	}
}

bool SeedBank::MouseHitTest(int x, int y, HitResult *theHitResult)
{
	if (x - mX <= mWidth - 5 && mNumPackets > 0)
	{
		for (SeedPacket *aSeedPacket : mSeedPackets)
		{
			if (aSeedPacket && aSeedPacket->MouseHitTest(x - mX, y - mY, theHitResult))
			{
				return true;
			}
		}
	}

	theHitResult->mObject = nullptr;
	theHitResult->mObjectType = GameObjectType::OBJECT_TYPE_NONE;
	return false;
}

bool SeedBank::ContainsPoint(int theX, int theY)
{
	return theX >= mX && theX < mX + mWidth && theY >= mY && theY < mY + mHeight;
}

void SeedBank::AddSeed(OldSeedType theSeedType, bool thePlaceOnLeft)
{
	TOD_ASSERT(mBoard->HasConveyorBeltSeedBank());

	int aNumSeeds = GetNumSeedsOnConveyorBelt();
	if (aNumSeeds == mNumPackets)
	{
		return;
	}

	TOD_ASSERT(mSeedPackets[aNumSeeds].IsNull());

	SeedPacket &aSeedPacket = mSeedPackets[aNumSeeds] = {SeedType::FromOldSeedType(theSeedType)};
	aSeedPacket.mBoard = mBoard;
	aSeedPacket.mApp = mApp;
	aSeedPacket.mX = mBoard->GetSeedPacketPositionX(aNumSeeds);
	aSeedPacket.mY = 8;
	aSeedPacket.mOffsetX = 515 - (SEED_PACKET_WIDTH + 1) * aNumSeeds;
	if (thePlaceOnLeft)
	{
		aSeedPacket.mOffsetX = 0;
	}
	if (aNumSeeds > 0)
	{
		SeedPacket &aPrevPacket = mSeedPackets[aNumSeeds - 1];
		if (aSeedPacket.mOffsetX < aPrevPacket.mOffsetX)
		{
			aSeedPacket.mOffsetX = aPrevPacket.mOffsetX + 40;
		}
	}
}

void SeedBank::RemoveSeed(int theIndex)
{
	TOD_ASSERT(mBoard->HasConveyorBeltSeedBank());
	TOD_ASSERT(theIndex >= 0 && theIndex < GetNumSeedsOnConveyorBelt());

	for (int i = theIndex; i < mNumPackets; i++)
	{
		OwnedHandle<SeedPacket> &aSeedPacket = mSeedPackets[i];
		if (aSeedPacket.IsNull())
		{
			break;
		}

		if (i == mNumPackets - 1)
		{
			TOD_ASSERT(aSeedPacket.IsNull())
		}
		else
		{
			OwnedHandle<SeedPacket> &aNextPacket = mSeedPackets[i + 1];
			aSeedPacket = std::move(aNextPacket);
			aSeedPacket->mOffsetX = aNextPacket->mOffsetX + SEED_PACKET_WIDTH + 1;
		}

		aSeedPacket->mRefreshCounter = 0;
		aSeedPacket->mRefreshTime = 0;
		aSeedPacket->mRefreshing = false;
		aSeedPacket->mActive = true;
	}
}

int SeedBank::GetNumSeedsOnConveyorBelt()
{
	for (int i = 0; i < mNumPackets; i++)
	{
		if (mSeedPackets[i].IsNull())
		{
			return i;
		}
	}
	return mNumPackets;
}

int SeedBank::CountOfTypeOnConveyorBelt(OldSeedType theSeedType)
{
	int aCount = 0;
	for (int i = 0; i < mNumPackets; i++)
	{
		if (mSeedPackets[i] && mSeedPackets[i]->mType == theSeedType)
		{
			aCount++;
		}
	}
	return aCount;
}

SeedPacket &SeedBank::CreateSeedAtIndex(int theIndex, OldSeedType theSeedType, OldSeedType theImitaterType)
{
	mSeedPackets[theIndex] = {SeedType::FromOldSeedType(theSeedType)};
	SeedPacket &aPacket = mSeedPackets[theIndex];
	aPacket.mImitaterType = theImitaterType;
	aPacket.mBoard = mBoard;
	aPacket.mApp = mApp;

	OldSeedType aUseSeedType = theSeedType;
	if (theSeedType == OldSeedType::SEED_IMITATER && theImitaterType != OldSeedType::SEED_NONE)
	{
		aUseSeedType = theImitaterType;
	}
	
	aPacket.mX = mBoard->GetSeedPacketPositionX(theIndex);
	aPacket.mY = 8;

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED ||
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST ||
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZOMBIQUARIUM ||
		mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_LAST_STAND || mApp->IsIZombieLevel() ||
		mApp->IsScaryPotterLevel() || mApp->IsWhackAZombieLevel() ||
		(mApp->IsSurvivalMode() && mBoard->mChallenge->mSurvivalStage > 0))
		return aPacket;

	const PlantType &aUsePlantType = PlantTypes::FromOldSeedType(aUseSeedType);

	if ((Plant::IsUpgrade(aUsePlantType) && !gLawnApp->IsSurvivalMode()) ||
		aPacket.mAttributes.mRefreshTime == 5000)
	{
		aPacket.mRefreshTime = 3500;
		aPacket.mRefreshing = true;
		aPacket.mActive = false;
	}
	else if (Plant::IsUpgrade(aUsePlantType) && gLawnApp->IsSurvivalMode())
	{
		aPacket.mRefreshTime = 8000;
		aPacket.mRefreshing = true;
		aPacket.mActive = false;
	}
	else if (aPacket.mAttributes.mRefreshTime == 3000)
	{
		aPacket.mRefreshTime = 2000;
		aPacket.mRefreshing = true;
		aPacket.mActive = false;
	}

	return aPacket;
}

void SeedBank::UpdateConveyorBelt()
{
	mConveyorBeltCounter++;
	if (mConveyorBeltCounter % CONVEYOR_SPEED == 0)
	{
		for (int i = 0; i < mNumPackets; i++)
		{
			SeedPacket &aSeedPacket = mSeedPackets[i];
			if (aSeedPacket.mOffsetX > 0)
			{
				aSeedPacket.mOffsetX = std::max(aSeedPacket.mOffsetX - 1, 0);
			}
		}

		mBoard->UpdateToolTip();
	}
}

void SeedBank::UpdateWidth()
{
	mNumPackets = std::min(mBoard->GetNumSeedsInBank(), SEEDBANK_MAX);
	mWidth = IMAGE_SEEDBANK->GetWidth() + mBoard->GetSeedBankExtraWidth();
	for (int i = 0; i < mNumPackets; i++)
	{
		if (!mSeedPackets[i].IsNull())
			mSeedPackets[i]->mX = mBoard->GetSeedPacketPositionX(i);
	}
}

void SeedBank::RefreshAllPackets()
{
	for (int i = 0; i < mNumPackets; i++)
	{
		SeedPacket *aSeedPacket = mSeedPackets[i];
		if (!aSeedPacket)
		{
			break;
		}

		if (aSeedPacket->mRefreshing)
		{
			aSeedPacket->mRefreshCounter = 0;
			aSeedPacket->mRefreshing = false;
			aSeedPacket->mActive = true;
			aSeedPacket->FlashIfReady();
		}
	}
}
