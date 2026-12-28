#ifndef _NAVIMGR_H
#define _NAVIMGR_H

#include "CreatureProp.h"
#include "Navi.h"
#include "ObjectMgr.h"
#include "Piki.h"
#include "types.h"

/**
 * @brief TODO
 *
 * @note Size: 0x43C.
 */
struct NaviProp : public CreatureProp {

	/**
	 * @brief Fabricated. Offsets relative to NaviProp for convenience.
	 */
	struct Parms : public Parameters {
		inline Parms()
		    : Parameters("Navi::Parms")
		    , mPulloutRadius(this, 120.0f, 0.0f, 500.0f, "p00", "アクション半径")
		    , mPulloutRadiusSequential(this, 200.0f, 0.0f, 1000.0f, "p60", "連続抜き距離")
		    , mPulloutRadiusOutsideOnyon(this, 15.0f, 0.0f, 500.0f, "p62", "抜き距離(onyon外)")
		    , mWhistleMaxRadius(this, 100.0f, 0.0f, 500.0f, "p01", "ピキ呼び最大半径")
		    , mWhistleMinRadius(this, 5.0f, 0.0f, 500.0f, "p53", "ピキ呼び最小半径")
		    , mWhistleExpandTime(this, 0.2f, 0.0f, 500.0f, "p02", "ピキ呼び最大時間")
		    , mWhistleHoldTime(this, 0.15f, 0.0f, 500.0f, "p03", "サークル消え時間")
		    , mMoveSpeed(this, 170.0f, 0.0f, 500.0f, "p04", "移動速度")
		    , mRunSpeed(this, 210.0f, 0.0f, 500.0f, "p56", "走る速さ（好調時）")
		    , mDisplayScale(this, 1.0f, 0.0f, 10.0f, "p38", "表示スケール")
		    , p05(this, 0.001f, 0.0f, 1.0f, "p05", "Stick 0")
		    , p20(this, 0.1f, 0.0f, 1.0f, "p20", "Stick 01")
		    , p06(this, 0.8f, 0.0f, 1.0f, "p06", "Stick 1")
		    , p07(this, 1.0f, 0.0f, 1.0f, "p07", "Stick 2")
		    , p08(this, 120.0f, 90.0f, 180.0f, "p08", "すべり角度")
		    , mThrowHoldMaxTime(this, 2.5f, 0.0f, 10.0f, "p09", "投げため限界時間")
		    , mThrowMaxDistance(this, 600.0f, 0.0f, 1000.0f, "p10", "投げ距離(Max)")
		    , mThrowMinDistance(this, 150.0f, 0.0f, 500.0f, "p11", "投げ距離(Min)")
		    , mThrowMaxHeight(this, 100.0f, 0.0f, 1000.0f, "p24", "投げ高さ(Max)")
		    , mThrowMinHeight(this, 80.0f, 0.0f, 1000.0f, "p25", "投げ高さ(min)")
		    , mYellowThrowHeight(this, 200.0f, 0.0f, 1000.0f, "p54", "投げ高さ(黄色)")
		    , mThrowFlightTime(this, 1.0f, 0.0f, 100.0f, "p26", "着地時間")
		    , mGrabPikiRange(this, 80.0f, 0.0f, 200.0f, "p37", "ピキをつかむ有効範囲")
		    , mPulloutLoopCount(this, 1, 0, 10, "p42", "抜くループ回数")
		    , mPikiFormationWaitRange(this, 30.0f, 0.0f, 200.0f, "p39", "ピキが待つ範囲")
		    , mPikiFormationChangeRange(this, 60.0f, 0.0f, 200.0f, "p40", "ピキがフォーメーションを変える範囲")
		    , mBodyCollisionRadius(this, 15.0f, 0.0f, 100.0f, "p21", "当たりサイズ")
		    , mGroundCollisionRadius(this, 16.0f, 0.0f, 100.0f, "p41", "地面当たりサイズ")
		    , mInverseMass(this, 4.0f, 0.0f, 2000.0f, "p22", "重さの逆数")
		    , p23(this, 0.04f, 0.0f, 1.0f, "p23", "エイミング回転スピード")
		    , mAsibumiStartSpeed(this, 5.0f, 0.0f, 500.0f, "p14", "ASIBUMI 開始スピード")
		    , mWalkStartSpeed(this, 35.0f, 0.0f, 500.0f, "p15", "WALK 開始スピード")
		    , mRunStartSpeed(this, 70.0f, 0.0f, 500.0f, "p16", "RUN 開始スピード")
		    , mEscapeStartSpeed(this, 160.0f, 0.0f, 500.0f, "p17", "ESCAPE 開始スピード")
		    , mWalkFramerateMin(this, 30.0f, 0.0f, 300.0f, "p18", "WALK 再生フレーム数(min)")
		    , mWalkFramerateMax(this, 60.0f, 0.0f, 300.0f, "p19", "WALK 再生フレーム数(max)")
		    , mRunFramerateMin(this, 30.0f, 0.0f, 300.0f, "p27", "RUN 再生フレーム数(min)")
		    , mRunFramerateMax(this, 60.0f, 0.0f, 300.0f, "p28", "RUN 再生フレーム数(max)")
		    , mNigeruFramerateMin(this, 30.0f, 0.0f, 300.0f, "p29", "ESCAPE 再生フレーム数(min)")
		    , mNigeruFramerateMax(this, 60.0f, 0.0f, 300.0f, "p30", "ESCAPE 再生フレーム数(max)")
		    , mPressedTotalTime(this, 3.0f, 0.0f, 10.0f, "p31", "つぶれ総時間")
		    , mPressedFlatTime(this, 1.0f, 0.0f, 10.0f, "p32", "ぺったんこ時間")
		    , p33(this, 0.5f, 0.0f, 10.0f, "p33", "押し開始時間")
		    , p34(this, 0.3f, 0.0f, 1.0f, "p34", "押し開始スティック量")
		    , mInputStabilizationAngle(this, 10.0f, 0.0f, 180.0f, "p35", "手ぶれ防止角度")
		    , mInputStabilizationSize(this, 0.1f, 0.0f, 1.0f, "p36", "手ぶれ防止大きさ")
		    , mIdleTurnToCursorTime(this, 2.0f, 0.0f, 60.0f, "p48", "カーソル移動スピード")
		    , mPikiImpatienceTime(this, 8.0f, 0.0f, 60.0f, "p49", "ピキがしびれを切らす時間")
		    , mNeutralStickThreshold(this, 0.1f, 0.0f, 1.0f, "p43", "ニュートラルスティック")
		    , mCursorMoveStickThreshold(this, 0.75f, 0.0f, 1.0f, "p44", "カーソル移動スティック")
		    , mClampStickToMaxThreshold(this, 0.85f, 0.0f, 1.0f, "p48", "クランプスティック")
		    , mCursorMinRadius(this, 50.0f, 0.0f, 1000.0f, "p45", "カーソル移動最小半径")
		    , mCursorMaxRadius(this, 300.0f, 0.0f, 2000.0f, "p46", "カーソル移動最大半径")
		    , mCursorMoveSpeed(this, 200.0f, 0.0f, 1000.0f, "p47", "カーソル移動スピード")
		    , mHealth(this, 100.0f, 0.0f, 1000.0f, "p50", "ライフ")
		    , mPunchDamage(this, 1.0f, 0.0f, 1000.0f, "p51", "攻撃力")
		    , mPunchRadius(this, 10.0f, 0.0f, 100.0f, "p52", "攻撃範囲")
		    , mUnlockCursorCounter(this, 1, 0, 10, "p55", "カーソルカウント")
		    , mMinKinokoFlickActions(this, 4, 0, 16, "p57", "kinoko Flick Count")
		    , mBuryEscapeKeyCount(this, 3, 0, 16, "p58", "bury Key Count")
		    , mBuryEscapeStruggleCount(this, 3, 0, 16, "p59", "bury Exit Count")
		    , mAttentionCameraDuration(this, 100, 0, 1000, "p61", "寄りカメラズームアウト(frame)")
		{
		}

