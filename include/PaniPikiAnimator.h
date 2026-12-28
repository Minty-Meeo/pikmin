#ifndef _PANIPIKIANIMATOR_H
#define _PANIPIKIANIMATOR_H

#include "PaniAnimator.h"
#include "types.h"

/**
 * @brief Animation indices for Piki and Navi
 */
enum PikiNaviAnim {
	PIKIANIM_Run         = 0,  //
	PIKIANIM_Nigeru      = 1,  // 逃げる, "Escape", fastest run
	PIKIANIM_Walk        = 2,  //
	PIKIANIM_Wait        = 3,  //
	PIKIANIM_Pick        = 4,  // lifting up
	PIKIANIM_Nuku        = 5,  // "抜く", "pull out", navi plucking piki
	PIKIANIM_Nukareru    = 6,  // "抜かれる", "be pulled out", piki being plucked
	PIKIANIM_Dead        = 7,  //
	PIKIANIM_Dead2       = 8,  //
	PIKIANIM_Dead3       = 9,  //
	PIKIANIM_Damage      = 10, // getting hit by something
	PIKIANIM_Asibumi     = 11, // "足踏み", "stepping in place"
	PIKIANIM_OCarry      = 12, // Olimar carry
	PIKIANIM_LSuberu     = 13, // "L滑る", "left slip"
	PIKIANIM_RSuberu     = 14, // "R滑る", "right slip"
	PIKIANIM_Tanemaki    = 15, // "種まき", "sowing seeds"
	PIKIANIM_Job1        = 16, // jumping stem smack
	PIKIANIM_GrowUp1     = 17, // happa level up (leaf -> flower)
	PIKIANIM_GrowUp2     = 18, // happa level up (bud -> flower)
	PIKIANIM_Job2        = 19, // standing stem smack
	PIKIANIM_Korobu      = 20, // "転ぶ", "tumble", trip and fall
	PIKIANIM_Jump        = 21, //
	PIKIANIM_StillJump   = 22, // vertical movement must be done in-engine
	PIKIANIM_Attack      = 23, // standing stem smack
	PIKIANIM_Butukaru    = 24, // "ぶつかる", "bump into"
	PIKIANIM_Punch       = 25, //
	PIKIANIM_Kenka       = 26, // "喧嘩", "brawling"
	PIKIANIM_Throw       = 27, // navi throwing piki
	PIKIANIM_Hang        = 28, // piki held by navi
	PIKIANIM_Fall        = 29, // piki falling after throw
	PIKIANIM_JKoke       = 30, // "J転け(る)", "J fall down", flick (fall back)
	PIKIANIM_JHit        = 31, // flick (blown away)
	PIKIANIM_GetUp       = 32, //
	PIKIANIM_NewJmp      = 33, // "new jump"
	PIKIANIM_RollJmp     = 34, // "roll jump"
	PIKIANIM_WaveJmp     = 35, // "wave jump"
	PIKIANIM_ThrowWait   = 36, // navi holding piki
	PIKIANIM_Push        = 37, //
	PIKIANIM_Umaru       = 38, // "埋まる", "get buried"
	PIKIANIM_Akubi       = 39, // "欠伸", "yawn"
	PIKIANIM_Rinbow      = 40, // "リンボー", "Limbo (dance)", exaggerated stretch
	PIKIANIM_Iraira      = 41, // "イライラ", "irritated"
	PIKIANIM_Furimuku    = 42, // "振り向く", "look over shoulder"
	PIKIANIM_JumpKick    = 43, //
	PIKIANIM_Kaifuku     = 44, // "回復", "recovery", cursor pullout
	PIKIANIM_Kizuku      = 45, // "築く", "to erect", as in posture
	PIKIANIM_PickLoop    = 46, // lifting up loop
	PIKIANIM_Mizunomi    = 47, // "水飲み", "drinking water"
	PIKIANIM_Kuttuku     = 48, // "くっつく", "stick", cling-on attacking
	PIKIANIM_Fue         = 49, // "笛", "flute", whistle
	PIKIANIM_Suwaru      = 50, // "座る", "sit"
	PIKIANIM_Aogu        = 51, // "仰ぐ", "look up"
	PIKIANIM_Neru        = 52, // "寝る", "lie down"
	PIKIANIM_Press1      = 53, //
	PIKIANIM_Press2      = 54, //
	PIKIANIM_SPress      = 55, //
	PIKIANIM_TYakusui    = 56, // "Tやくすい"/"Tや駆水"!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!wrong?
	PIKIANIM_Oboreru     = 57, // "溺れる", "drowning"
	PIKIANIM_Sizumu      = 58, // "沈む", "submerge"
	PIKIANIM_Hikakaru    = 59, // 'Get hit'!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!wrong?
	PIKIANIM_Otikake     = 60, // "落ちかけ", "about to fall"
	PIKIANIM_Otiru       = 61, // "落ちる", "fall"
	PIKIANIM_HNoboru     = 62, // "H上る", "horizontal(?) climb"
	PIKIANIM_Noboru      = 63, // "上る". "climb"
	PIKIANIM_Chatting    = 64, //
	PIKIANIM_Sagasu2     = 65, // "探す2", "search 2"
	PIKIANIM_Otikake2    = 66, // "落ちかけ2", "about to fall 2"
	PIKIANIM_Kaifuku3    = 67, // "回復3", "recovery 3", cursor pullout (alt, unused)
	PIKIANIM_Punch2      = 68, //
	PIKIANIM_Moeru       = 69, // "燃える", "burning", hazard panic
	PIKIANIM_Esa         = 70, // "餌", "(animal) food", being eaten
	PIKIANIM_GameOver    = 71, //
	PIKIANIM_Gattu       = 72, // "ガッツ(ポーズ)", "Guts Pose", a fist bump
	PIKIANIM_Gakkari     = 73, // "がっかり", "disappointed"
	PIKIANIM_Okoru       = 74, // "怒る", "angry"
	PIKIANIM_RotJump     = 75, // rotate jump
	PIKIANIM_GWait1      = 76, // "ground wait 1"
	PIKIANIM_GWait2      = 77, // "ground wait 2"
	PIKIANIM_GFuri1      = 78, // "G不利1", "ground struggle 1"
	PIKIANIM_GFuri2      = 79, // "G不利2", "ground struggle 2"
	PIKIANIM_GNuke       = 80, // "G抜け(る)", "ground come out"
	PIKIANIM_Jump_B1     = 81, // "jump backflip 1"
	PIKIANIM_Nuku_Fast   = 82, // "抜く fast", "pull out fast", navi plucking piki fast
	PIKIANIM_Nukare_Fast = 83, // "抜かれる fast", "be pulled out fast", piki being plucked fast
	PIKIANIM_Mizuage     = 84, // "水揚げ", "raise from water"
	PIKIANIM_Sagasu      = 85, // "探す", "search"
	PIKIANIM_Osu         = 86, // "押す", "push", push hinderrock
	PIKIANIM_Osu_Walk    = 87, // "押す walk", "push walk", push hinderrock
	PIKIANIM_Noru        = 88, // "乗る", "get on ship", navi boarding ufo
	PIKIANIM_ODead       = 89, // "Olimar dead"
	PIKIANIM_COUNT,
};

