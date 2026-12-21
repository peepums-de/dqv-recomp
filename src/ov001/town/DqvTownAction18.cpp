// Dragon Quest V: not in DQIV. TownPlayerAction's action 18: sliding on ice
// (include/ov000/town/TownPlayerAction.hpp). The player slides the way they face,
// to the nearest of four directions, until they stop against something or leave the
// ice; a battle on the way keeps the slide in g_cmnPartyInfo and it goes on after.
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownActionCalculate.hpp"
#include "ov000/town/TownDamageFloor.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/encount/Encount.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/StageStatus.hpp"

THUMB int DqvTownAction18::setup()
{
    stop_ = 0;
    if (g_cmnPartyInfo.unk_100 == 1) {
        count_ = g_cmnPartyInfo.unk_fc;
        startPos_ = g_cmnPartyInfo.unk_104;
        TownPlayerManager::getSingleton()->setRemote(1);
        g_cmnPartyInfo.unk_100 = 0;
        return ACTION_TYPE_DQV_18;
    }
    return -1;
}

THUMB void DqvTownAction18::execute()
{
    dss::Fix32Vector3 nowPos = position_;
    dss::Fix32Vector3 nextPos;
    if (!stop_) {
        dss::Fix32Vector3 dir;
        TownActionCalculate::getDir4ByIdx(dirIdx_, dir);
        nextPos = position_ + dir * dss::Fix32(TownPlayerAction::walkSpeed);
        nextPos.vy += TownPlayerAction::collR;
        nowPos.vy += TownPlayerAction::collR;
        collActionFlag_ = TownActionCalculate::townStageColl(nowPos, nextPos, TownPlayerAction::collR, TownPlayerAction::surfaceR, TownPlayerAction::townCharaPreR);
        if (nowPos.vx == nextPos.vx && nowPos.vz == nextPos.vz) {
            stop_ = 1;
            count_ = 5;
        }
        nextPos.vy -= TownPlayerAction::collR;
        position_ = nextPos;
    }
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(0xe) == -1) {
        stop_ = 1;
        count_ = 5;
    }
    if (count_ >= 0x26) {
        stop_ = 1;
        count_ = 0;
    }
    if (unkfunc_dqv_0214baa8()->unkfunc_dqv_0214c5a4() == 1) {
        if (TownStageManager::getSingleton()->getHitSurfaceIdByType(1) != -1) {
            stop_ = 1;
            count_ = 5;
        }
        TownStageManager::getSingleton()->coll_.m_surfaceType[1] = -1;
        TownPlayerManager::getSingleton()->flagMapLink_ = 1;
        data_020de37c.unk_20--;
    }
    nextPos = position_;
    if (!stop_) {
        TownDamageFloor::getSingleton()->checkDamageFloor(nowPos, nextPos);
    }
}

THUMB int DqvTownAction18::update()
{
    if (collActionFlag_ != -1) {
        TownPlayerManager::getSingleton()->player_.fallAction_.setCollFall();
        return collActionFlag_;
    }
    int ret = TownPlayerManager::getSingleton()->player_.fallAction_.startCheck();
    if (ret != -1) {
        TownPlayerManager::getSingleton()->player_.fallAction_.setCollFall();
        return ret;
    }
    ret = TownPlayerManager::getSingleton()->player_.kaidanAction_.startCheck();
    if (ret != -1) {
        return ret;
    }
    ret = TownPlayerManager::getSingleton()->player_.doorAction_.startCheck();
    if (ret != -1) {
        return ret;
    }
    if (stop_ == 1 && count_ >= 5) {
        TownPlayerManager::getSingleton()->setRemote(0);
        return ACTION_TYPE_WALK;
    }
    count_++;
    if (stop_ == 0) {
        TownDamageFloor::getSingleton()->execute();
        if (!g_Stage.isEncount()) {
            return -1;
        }
        if (encount::Encount::getSingleton()->enable_ == 0) {
            return -1;
        }
        if (encount::Encount::getSingleton()->isEncounted()) {
            encount::Encount::getSingleton()->execDungeon();
            g_cmnPartyInfo.unk_100 = 1;
            g_cmnPartyInfo.unk_fc = count_;
            g_cmnPartyInfo.unk_104 = startPos_;
            return -1;
        }
    }
    return -1;
}

THUMB int DqvTownAction18::unkfunc_dqv_0212f84c()
{
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(0xe) != -1
        && g_cmnPartyInfo.position_ != g_cmnPartyInfo.prev_position_) {
        dirIdx_ = (dirIdx_ + (dirIdx_ < 0 ? -0x2000 : 0x2000)) / 0x4000;
        dirIdx_ = dirIdx_ * 0x4000;
        count_ = 0;
        startPos_ = position_;
        stop_ = 0;
        TownPlayerManager::getSingleton()->setRemote(1);
        return ACTION_TYPE_DQV_18;
    }
    return -1;
}
