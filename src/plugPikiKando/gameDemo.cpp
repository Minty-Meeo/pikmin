#include "Creature.h"
#include "DebugLog.h"
#include "Demo.h"
#include "Interface.h"
#include "KMath.h"
#include "MoviePlayer.h"
#include "PlayerState.h"
#include "gameflow.h"
#include "sysNew.h"
#include "zen/ogTutorial.h"

DemoParms* demoParms;

/**
 * @todo: Documentation
 * @note UNUSED Size: 00009C
 */
DEFINE_ERROR(12)

/**
 * @todo: Documentation
 * @note UNUSED Size: 0000F4
 */
DEFINE_PRINT("demoFlag")

/**
 * @todo: Documentation
 * @note UNUSED Size: 0000A4
 */
DemoParms::DemoParms()
{
	load("parms/", "demo.bin", true);
}

/**
 * @todo: Documentation
 * @note UNUSED Size: 000120
 */
DemoParms::Parms::Parms()
    : Parameters("demoparms")
    , mOnionBootTriggerRadius(this, 150.0f, 0.0f, 1000.0f, "p00", TR_TODO("コンテナ接近距離"))
    , mSeedDemoTriggerRadius(this, 100.0f, 0.0f, 1000.0f, "p01", TR_TODO("芽ピキ接近距離"))
    , mSeedDemoWaitTime(this, 6.0f, 0.0f, 500.0f, "p02", TR_TODO("芽ピキ抜かずタイムアウト"))
    , mPelletGrassBattleTimeout(this, 30.0f, 0.0f, 500.0f, "p03", TR("ペレット草バトルタイムアウト", "Pellet Grass Battle Timeout"))
    , mDemoTriggerRadius(this, 150.0f, 0.0f, 1000.0f, "p04", TR_TODO("エンジン接近距離"))
{
}

/**
 * @todo: Documentation
 */
