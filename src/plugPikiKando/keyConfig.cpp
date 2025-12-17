#include "KeyConfig.h"
#include "DebugLog.h"
#include "Dolphin/os.h"
#include "sysNew.h"

KeyConfig* KeyConfig::_instance;

/**
 * @todo: Documentation
 * @note UNUSED Size: 00009C
 */
DEFINE_ERROR(__LINE__) // Never used in the DLL

/**
 * @todo: Documentation
 * @note UNUSED Size: 0000F4
 */
DEFINE_PRINT("keyConfig")

/**
 * @todo: Documentation
 */
void KeyConfig::createInstance()
{
	if (!_instance) {
		_instance = new KeyConfig;
	}
}

/**
 * @todo: Documentation
 */
KeyConfig::KeyConfig()
{
	mThrowKey.set(TR("投げ", "throw"), KBBTN_A);
	mSetCursorKey.set(TR("集合カーソル", "set cursor"), KBBTN_B);
	mExtractKey.set(TR("抜き", "extract"), KBBTN_B);
	mAttackKey.set(TR("アタック", "attack"), KBBTN_A);
	mDisbandKey.set(TR("解散", "disband"), KBBTN_X);
	mMenuKey.set(TR("メニュー", "menu"), KBBTN_Y);

	load("parms/", "key.bin", 1);
}

/**
 * @todo: Documentation
 */
void KeyConfig::read(RandomAccessStream& input)
{
	mThrowKey.read(input);
	mSetCursorKey.read(input);
	mExtractKey.read(input);
	mAttackKey.read(input);
	mDisbandKey.read(input);
	mMenuKey.read(input);
}

/**
 * @todo: Documentation
 */
void KeyConfig::Key::read(RandomAccessStream& input)
{
	mBind = input.readInt();
}
