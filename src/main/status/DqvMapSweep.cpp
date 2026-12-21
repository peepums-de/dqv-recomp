// Dragon Quest V: a global task (0x020DC058) that warps to every town map
// in turn, waiting wait_ frames on each and longer while the player falls
// (DQV's, not in DQIV; a debug aid, run by updateDebugDisplay). Maps whose
// file is missing are skipped.
#pragma ipa file
#include "main/status/DqvPhaseTask.hpp"
#include "main/data/LevelData.hpp"
#include "main/data/FileLoader.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/StageLink.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/status/Status.hpp"
#include "ov000/town/TownPlayerManager.hpp"

extern "C" int OS_SNPrintf(char* dst, unsigned int len, const char* fmt, ...);  // OS_SNPrintf
extern int data_0209d7d0;

DqvMapSweep data_020dc058;

THUMB DqvMapSweep::DqvMapSweep()
{
    wait_ = 60;
    first_ = 0;
    last_ = 0x15a;
    end_ = 0x15a;
    setPhase(1);
}

THUMB void DqvMapSweep::onUpdate()
{
    if (phaseCount_ == 10) {
        warp();
    }
    if (wait_ == phaseCount_) {
        if (TownPlayerManager::getSingleton()->player_.actionType_ == ACTION_TYPE_FALL) {
            wait_ = phaseCount_ + 10;
            return;
        }
        next();
    }
}

THUMB void DqvMapSweep::start()
{
    mapNo_ = first_;
    setPhase(2);
}

THUMB void DqvMapSweep::next()
{
    int mapNo = ++mapNo_;
    if (mapNo > last_) {
        setPhase(1);
    } else if (mapNo > end_) {
        setPhase(1);
    } else {
        setPhase(2);
    }
}

THUMB void DqvMapSweep::warp()
{
    int mapNo = mapNo_ + 1;
    EventListRecord* record = 0;
    cmn::PartyTalk::getSingleton()->unkfunc_dqv_02016ad8();
    EventListData::load();
    for (unsigned int i = 0; i < EventListData::s_table.count_; i++) {
        if (((EventListRecord*)EventListData::s_table.get(i, EventListData::s_buffer, EventListData::s_file, EventListData::s_arg))->mapNo_ == mapNo) {
            record = (EventListRecord*)EventListData::s_table.get(i, EventListData::s_buffer, EventListData::s_file, EventListData::s_arg);
            break;
        }
    }
    char name[32];
    dss::memset(name, 0, 32);
    dss::strcpy_s(name, 32, record->mapName_);
    char lower[32];
    for (int j = 0; j < 32; j++) {
        lower[j] = dss::tolower(name[j]);
    }
    EventListData::unload();
    char path[128];
    OS_SNPrintf(path, 128, "data/map/%s.lz", lower);
    if (dss::g_File.isExist(path, 0)) {
        initializeStatus();
        status::Status::setFlagShopIndex(mapNo);
        data_0209d7d0 = 1;
        cmn::PlayerManager::setLock(1);
        StageLink::resetTownExitIndex();
        data_0209d6cc.startTown(lower);
        data_020d4678.unk_78 = 1;
    }
}
