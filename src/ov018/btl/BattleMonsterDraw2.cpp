// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/battle_monster_draw.cpp (its second
// half), changed to DQV's. DQV keeps BattleMonsterDraw2 in overlay 18: the monsters'
// places come from a BattleMonsterArray (ov000) instead of the widths, a monster of the
// back row stands s_backRowHeight up, and a monster that joins takes the nearer free
// place to the middle.
#pragma ipa file
#include "ov003/btl/BattleMonster.hpp"
#include "main/data/LevelData.hpp"
#include "main/encount/Encount.hpp"
#include "main/object/DSSAObject.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "ov003/status/MonsterStatus.hpp"

// an int converted to Fix32, rounded (NitroSDK's FX32_CONST)
#define FX32_CONST_INT(x) ((int)(((x) > 0) ? ((x) * 0x1000 + 0.5f) : ((x) * 0x1000 - 0.5f)))

int s_backRowHeight = 0x40;                     // the back row's height

THUMB btl::BattleMonsterDraw2::BattleMonsterDraw2() : enable_(1)
{
}

THUMB btl::BattleMonsterDraw2::~BattleMonsterDraw2()
{
}

THUMB btl::BattleMonsterDraw2* btl::BattleMonsterDraw2::getSingleton()
{
    static BattleMonsterDraw2 m_singleton;
    return &m_singleton;
}

static dss::Fix32 defaultWidth(1.5f);           // DQIV's (no code of DQV's uses it; still made by the static initializer)

// the encounter's four groups into the array, every monster set at its place
THUMB void btl::BattleMonsterDraw2::setup()
{
    int monsterIndex[4] = {0};
    int monsterCount[4] = {0};
    for (int i = 0; i < 4; i++) {
        monsterIndex[i] = encount::Encount::getSingleton()->monsterIndex_[i];
        monsterCount[i] = encount::Encount::getSingleton()->monsterCount_[i];
    }
    array_.setup(monsterIndex, monsterCount);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < monsterCount[i]; j++) {
            setArrayPosition(g_monster.getMonsterStatus(g_monster.add(i, monsterIndex[i], 1))->haveStatusInfo_.drawCtrlId_, 1);
        }
    }
}

THUMB void btl::BattleMonsterDraw2::cleanup()
{
    for (int i = 0; i < 12; i++) {
        if (monsters_[i].isEnable()) {
            monsters_[i].cleanup();
            array_.remove(i);
        }
    }
}

// the monster at its place in the array (the back row's when asked)
THUMB void btl::BattleMonsterDraw2::setArrayPosition(int ctrl, int flag)
{
    if (monsters_[ctrl].isEnable()) {
        dss::Fix32Vector3 pos(0, 0, 0);
        if ((monsters_[ctrl].unk_dqv_f6c & 2) && flag) {
            int x = array_.getBackPos(ctrl);
            pos.vx = FX32_CONST_INT(x);
            pos.vy = FX32_CONST_INT(s_backRowHeight);
        } else {
            int x = array_.getFrontPos(ctrl);
            pos.vx = FX32_CONST_INT(x);
        }
        pos *= DSSAObject::getDefaultScale();
        monsters_[ctrl].setPosition(pos);
    }
}

THUMB int btl::BattleMonsterDraw2::setup(int monsterGroup, int monsterIndex, int flag)
{
    for (int i = 0; i < 12; i++) {
        if (!monsters_[i].isEnable()) {
            monsters_[i].setup(monsterGroup, monsterIndex);
            signed char backRow = MonsterLevelData::get(monsterIndex)->flags28 & 1;
            if (backRow == 0) {
                monsters_[i].unk_dqv_f6c &= ~2;
            } else {
                monsters_[i].unk_dqv_f6c |= 2;
            }
            if (flag == 0) {
                addToArray(i, monsterGroup, monsterIndex);
            }
            return i;
        }
    }
    return -1;
}

THUMB void btl::BattleMonsterDraw2::cleanup(int ctrl)
{
    if (monsters_[ctrl].isEnable()) {
        monsters_[ctrl].cleanup();
        removeFromArray(ctrl);
    }
}

THUMB void btl::BattleMonsterDraw2::addToArray(int ctrl, int monsterGroup, int monsterIndex)
{
    if (monsters_[ctrl].isEnable()) {
        array_.add(ctrl, monsterGroup, monsterIndex);
        dss::Fix32Vector3 pos(0, 0, 0);
        if (monsters_[ctrl].unk_dqv_f6c & 2) {
            int x = array_.getBackPos(ctrl);
            pos.vx = FX32_CONST_INT(x);
            pos.vy = FX32_CONST_INT(s_backRowHeight);
        } else {
            int x = array_.getFrontPos(ctrl);
            pos.vx = FX32_CONST_INT(x);
        }
        pos *= DSSAObject::getDefaultScale();
        monsters_[ctrl].setPosition(pos);
    }
}

THUMB void btl::BattleMonsterDraw2::removeFromArray(int ctrl)
{
    if (monsters_[ctrl].isEnable()) {
        array_.remove(ctrl);
    }
}

THUMB void btl::BattleMonsterDraw2::draw()
{
    if (enable_) {
        for (int i = 0; i < 12; i++) {
            if (monsters_[i].isEnable()) {
                monsters_[i].draw();
            }
        }
    }
}

THUMB bool btl::BattleMonsterDraw2::isCallFriend(int monsterIndex)
{
    return array_.isSpace(monsterIndex);
}

THUMB bool btl::BattleMonsterDraw2::isAppearKingSlime2()
{
    bool appear = false;
    for (int i = 0; i < 12; i++) {
        if (monsters_[i].isAppearKingSlime2()) {
            appear = true;
        }
    }
    return appear;
}

THUMB void btl::BattleMonsterDraw2::startAnimationWithLoop(int ctrl, int index, int loop)
{
    monsters_[ctrl].startAnimationWithLoop(index, loop);
}

THUMB void btl::BattleMonsterDraw2::changeArrayCtrl(int ctrl, int newCtrl)
{
    array_.change(ctrl, newCtrl);
}
