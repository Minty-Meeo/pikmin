#ifndef _AICONSTANT_H
#define _AICONSTANT_H

#include "GlobalGameOptions.h"
#include "Node.h"
#include "Parameters.h"
#include "types.h"

#define AICONST (AIConstant::_instance->mConstants)

/**
 * @brief A node that contains AI constants.
 *
 * @note Size: 0x194.
 */
struct AIConstant : public Node {

	/**
	 * @brief TODO
	 *
	 * @note Offset comments are relative to AIConstant for ease of use.
	 */
	struct Parms : public Parameters {
		inline Parms()
		    : Parameters("AI::Parms")
		    , mGravity(this, 550.0f, 0.0f, 0.0f, "p00", "じゅうりょく")
		    , p01(this, 1, 0, 0, "p01", "ピキ：オートアタック")
		    , p02(this, 1, 0, 0, "p02", "ピキ：オート抜き手伝い")
		    , mNaviPulloutCancel(this, 0, 0, 0, "p03", "ナビ：抜きキャンセル")
		    , mPushEveryFrame(this, 1, 0, 0, "p04", "毎フレーム押す")
		    , mContactBattle(this, 1, 0, 0, "p05", "宮本接触バトル")
		    , p07(this, 1, 0, 0, "p07", "フリー時に敵から逃げる")
		    , p06(this, 1, 0, 0, "p06", "フリー時、ヘリポートに向かう")
		    , p08(this, 1, 0, 0, "p08", "攻撃したら戻る")
		    , p09(this, 1, 0, 0, "p09", "フォーメーションソート")
		    , mAttackMethod(this, 1, 0, 0, "p10", "１回だけ攻撃=1 死ぬまで攻撃=0")
		    , mAutoJumpAngle(this, 90.0f, 0.0f, 0.0f, "p11", "オートジャンプ角度")
		    , mThrowMethod(this, 1, 0, 0, "p12", "投げ=1 転がし=0")
		    , mCursorPullout(this, 1, 0, 0, "p13", "カーソル抜き")
		    , mFlowerPikiWalkFast(this, 1, 0, 0, "p14", "花ピキ足早")
		    , mMaxPikisOnField(this, MAX_PIKI_ON_FIELD, 0, 0, "p15", "ピキ＋芽 リミット")
		    , mBombMethod(this, 1, 0, 0, "p16", "爆弾方式")
		    , mWeakSlipFactor(this, 1.0f, 0.0f, 0.0f, "p17", "すべり弱")
		    , mStrongSlipFactor(this, 2.5f, 0.0f, 0.0f, "p18", "すべり強")
		    , mUFOLevel2(this, 6, 0, 0, "p19", "UFO LEVEL 2")
		    , mUFOLevel3(this, 12, 0, 0, "p20", "UFO LEVEL 3")
		    , mUFOLevel4(this, 29, 0, 0, "p21", "UFO LEVEL 4")
		    , mUFOLevel5(this, 30, 0, 0, "p22", "UFO LEVEL 5")
		{
		}

		// _20-_24 = Parameters
		Parm<f32> mGravity;             // _24, p00, the second derivative of position, m/s^2, etc.
		Parm<BOOL> p01;                 // _34, p01
		Parm<BOOL> p02;                 // _44, p02
		Parm<BOOL> mNaviPulloutCancel;  // _54, p03, effectively unused despite its usage
		Parm<BOOL> mPushEveryFrame;     // _64, p04, used by navi/piki push state
		Parm<BOOL> mContactBattle;      // _74, p05, 1 = attack colliding creatures, 0 = do not
		Parm<BOOL> p07;                 // _84, p07
		Parm<BOOL> p06;                 // _94, p06
		Parm<BOOL> p08;                 // _A4, p08, name suggests it's an old version of p10
		Parm<BOOL> p09;                 // _B4, p09
		Parm<BOOL> mAttackMethod;       // _C4, p10, 1 = attack only once, 0 = attack until death
		Parm<f32> mAutoJumpAngle;       // _D4, p11, used by `Creature::moveNew`
		Parm<BOOL> mThrowMethod;        // _E4, p12, 1 = pikmin throw in arc, 0 = pikmin roll on ground
		Parm<BOOL> mCursorPullout;      // _F4, p13, i.e. pluckaphone toggle
		Parm<BOOL> mFlowerPikiWalkFast; // _104, p14, 1 = bud and flower pikis walk faster than leaves, 0 = they do not
		Parm<int> mMaxPikisOnField;     // _114, p15, how many pikis and pikiheads combined may exist on the field
		Parm<BOOL> mBombMethod;         // _124, p16, 1 = drop bomb when whistled, 0 = drop bomb immediately
		Parm<f32> mWeakSlipFactor;      // _134, p17, coefficient of slippage down slopes due to weak slip mapcode
		Parm<f32> mStrongSlipFactor;    // _144, p18, coefficient of slippage down slopes due to strong slip mapcode
		Parm<int> mUFOLevel2;           // _154, p19, unlock The Forest Navel
		Parm<int> mUFOLevel3;           // _164, p20, unlock The Distant Spring
		Parm<int> mUFOLevel4;           // _174, p21, unlock The Final Trial
		Parm<int> mUFOLevel5;           // _184, p22, purely cosmetic, not actually the trigger for the perfect ending
	};

	AIConstant();

	virtual void read(RandomAccessStream& input) // _0C (weak)
	{
		mConstants.read(input);
	}

	static void createInstance();

	static AIConstant* _instance;

	// _00     = VTBL
	// _00-_20 = Node
	Parms mConstants; // _20
};

#endif
