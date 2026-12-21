// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/battle_monster_draw.cpp, changed to DQV's
// DQV: BattleMonsterDraw2 is in ov018; the animation records are MonsterAnimData's
// (getAnimData, after BookMonsterDraw's); the palette animations are .pam files
// (loadPaletteAnim); the King Slime merge is monster 0x6A.
#pragma ipa file
#include "ov003/btl/BattleMonster.hpp"
#include "ov003/btl/BattleCamera.hpp"
#include "main/data/FileLoader.hpp"
#include "main/data/LevelData.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/dss/Random.hpp"
#include <stdio.h>

THUMB int btl::BattleMonster::getAnimData(unsigned short monsterIndex, unsigned short actionIndex, unsigned short animIndex)
{
    // DQV: monster 0xE8's actions 3, 0x68 and 0xA0 are monster 0xE9's and 0xEA's
    if (monsterIndex == 0xe8) {
        switch (actionIndex) {
        case 3:
        case 0x68:
            monsterIndex = 0xe9;
            break;
        case 0xa0:
            monsterIndex = 0xea;
            break;
        }
    }

    for (int i = MonsterLevelData::get(monsterIndex)->animStart; i < MonsterAnimData::s_table.count_; i++) {
        if (actionIndex == MonsterAnimData::get(i)->action && animIndex == MonsterAnimData::get(i)->anim) {
            return i;
        }
        if (monsterIndex != MonsterAnimData::get(i)->monster && MonsterAnimData::get(i)->monster != 0) {
            return 0;
        }
    }
    return 0;
}

THUMB int btl::BattleMonster::getAnimData(unsigned short monsterIndex, unsigned short actionIndex)
{
    for (int i = MonsterLevelData::get(monsterIndex)->animStart; i < MonsterAnimData::s_table.count_; i++) {
        if (actionIndex == MonsterAnimData::get(i)->action) {
            return i;
        }
        if (monsterIndex != MonsterAnimData::get(i)->monster && MonsterAnimData::get(i)->monster != 0) {
            return 0;
        }
    }
    return 0;
}

THUMB btl::BattleMonster::BattleMonster() : monsterGroup_(0), monsterIndex_(-1), unk_dqv_f6c(0)
{
    unk_dqv_f6c = 0;
}

THUMB void btl::BattleMonster::setup(int monsterGroup, int monsterIndex)
{
    unk_dqv_f6c = 0;
    monsterGroup_ = monsterGroup;
    monsterIndex_ = monsterIndex;
    monsterDraw_.setup(monsterIndex_);
    monsterDraw_.setCurrentFrame(0, dssrand::rand(30));
    screenPosition_ = 0;
    screenWidth_ = 0;
    animationFlag_ = 0;
    unk_dqv_f6c |= 1;
    monsterDraw_.setCameraType(DSSAObjectWithCamera::Near2);
}

THUMB void btl::BattleMonster::cleanup()
{
    CharacterPalette* palette = &monsterDraw_.palette_;
    if (palette->enable_) {
        paletteAnim_.unkfunc_0205b648();
        palette->enable_ = 0;
        paletteData_.cleanup();
    }
    monsterIndex_ = -1;
    monsterDraw_.cleanup();
    screenPosition_ = 0;
    screenWidth_ = 0;
    unk_dqv_f6c = 0;
}

THUMB void btl::BattleMonster::setPosition(const dss::Fix32Vector3& pos)
{
    monsterDraw_.setPosition(pos);
}

THUMB void btl::BattleMonster::draw()
{
    CharacterPalette* palette = &monsterDraw_.palette_;
    if (palette->enable_) {
        if (!paletteAnim_.unkfunc_0205b628()) {
            paletteAnim_.unkfunc_0205b584(palette->address_, palette->size_);
        }
    }
    if (monsterDraw_.currentAnimationIndex_ != 0) {
        dss::Fix32Vector3 pos = *monsterDraw_.getPosition();
        pos.vz.value += 0x100;
        monsterDraw_.setPosition(pos);
        monsterDraw_.draw();
        pos.vz.value -= 0x100;
        monsterDraw_.setPosition(pos);
    } else {
        monsterDraw_.draw();
    }
}