DemoFlags::DemoFlags()
{
	demoParms         = new DemoParms;
	mFlagCount        = 32;
	mFlagDataNum      = mFlagCount << 3;
	mCurrentDataIndex = 0;
	mStoredFlags      = new u8[mFlagCount];
	mFlagDataList     = new DemoFlag*[mFlagDataNum];

	int i;
	for (i = 0; i < mFlagCount; i++) {
		mStoredFlags[i] = 0;
	}
	for (i = 0; i < mFlagDataNum; i++) {
		mFlagDataList[i] = 0;
	}
	mCurrentDemoIndex = DEMOFLAG_NULL;
	mWaitTimer        = 0.0f;

	// clang-format off
	registerDemoFlag(DEMOFLAG_DiscoverRedOnyon, TR("赤コンテナに初めて接近", "First Approach Red Container"), DEMOID_FindRedOnyon, 0, false);
	registerDemoFlag(DEMOFLAG_DiscoverYellowOnyon, TR("黄コンテナに初めて接近", "First Approach Yellow Container"), DEMOID_FindYellowOnyon, 0, false);
	registerDemoFlag(DEMOFLAG_DiscoverBlueOnyon, TR("青コンテナに初めて接近", "First Approach Blue Container"), DEMOID_FindBlueOnyon, 0, false);
	registerDemoFlag(DEMOFLAG_ApproachSeed, TR("芽ピキに初めて接近", "First Approach Piki Sprout"), DEMOID_LookAtFirstSprout, 0, false);
	registerDemoFlag(DEMOFLAG_PluckRedPikmin, TR("赤ピキ抜いた", "Red Piki Pulled Out"), DEMOID_MeetRedPikmin, 0, false);
	registerDemoFlag(DEMOFLAG_PluckYellowPikmin, TR("黄ピキ抜いた", "Yellow Piki Pulled Out"), DEMOID_MeetYellowPikmin, 0, false);
	registerDemoFlag(DEMOFLAG_PluckBluePikmin, TR("青ピキ抜いた", "Blue Piki Pulled Out"), DEMOID_MeetBluePikmin, 0, false);
	registerDemoFlag(DEMOFLAG_NoPikminTimeout, TR("ピキ抜かずタイムアウト", "Timeout Without Piki Pullout"), DEMOID_WaitForFirstSprout, 0, false);
	registerDemoFlag(DEMOFLAG_CameraInfo, TR("カメラ説明", "Camera Explanation"), DEMOID_NULL, 0, false);
	registerDemoFlag(DEMOFLAG_FirstPelletTimeout, TR("ペレット草バトルタイムアウト", "Pellet Grass Battle Timeout"), DEMOID_FirstPelletTimeout, 0, false);
	registerDemoFlag(DEMOFLAG_CollectFirstPellet, TR("最初のペレットイン", "First Pellet In"), DEMOID_CollectFirstPellet, 0, false);
	registerDemoFlag(DEMOFLAG_FirstSluiceOpen, TR("初めて水門を開けた", "First Sluice Open"), DEMOID_NULL, 0, false);
	registerDemoFlag(DEMOFLAG_ApproachEngine, TR("初めてエンジンに接近", "First Approach The Engine"), DEMOID_DiscoverMainEngine, 0, false);
	registerDemoFlag(DEMOFLAG_CollectEngine, TR("エンジンを吸い込み", "Sucking The Engine"), DEMOID_CollectFirstPartPractice, 0, false);
	registerDemoFlag(DEMOFLAG_StartBoxPush, TR("岩を押し始めた", "Started Pushing The Rock"), DEMOID_PushFirstBox, 0, false);
	registerDemoFlag(DEMOFLAG_FinishBoxPush, TR("岩を押し切った", "Finished Pushing The Rock"), DEMOID_FINISHED, 0, false);
	registerDemoFlag(DEMOFLAG_OnyonMenuInfo, TR("コンテナ出し入れ説明", "Container Deposit And Withdraw Explanation"), DEMOID_PikminInOnyon, 0, true);
	registerDemoFlag(DEMOFLAG_PostExtinctionSeed, TR("ピキ全滅で１匹まく説明", "After Piki Extinction 1 Sown Explanation"), DEMOID_AfterFirstExtinction, 0, true);
	registerDemoFlag(DEMOFLAG_GrabFirstBomb, TR("ボム持ち帰り", "Brought Back A Bomb"), DEMOID_YellowWithBomb, 0, false);
	registerDemoFlag(DEMOFLAG_FirstHurryUp, "First HurryUp", DEMOID_Unk12, 0, false);
	registerDemoFlag(DEMOFLAG_FirstBombExplode, "First Bomb Explode", DEMOID_Unk12, 0, false);
	registerDemoFlag(DEMOFLAG_PikminLimitTutorial, "Exceed 100 pikis Tutorial", DEMOID_Unk12, 0, false);
	registerDemoFlag(DEMOFLAG_PikminLimitForest, "Exceed 100 pikis Forest", DEMOID_Unk12, 0, false);
	registerDemoFlag(DEMOFLAG_PikminLimitCave, "Exceed 100 pikis Cave", DEMOID_Unk12, 0, false);
	registerDemoFlag(DEMOFLAG_PikminLimitYakushima, "Exceed 100 pikis Yakushima", DEMOID_Unk12, 0, false);
	registerDemoFlag(DEMOFLAG_PikminLimitLast, "Exceed 100 pikis Last", DEMOID_Unk12, 0, false);
	registerDemoFlag(DEMOFLAG_FirstNectar, "First Honey Dew", DEMOID_Unk12, 0, false);
	registerDemoFlag(DEMOFLAG_FirstBombDeath, "First Bomb Dead", DEMOID_Unk12, 0, false);
	registerDemoFlag(DEMOFLAG_CarryPathBlocked, "GURU GURU", DEMOID_Unk12, 0, false);
	registerDemoFlag(DEMOFLAG_OlimarLowHealth, "ORIMA DAMAGED", DEMOID_Unk12, 0, false);
	registerDemoFlag(DEMOFLAG_Pluck15thPikmin, "15 NUKI", DEMOID_Unk12, 0, false);
	registerDemoFlag(DEMOFLAG_FirstNoon, "FIRST NOON", DEMOID_Unk12, 0, false);
	// clang-format on

	for (i = 0; i < MAX_UFO_PARTS; i++) {
		registerDemoFlag(i + DEMOFLAG_UfoPartDiscoveryOffset, "UFO PARTS", DEMOID_Unk12, i, 0);
	}

	// Set main engine discovery text as seen
	setFlagOnly(DEMOFLAG_UfoPartDiscoveryOffset + 4);
}

/**
 * @todo: Documentation
 */
void DemoFlags::initGame()
{
	for (int i = 0; i < mFlagCount; i++) {
		mStoredFlags[i] = 0;
	}

	mCurrentDemoIndex = DEMOFLAG_NULL;
	mWaitTimer        = 0.0f;

	// Set main engine discovery text as seen
	setFlagOnly(DEMOFLAG_UfoPartDiscoveryOffset + 4);
}

/**
 * @todo: Documentation
 */
void DemoFlags::initCourse()
{
	mCurrentDemoIndex = DEMOFLAG_NULL;
	mWaitTimer        = 0.0f;
}

/**
 * @todo: Documentation
 */
void DemoFlags::update()
{
	if (gameflow.mMoviePlayer->mIsActive) {
		return;
	}

	if (mCurrentDemoIndex == DEMOFLAG_NULL) {
		return;
	}

	if (isFlag(mCurrentDemoIndex)) {
		resetTimer();
		PRINT(TR("リセットシマシタ！\n", "RESET IS DONE!\n"));
		return;
	}

	mWaitTimer -= gsys->getFrameTime();
	if (gameflow.mMoviePlayer->mIsActive) {
		return;
	}

	if (!(mWaitTimer <= 0.0f)) {
		return;
	}

	if (mCurrentDemoIndex == DEMOFLAG_FirstBombExplode) {
		gameflow.mGameInterface->message(MOVIECMD_TextDemo, zen::ogScrTutorialMgr::TUT_BombInfo);
		PRINT("*** BOMB TIME OUT * OG_BOMBINFO!\n");
		setFlagOnly(mCurrentDemoIndex);
	} else {
		setFlag(mCurrentDemoIndex, mTargetCreature);
	}
}

