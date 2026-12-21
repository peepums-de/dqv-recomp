// Dragon Quest V: from DQIV-DECOMP's src/ov006/book/BookMonsterDraw.cpp, changed to DQV's
// (no tables in the file: the monster, its animations and the effects come
// from MonsterLevelData, MonsterAnimData and EffectParamData)
#include "ov006/BookMonsterDraw.hpp"
#include "ov006/BookCamera.hpp"
#include "ov006/BookSystem.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/data/FileLoader.hpp"
#include "main/dss/Pad.hpp"
#include "nitro/pad.h"
#include "main/dss/Display.hpp"
#include "main/sound/SoundManager.hpp"

THUMB BookMonsterDraw::BookMonsterDraw()
{
}

THUMB BookMonsterDraw::~BookMonsterDraw()
{
}

THUMB BookMonsterDraw* BookMonsterDraw::getSingleton()
{
    static BookMonsterDraw m_singleton;
    return &m_singleton;
}

THUMB void BookMonsterDraw::initialize()
{
    system_ = BookSystem::getSingleton();
}

THUMB void BookMonsterDraw::terminate()
{
    if (effect_.isEnable()) {
        cleanupEffect();
    }
    resource_.terminate();
    cleanup();
}

THUMB void BookMonsterDraw::setup(int index)
{
    if (character_.dssaCharacterData_ != NULL) {
        cleanup();
    }
    dss::Fix32Vector3 position;
    character_.setup(index);
    character_.setPosition(position);
    character_.setCameraType(DSSAObjectWithCamera::Normal);
    setCamera(&BookCamera::getSingleton()->getCamera());
    monster_ = MonsterLevelData::get(index);
    unsigned short actions[6];
    unsigned short anims[6];
    actions[0] = monster_->action[0];
    actions[1] = monster_->action[1];
    actions[2] = monster_->action[2];
    actions[3] = monster_->action[3];
    actions[4] = monster_->action[4];
    actions[5] = monster_->action[5];
    anims[0] = monster_->actionAnimation[0];
    anims[1] = monster_->actionAnimation[1];
    anims[2] = monster_->actionAnimation[2];
    anims[3] = monster_->actionAnimation[3];
    anims[4] = monster_->actionAnimation[4];
    anims[5] = monster_->actionAnimation[5];
    int found = 0;
    int count = 0;
    for (int i = 0; i < 6; i++) {
        anims_[i] = 0xffff;
        actions_[i] = 0xffff;
    }
    // each animation once
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 6; j++) {
            if (anims[i] == anims_[j]) {
                found = 1;
            }
        }
        if (found == 0) {
            anims_[count] = anims[i];
            actions_[count] = actions[i];
            count++;
        }
        found = 0;
    }
    actionCount_ = count;
    actionIndex_ = 0;
    defaultAnimation_ = character_.currentAnimationIndex_;
    resource_.initialize();
    wait_ = 0;
    counter_ = 0;
}

ARM void BookMonsterDraw::setCamera(dss::Camera* camera)
{
    DSSAObjectWithCamera::setCamera(camera);
}

THUMB void BookMonsterDraw::cleanup()
{
    CharacterPalette& palette = character_.palette_;
    if (palette.enable_) {
        paletteAnim_.unkfunc_0205b648();
        palette.enable_ = 0;
        dataObject_.cleanup();
    }
    if (effect_.isEnable()) {
        cleanupEffect();
    }
    character_.cleanup();
}

THUMB void BookMonsterDraw::execute()
{
    if (counter_ < 30) {
        counter_++;
        return;
    }
    if (!isActivate()) {
        if ((dss::g_Pad.edge() & PAD_BUTTON_A) || (dss::g_Pad.edge() & PAD_BUTTON_X)) {
            startAnimation(actionIndex_);
            actionIndex_++;
        }
    }
    if (effect_.isEnable() && effect_.isEnd()) {
        cleanupEffect();
    }
    if (actionIndex_ >= actionCount_) {
        actionIndex_ = 0;
    }
}