THUMB void btl::BattleMonster::startAnimation(int actionIndex, int animIndex)
{
    if (actionIndex == 0x1e2) {
        actionIndex = 0x47;
    }
    if (actionIndex == 0x49 || actionIndex == 0x4a) {
        monsterDraw_.start(0xe, 0);
        monsterDraw_.firstAnimationIndex_ = 0xf;
        monsterDraw_.nextAnimationIndex_ = 0xf;
        return;
    }
    if (actionIndex == 0x3f) {
        monsterDraw_.flag_.flag_ |= 0x20;
    }
    if (actionIndex == 0x52) {
        monsterDraw_.flag_.flag_ |= 0x20;
    }
    if (animIndex == 0x22) {
        monsterDraw_.start(0x22, 0);
    } else if (animIndex == 0x23) {
        monsterDraw_.start(0x23, 0);
    } else if (animIndex == 0x20) {
        monsterDraw_.start(0x20, 0);
    } else if (animIndex == 0x1f) {
        if (actionIndex == 0x48) {
            monsterDraw_.start(0x1f, 0);
        }
        if (actionIndex == 0) {
            monsterDraw_.start(0x1f, 0);
        }
    } else {
        int anim = getAnimData(monsterIndex_, actionIndex, animIndex);
        int animNo;
        SoundManager::playSe(MonsterAnimData::get(anim)->sound, 0);
        if (anim < 0) {
            animNo = 0x1e;
        } else {
            setCameraAnimation(anim);
            animNo = MonsterAnimData::get(anim)->animfile;
        }
        monsterDraw_.start(animNo, 0);
        setPaletteAnim(animNo);
    }
}

THUMB void btl::BattleMonster::startMonsterAnimation(int monsterIndex, int actionIndex)
{
    int anim = getAnimData(monsterIndex, actionIndex);
    int animNo;
    SoundManager::playSe(MonsterAnimData::get(anim)->sound, 0);
    if (anim < 0) {
        animNo = 0x1e;
    } else {
        setCameraAnimation(anim);
        animNo = MonsterAnimData::get(anim)->animfile;
    }
    monsterDraw_.start(animNo, 0);
    setPaletteAnim(animNo);
}

THUMB bool btl::BattleMonster::isAnimationLastFrame()
{
    if (monsterDraw_.getCurrentFrame() == monsterDraw_.getMaxFrame() - 1) {
        return true;
    }
    return false;
}

THUMB void btl::BattleMonster::setCameraAnimation(int index)
{
    MonsterAnimRecord* anim = MonsterAnimData::get(index);
    BattleCamera::getSingleton()->setCameraAnimation(anim->camera, anim->camera2, anim->wait);
}

THUMB void btl::BattleMonster::startAnimation(int animIndex)
{
    monsterDraw_.start(animIndex, 0);
}

THUMB void btl::BattleMonster::startAnimationWithLoop(int animIndex, int flag)
{
    monsterDraw_.start(animIndex, flag);
}

THUMB bool btl::BattleMonster::startGattai()
{
    if (monsterIndex_ == 0x6a && monsterDraw_.currentAnimationIndex_ != 9) {
        monsterDraw_.start(9, 0);
        dss::Fix32Vector3 pos(0, 0, 0);
        monsterDraw_.setPosition(pos);
        return true;
    }
    return false;
}

THUMB void btl::BattleMonster::disappearGattaiSlime()
{
    if (monsterIndex_ == 0x6a) {
        monsterDraw_.start(0x26, 1);
    }
}

THUMB bool btl::BattleMonster::isAppearKingSlime2()
{
    if (monsterIndex_ == 0x6a && monsterDraw_.currentAnimationIndex_ == 9 && monsterDraw_.getCurrentFrame() == monsterDraw_.getMaxFrame() - 1) {
        return true;
    }
    return false;
}

THUMB void btl::BattleMonster::setPaletteAnim(int animNo)
{
}

THUMB void btl::BattleMonster::loadPaletteAnim(int small)
{
    CharacterPalette* palette = &monsterDraw_.palette_;
    char path[128];

    if (palette->enable_) {
        paletteAnim_.unkfunc_0205b648();
        paletteData_.cleanup();
        palette->enable_ = 0;
    }

    if (small) {
        sprintf(path, "data/pam/m%03ds.pam", monsterIndex_);
    } else {
        sprintf(path, "data/pam/m%03dl.pam", monsterIndex_);
    }

    if (dss::g_File.isExist(path, 1)) {
        paletteData_.setup(path, 1, 0);
        palette->enable_ = 1;
        paletteAnim_.anim_.setup(paletteData_.getAddr());
        paletteAnim_.unkfunc_0205b514(palette->address_, palette->size_);
    }
}

THUMB void btl::BattleMonster::setTransOfEnd()
{
    monsterDraw_.flag_.flag_ |= 0x20;
}

THUMB void btl::BattleMonster::setFirstAnimationIndex(int flag)
{
    monsterDraw_.firstAnimationIndex_ = flag;
    monsterDraw_.nextAnimationIndex_ = flag;
}