		// _58-_5C = Parameters
		Parm<f32> mPulloutRadius;             // _5C, p00, distance to initiate pluck while near an onyon
		Parm<f32> mPulloutRadiusSequential;   // _6C, p60, distance to search for another sprout to pluck in sequence
		Parm<f32> mPulloutRadiusOutsideOnyon; // _7C, p62, distance to initiate pluck while not near an onyon
		Parm<f32> mWhistleMaxRadius;          // _8C, p01, maximum whistle radius
		Parm<f32> mWhistleMinRadius;          // _9C, p53, minimum whistle radius
		Parm<f32> mWhistleExpandTime;         // _AC, p02, duration of whistle expansion
		Parm<f32> mWhistleHoldTime;           // _BC, p03, duration whistle may be held until forced to stop
		Parm<f32> mMoveSpeed;                 // _CC, p04, effectively unused in favor of p56
		Parm<f32> mRunSpeed;                  // _DC, p56, running speed if cplate allows it (it always does)
		Parm<f32> mDisplayScale;              // _EC, p38, Olimar size
		Parm<f32> p05;                        // _FC, p05
		Parm<f32> p20;                        // _10C, p20
		Parm<f32> p06;                        // _11C, p06
		Parm<f32> p07;                        // _12C, p07
		Parm<f32> p08;                        // _13C, p08
		Parm<f32> mThrowHoldMaxTime;          // _14C, p09, for throw charging (effectively unused)
		Parm<f32> mThrowMaxDistance;          // _15C, p10, for horizontal throw charging (unused mechanic)
		Parm<f32> mThrowMinDistance;          // _16C, p11, for horizontal throw charging (unused mechanic)
		Parm<f32> mThrowMaxHeight;            // _17C, p24, for vertical throw charging (effectively unused due to parameters)
		Parm<f32> mThrowMinHeight;            // _18C, p25, for vertical throw charging (effectively unused due to parameters)
		Parm<f32> mYellowThrowHeight;         // _19C, p54, how high yellow pikis are thrown
		Parm<f32> mThrowFlightTime;           // _1AC, p26, approximate duration in seconds >= 1.0 of throw arc
		Parm<f32> mGrabPikiRange;             // _1BC, p37, range in which navi can grab a piki to throw/roll
		Parm<int> mPulloutLoopCount;          // _1CC, p42, counter for NaviNukuState (dead code)
		Parm<f32> mPikiFormationWaitRange;    // _1DC, p39, distance when piki formation will move to catch up with navi
		Parm<f32> mPikiFormationChangeRange;  // _1EC, p40, distance when piki formation will rearrange who belongs to which slots
		Parm<f32> mBodyCollisionRadius;       // _1FC, p21, size used for collpart collision
		Parm<f32> mGroundCollisionRadius;     // _20C, p41, size used for terrain collision
		Parm<f32> mInverseMass;               // _21C, p22, inverse mass of navi creature in most states
		Parm<f32> p23;                        // _22C, p23
		Parm<f32> mAsibumiStartSpeed;         // _23C, p14, movement speed to use `asibumi` animation
		Parm<f32> mWalkStartSpeed;            // _24C, p15, movement speed to use `walk` animation
		Parm<f32> mRunStartSpeed;             // _25C, p16, movement speed to use `run` animation
		Parm<f32> mEscapeStartSpeed;          // _26C, p17, movement speed to use `nigeru` animation
		Parm<f32> mWalkFramerateMin;          // _27C, p18, minimum playback speed of `walk` animation
		Parm<f32> mWalkFramerateMax;          // _28C, p19, maximum playback speed of `walk` animation
		Parm<f32> mRunFramerateMin;           // _29C, p27, minimum playback speed of `run` animation
		Parm<f32> mRunFramerateMax;           // _2AC, p28, maximum playback speed of `run` animation
		Parm<f32> mNigeruFramerateMin;        // _2BC, p29, minimum playback speed of `nigeru` animation
		Parm<f32> mNigeruFramerateMax;        // _2CC, p30, maximum playback speed of `nigeru` animation (unused)
		Parm<f32> mPressedTotalTime;          // _2DC, p31, `NaviPressedState` total duration
		Parm<f32> mPressedFlatTime;           // _2EC, p32, `NaviPressedState` how long before lerping from flat to normal
		Parm<f32> p33;                        // _2FC, p33
		Parm<f32> p34;                        // _30C, p34
		Parm<f32> mInputStabilizationAngle;   // _31C, p35, used to revise control stick position
		Parm<f32> mInputStabilizationSize;    // _32C, p36, allegedly related to p35 (unused)
		Parm<f32> mIdleTurnToCursorTime;      // _33C, p48, how long until navi turns to face cursor while idle
		Parm<f32> mPikiImpatienceTime;        // _34C, p49, time until motionless piki starts zawatuki
		Parm<f32> mNeutralStickThreshold;     // _35C, p43, both analog sticks' deadzone
		Parm<f32> mCursorMoveStickThreshold;  // _36C, p44, below this magnitude, the control stick only moves the cursor
		Parm<f32> mClampStickToMaxThreshold;  // _37C, p48, above this magnitude, an analog stick registers as maxed out
		Parm<f32> mCursorMinRadius;           // _38C, p45, minimum reach of cursor (works best at 0)
		Parm<f32> mCursorMaxRadius;           // _39C, p46, maximum reach of cursor
		Parm<f32> mCursorMoveSpeed;           // _3AC, p47, how fast the cursor moves
		Parm<f32> mHealth;                    // _3BC, p50, navi creature's health
		Parm<f32> mPunchDamage;               // _3CC, p51
		Parm<f32> mPunchRadius;               // _3DC, p52
		Parm<int> mUnlockCursorCounter;       // _3EC, p55, number of plucks required to make cursor visible (unused mechanic)
		Parm<int> mMinKinokoFlickActions;     // _3FC, p57, need to put in (this + 1) "actions" to flick a puffmin
		Parm<int> mBuryEscapeKeyCount;        // _40C, p58, how many key mashes per bury anim loop are necessary to productively struggle
		Parm<int> mBuryEscapeStruggleCount;   // _41C, p59, how many struggles while buried are necessary to escape (there's also a timer)
		Parm<int> mAttentionCameraDuration;   // _42C, p61, duration (in frames) of ATTENTION camera after pullout finishes
	};