// DQV: drawn every other frame
THUMB void BookMonsterDraw::draw()
{
    if (effect_.isEnable() && wait_ != 0) {
        wait_--;
    }
    if (getDisplayFrame() & 1) {
        if (effect_.isEnable() && wait_ == 0) {
            effect_.draw();
        }
        character_.draw();
    }
}

THUMB void BookMonsterDraw::startAnimation(int animIndex)
{
    int index = getAnimData(monster_->no, actions_[animIndex], anims_[animIndex]);
    if (index < 0) {
        return;
    }
    int currentAnimation = MonsterAnimData::get(index)->animfile;
    if (currentAnimation >= 14) {
        return;
    }
    character_.start(currentAnimation, 0);
    SoundManager::playSe(MonsterAnimData::get(index)->sound, 0);
    setPaletteAnim(currentAnimation);
    setupEffect(index);
}

THUMB bool BookMonsterDraw::isActivate()
{
    if (effect_.isEnable()) {
        return true;
    }
    return defaultAnimation_ != character_.currentAnimationIndex_;
}

// DQV: no palette animations in the book
THUMB void BookMonsterDraw::setPaletteAnim(int animNo)
{
}

THUMB void BookMonsterDraw::setupEffect(int index)
{
    int paramIndex;
    char path[128];
    effectID_ = MonsterAnimData::get(index)->effect;
    if (effectID_ == 0xd9) {
        return;
    }
    for (int i = 0; i < EffectParamData::s_table.count_; i++) {
        if (effectID_ == EffectParamData::get(i)->index) {
            paramIndex = i;
            break;
        }
    }
    wait_ = MonsterAnimData::get(index)->startframe;
    dss::sprintf_s(path, sizeof(path), "data/effect/effect%03d.lz", effectID_);
    if (!dss::g_File.isExist(path, 1)) {
        return;
    }
    effect_.addEffect(resource_.getResource(effectID_), 1);
    if (cmn::CommonEffectData::isSecondEffect(effectID_)) {
        effect_.addEffect(resource_.getResource(effectID_ + 10000), 1);
    }
    dss::Fix32Vector3 pos;
    // display = null point of the monster
    if ((char)(MonsterAnimData::get(index)->display & 0xf) <= 3) {
        pos = *character_.getPosition() - character_.getNullPosition(1, (char)(MonsterAnimData::get(index)->display & 0xf));
    } else {
        char display = MonsterAnimData::get(index)->display & 0xf;
        pos = *character_.getPosition() - character_.getNullPosition(MonsterAnimData::get(index)->animfile, display);
    }
    effect_.setPosition(pos);
    effect_.setScale(dss::Fix32(MonsterAnimData::get(index)->scale));
    effect_.setDisplayType((char)((EffectParamData::get(paramIndex)->byte_14 & 6) >> 1), 0);
    effect_.setDisplayType((char)((EffectParamData::get(paramIndex)->byte_14 & 6) >> 1), 1);
    effect_.start();
    SoundManager::playSe(EffectParamData::get(paramIndex)->sound, 0);
}

THUMB void BookMonsterDraw::cleanupEffect()
{
    effect_.cleanup(1);
    resource_.restoreResource(effectID_);
    if (cmn::CommonEffectData::isSecondEffect(effectID_)) {
        resource_.restoreResource(effectID_ + 10000);
    }
}

// the monster's record for the action and animation (0: none)
THUMB int BookMonsterDraw::getAnimData(unsigned short monster, unsigned short action, unsigned short anim)
{
    int start = MonsterLevelData::get(monster)->animStart;
    for (int i = start; i < MonsterAnimData::s_table.count_; i++) {
        if (action == MonsterAnimData::get(i)->action && anim == MonsterAnimData::get(i)->anim) {
            return i;
        }
        if (monster != MonsterAnimData::get(i)->monster && MonsterAnimData::get(i)->monster != 0) {
            return 0;
        }
    }
    return 0;
}
