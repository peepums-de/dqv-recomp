// Dragon Quest V: a global task (0x020D8800) that visits every floor of the
// floor list at each time of day and for both kinds, measuring each for
// wait_ frames (DqvDrawStats), and prints the worst at the end (DQV's, not
// in DQIV; a debug aid, run by updateDebugDisplay). Floors whose map file is
// missing, and a list of others, are left out.
#pragma ipa file
#include "main/status/DqvPhaseTask.hpp"
#include "main/data/LevelData.hpp"
#include "main/data/FileLoader.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020d45f8.hpp"
#include "main/global/StageLink.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/PartyStatus.hpp"

DqvFloorTour data_020d8800;

THUMB DqvFloorTour::DqvFloorTour()
{
    wait_ = 0x40;
    first_ = 1;
    last_ = 0;
    unk_1c = 0;
    time_ = 0;
    kind_ = 0;
    stats_.initialize();
    setPhase(1);
}

THUMB void DqvFloorTour::onUpdate()
{
    stats_.update();
    if (wait_ == phaseCount_) {
        stats_.stop();
        next();
        if (phase_ == 2) {
            find();
            if (phase_ == 2) {
                visit();
            }
        }
    }
}

THUMB void DqvFloorTour::onUnk10()
{
    if (phaseCount_ == 0) {
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage("FINISH");
    }
    if (g_TownMenuMessage.isOpen() && g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
        g_TownMenuMessage.close();
    }
}

THUMB void DqvFloorTour::start()
{
    floor_ = first_;
    timeMask_ = getTimeBit(time_);
    kindMask_ = getKindBit(kind_);
    find();
    visit();
    setPhase(2);
}

THUMB void DqvFloorTour::onUnk08()
{
    stats_.print();
    setPhase(3);
}

THUMB void DqvFloorTour::visit()
{
    if (FloorListData::s_table.count_ > (unsigned int)floor_) {
        char* name = FloorListData::get(floor_)->name;
        if (name == NULL) {
            onUnk08();
            return;
        }
        char path[0x80];
        dss::sprintf_s(path, sizeof(path), "data/map/%s.lz", name);
        if (dss::g_File.isExist(path, 0)) {
            data_020d4718.unkfunc_dqv_020326dc(hour_);
            if (kindNo_ == 0) {
                data_020d45f8.unk_4c[0] = 2;
            } else {
                data_020d45f8.unk_4c[0] = 4;
            }
            status::g_Party.unkfunc_dqv_0200bc68();
            status::g_Party.add(1, 1);
            cmn::PlayerManager::setLock(1);
            StageLink::resetTownExitIndex();
            data_0209d6cc.startTown(name);
            data_020d4678.unk_78 = 1;
            stats_.start();
            if (sweep_) {
                data_020f3520.start();
            }
            setPhase(2);
        } else {
            onUnk08();
        }
    }
}

THUMB void DqvFloorTour::next()
{
    if (++kindNo_ == 2) {
        kindNo_ = 0;
        if (++hour_ == 6) {
            hour_ = 0;
            floor_++;
        }
    }
}

THUMB void DqvFloorTour::find()
{
    while (true) {
        if (floor_ > last_) {
            onUnk08();
            return;
        }
        if (isVisitable()) {
            return;
        }
        next();
    }
}

THUMB int DqvFloorTour::isVisitable()
{
    if (FloorListData::s_table.count_ <= (unsigned int)floor_) {
        return 0;
    }
    if (isSkipped(FloorListData::get(floor_)->mapNo) == 1) {
        return 0;
    }
    char* name = FloorListData::get(floor_)->name;
    if (name == NULL) {
        return 1;
    }
    if (!(getTimeBit(hour_) & timeMask_)) {
        return 0;
    }
    if (!(getKindBit(kindNo_) & kindMask_)) {
        return 0;
    }
    char path[0x80];
    dss::sprintf_s(path, sizeof(path), "data/map/%s.lz", name);
    if (dss::g_File.isExist(path, 0)) {
        return 1;
    }
    return 0;
}

THUMB int DqvFloorTour::getTimeBit(int time)
{
    int bit = 0;
    switch (time) {
    case 0:
        bit = 1;
        break;
    case 1:
        bit = 2;
        break;
    case 2:
        bit = 4;
        break;
    case 3:
        bit = 8;
        break;
    case 4:
        bit = 0x10;
        break;
    case 5:
        bit = 0x20;
        break;
    case 6:
        bit = 0xf;
        break;
    case 7:
        bit = 0x3f;
        break;
    }
    return bit;
}

THUMB int DqvFloorTour::getKindBit(int kind)
{
    int bit = 0;
    switch (kind) {
    case 0:
        bit = 0x40;
        break;
    case 1:
        bit = 0x80;
        break;
    case 2:
        bit = 0xc0;
        break;
    }
    return bit;
}

THUMB int DqvFloorTour::isSkipped(int mapNo)
{
    if (mapNo == 0 || mapNo == 0x12 || mapNo == 0x59 || mapNo == 0x5a) {
        return 1;
    }
    if (mapNo == 0x64 || mapNo == 0x71 || mapNo == 0x72 || mapNo == 0x73 || mapNo == 0xaa) {
        return 1;
    }
    if (mapNo == 0xfa || mapNo == 0x14b || mapNo == 0x14c) {
        return 1;
    }
    if (mapNo == 0x190 || (mapNo >= 0x1b7 && mapNo <= 0x1ba) || (mapNo >= 0x1c3 && mapNo <= 0x1c8)) {
        return 1;
    }
    if (mapNo == 0x1d6 || mapNo == 0x202) {
        return 1;
    }
    if (mapNo == 0x258 || mapNo == 0x27e) {
        return 1;
    }
    if (mapNo >= 0x2bc && mapNo <= 0x2d1) {
        return 1;
    }
    if (mapNo >= 0x2d6) {
        return 1;
    }
    return 0;
}
