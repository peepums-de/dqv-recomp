// Dragon Quest V: not in DQIV (name not known). The booby traps' helpers
// (DqvTownUnk0212d9d8.cpp has the rest): the record under the player, the rocks
// that fall from its map objects, and the damage.
#pragma ipa file
#include "ov000/town/DqvTownUnk02152b9c.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/riseup/TownRiseup.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"

static dss::Fix32 s_step(0.3f);
static dss::Fix32 s_charaRange = dss::Fix32(0.6f) * dss::Fix32(0.6f);
static fx32 s_hitSq = dss::Fix32(0.6f).value * dss::Fix32(0.6f).value / 0x1000 + 0xa00;

THUMB int DqvTownUnk0212d9d8::getTrapIndex()
{
    if (TownStageManager::getSingleton()->coll_.unk_dqv_15c == 0) {
        return -1;
    }
    for (unsigned int i = 0; i < BoobyTrapData::s_table.count_; i++) {
        int surface = TownStageManager::getSingleton()->coll_.unk_dqv_15c;
        BoobyTrapRecord* rec = BoobyTrapData::get(i);
        if (rec->surface == surface) {
            return i;
        }
    }
    return -1;
}

THUMB void DqvTownUnk0212d9d8::setTrap(int index)
{
    dss::Fix32Vector3 pos;
    if (BoobyTrapData::get(index)->uidRight != 0) {
        pos = TownStageManager::getSingleton()->getMapUidPos(BoobyTrapData::get(index)->uidRight);
        riseupId_ = dropRocks(pos, 1);
    }
    if (BoobyTrapData::get(index)->uidLeft != 0) {
        pos = TownStageManager::getSingleton()->getMapUidPos(BoobyTrapData::get(index)->uidLeft);
        riseupId_ = dropRocks(pos, 2);
    }
}

THUMB int DqvTownUnk0212d9d8::dropRocks(dss::Fix32Vector3& pos, int dir)
{
    int frame = 0;
    int hit = 0;
    dss::Fix32 y(0.32f);
    pos.vy = y;
    dss::Fix32Vector3 start(pos);
    if (dir == 1) {
        pos.vx.value += s_step.value;
    } else {
        pos.vx.value -= s_step.value;
    }
    for (int i = 0; i < 8; i++) {
        if (dir == 1) {
            pos.vx.value += s_step.value;
        } else {
            pos.vx.value -= s_step.value;
        }
        frame += 2;
        flashFrame_ = frame;
        dss::Fix32 len = (pos - TownPlayerManager::getSingleton()->getPosition()).lengthsq();
        if (len.value < s_hitSq) {
            if (hit) {
                break;
            }
            hit = 1;
        }
        dss::Fix32 range = s_charaRange;
        if (TownCharacterManager::getSingleton()->isCharacterInRange(pos, range)) {
            if (!hit) {
                flashFrame_ = 0;
            }
            break;
        }
    }
    if (dir == 1) {
        start.vx.value += s_step.value * 2;
    } else {
        start.vx.value -= s_step.value * 2;
    }
    int id;
    for (int i = 0; i < 8; i++) {
        id = TownRiseupManager::getSingleton()->setupSpriteMove(0x38a, start, pos, 0x10, i * 2);
    }
    return id;
}

THUMB void DqvTownUnk0212d9d8::damageParty()
{
    status::g_Party.setPlayerMode();
    for (int i = 0; i < status::g_Party.getCount(); i++) {
        int hp = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.getHp() - 25;
        if (hp <= 0) {
            hp = 0;
        }
        status::g_Party.getPlayerStatus(i)->haveStatusInfo_.setHp(hp);
    }
}

THUMB bool DqvTownUnk0212d9d8::isPartyDead()
{
    status::g_Party.setPlayerMode();
    for (int i = 0; i < status::g_Party.getCount(); i++) {
        if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.getHp() == 0) {
            TownPlayerManager::getSingleton()->resetParty();
            break;
        }
    }
    for (int i = 0; i < status::g_Party.getCount(); i++) {
        if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.getHp() != 0) {
            return false;
        }
    }
    return true;
}