	NaviProp();

	virtual void read(RandomAccessStream& input) // _08 (weak)
	{
		mCreatureProps.read(input);
		mNaviProps.read(input);
	}

	// _54     = VTBL
	// _00-_58 = CreatureProp
	Parms mNaviProps; // _58
};

/**
 * @brief TODO
 */
class NaviMgr : public MonoObjectMgr {
public:
	NaviMgr();

	virtual ~NaviMgr() { }                  // _48
	virtual void update();                  // _4C
	virtual Creature* createObject();       // _80
	virtual void read(RandomAccessStream&); // _84

	Navi* getNavi();
	Navi* getNavi(int);
	void refresh2d(Graphics&);
	void renderCircle(Graphics&);
	void drawShadow(Graphics&);

	// unused/inlined:
	void init();

	// _00     = VTBL 1
	// _08     = VTBL 2
	// _00-_3C = MonoObjectMgr
	u8 _3C[0x4];                          // _3C, unknown
	Shape* mNaviShape;                    // _40
	u8 _44[0x4];                          // _44, unknown
	PikiShapeObject* mNaviShapeObject[2]; // _48
	PaniMotionTable* mMotionTable;        // _50
	int mNaviID;                          // _54
	NaviProp* mNaviParms;                 // _58
};

extern NaviMgr* naviMgr;

#endif