/**
 * @brief TODO
 */
class PaniPikiAnimator : public PaniAnimator {
public:
	PaniPikiAnimator();

	immut char* getCurrentMotionName()
	{
		if (mMotionIdx >= 0) {
			return motionLabels[mMotionIdx];
		} else {
			return "NULL";
		}
	}

	static PaniMotionTable* createMotionTable();
	static immut char* motionLabels[PIKIANIM_COUNT];

	// _30     = VTBL
	// _00-_54 = PaniAnimator
	// TODO: members
};

/**
 * @brief TODO
 *
 * @note Size: 0xAC.
 */
struct PaniPikiAnimMgr {
	PaniPikiAnimMgr();

	void init(AnimMgr*, AnimContext*, AnimContext*, PaniMotionTable*);
	void changeContext(AnimContext*, AnimContext*);
	void startMotion(immut PaniMotionInfo*, immut PaniMotionInfo*);
	void finishMotion(immut PaniMotionInfo*, immut PaniMotionInfo*);
	void startMotion(immut PaniMotionInfo&, immut PaniMotionInfo&);
	void finishMotion(PaniAnimKeyListener*);
	void updateAnimation(f32);
	void updateContext();

	// unused/inlined:
	static PaniMotionTable* getMotionTable();

	// Names taken from the ILK
	PaniPikiAnimator& getUpperAnimator() { return mUpperAnimator; }
	PaniPikiAnimator& getLowerAnimator() { return mLowerAnimator; }

	// remaining DLL inlines:
	// static void initPaniPikiAnimMgr();

	static PaniMotionTable* motionTable;

	f32 mAnimSpeed;                  // _00
	PaniPikiAnimator mUpperAnimator; // _04
	PaniPikiAnimator mLowerAnimator; // _58
};

#endif