/**
 * @todo: Documentation
 */
void DemoFlags::saveCard(RandomAccessStream& data)
{
	for (int i = 0; i < mFlagCount; i++) {
		data.writeByte(mStoredFlags[i]);
	}
}

/**
 * @todo: Documentation
 */
void DemoFlags::loadCard(RandomAccessStream& data)
{
	for (int i = 0; i < mFlagCount; i++) {
		mStoredFlags[i] = data.readByte();
	}
}

/**
 * @todo: Documentation
 */
void DemoFlags::registerDemoFlag(int index, immut char* name, u16 movieIndex, u16 a2, bool a3)
{
	if (mCurrentDataIndex != index) {
		PRINT("<%s> curr=%d idx=%d\n", name, mCurrentDataIndex, index);
		ERROR(TR("登録は順序よく!\n", "REGISTER IN THE PROPER ORDER!\n"));
	}
	if (mCurrentDataIndex >= mFlagDataNum) {
		ERROR(TR("超えた！", "EXCEEDED!"));
	}

	DemoFlag* flag    = new DemoFlag;
	flag->mName       = name;
	flag->mMovieIndex = movieIndex;
	flag->_08         = a2;
	flag->mIndex      = index;
	flag->_0A         = a3;

	mFlagDataList[mCurrentDataIndex] = flag;
	mCurrentDataIndex++;
}

/**
 * @todo: Documentation
 */
bool DemoFlags::isFlag(int index)
{
	return (1 << index - (index >> 3) * 8 & mStoredFlags[index >> 3]) != false;
}

/**
 * @todo: Documentation
 */
void DemoFlags::resetFlag(int index)
{
	int id = index >> 3;
	mStoredFlags[id] &= ~(1 << index - (id * 8));
}

/**
 * @todo: Documentation
 */
void DemoFlags::setFlag(int index, Creature* obj)
{
	int id = index >> 3;
	if (isFlag(index)) {
		return;
	}

	PRINT("FLAG <%s> SET\n", getDemoFlag(index)->mName);
	mStoredFlags[id] |= 1 << index - id * 8;
	PRINT("MOVIE INDEX = %d\n", getDemoFlag(index)->mIndex);

	int test = 0;
	if (getDemoFlag(index)->_0A) {
		test = playerState->mPartsCollectedByDay[10]; // I dont think this is right but its optimized out from GCN anyway
	}

	if (getDemoFlag(index)->mMovieIndex == 0) {
		return;
	}

	STACK_PAD_VAR(3);

	if (index == DEMOFLAG_PluckRedPikmin) {
		Vector3f objPosition = obj->mSRT.t;
		f32 yRotation        = HALF_PI;
		Vector3f rotation(0.0f, yRotation, 0.0f);
		gameflow.mGameInterface->movie(getDemoFlag(index)->mMovieIndex, 0, obj, obj ? &obj->mSRT.t : nullptr, &rotation, CAF_AllVisibleMask,
		                               true);
	} else {
		if (obj && obj->mObjType != OBJTYPE_Goal) {
			Vector3f objPosition = obj->mSRT.t;
			Vector3f rotation(0.0f, getCameraSafeAngle(objPosition, 200.0f, 10.0f), 0.0f);
			gameflow.mGameInterface->movie(getDemoFlag(index)->mMovieIndex, 0, obj, obj ? &obj->mSRT.t : nullptr, &rotation,
			                               CAF_AllVisibleMask, true);
		} else {
			gameflow.mGameInterface->movie(getDemoFlag(index)->mMovieIndex, 0, obj, obj ? &obj->mSRT.t : nullptr,
			                               obj ? &obj->mSRT.r : nullptr, CAF_AllVisibleMask, true);
		}
	}

	STACK_PAD_VAR(1);
}

/**
 * @todo: Documentation
 */
void DemoFlags::setFlagOnly(int index)
{
	if (isFlag(index)) {
		return;
	}

	int id = index >> 3;
	mStoredFlags[id] |= 1 << index - id * 8;
}

/**
 * @todo: Documentation
 */
void DemoFlags::setTimer(f32 time, int index, Creature* target)
{
	mWaitTimer        = time;
	mCurrentDemoIndex = index;
	PRINT("TIMER SET (%f seconds) <%s>\n", mWaitTimer, getDemoFlag(index)->mName);
	mTargetCreature = target;
}

/**
 * @todo: Documentation
 */
void DemoFlags::resetTimer()
{
	mTargetCreature   = nullptr;
	mWaitTimer        = 0.0f;
	mCurrentDemoIndex = DEMOFLAG_NULL;
}

/**
 * @todo: Documentation
 */
DemoFlag* DemoFlags::getDemoFlag(int index)
{
	return mFlagDataList[index];
}
