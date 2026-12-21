// Dragon Quest V: DQIV's g_Stage flags in an object of their own (main
// 0x02031954-0x02032550). data_020d4478: the parchment map's symbols and
// veil, the furniture, door and break flags, the time of day, the church a
// wipe-out or a church save restarts at, a 3x3 board, the town camera's angle.
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvSugoroku.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/cmn/DqvUnk020a1618.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/cmn/WorldLocation.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/BattleResult.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov005/fld/DqvFieldPlayerManager.hpp"

void unkfunc_dqv_02041e24();                   // the rails after the place is loaded (src/main/cmn/DqvTownRails.cpp)

DqvStageFlags data_020d4478;

THUMB void DqvStageFlags::initialize()
{
    DqvUnk020a1618::getSingleton()->initialize();
    worldTime_ = 0;
    unk_258 = 0;
    for (int i = 0; i < 9; i++) {
        unk_dqv_264[i] = 0;
    }
    unk_dqv_264[0] = 1;
    unk_190[1].vx.value = VehiclesData::get(10)->x_;
    unk_190[1].vy.value = VehiclesData::get(10)->y_;
    unk_190[1].vz.value = 0;
    unk_190[0].vx.value = VehiclesData::get(10)->x_;
    unk_190[0].vy.value = VehiclesData::get(10)->y_;
    unk_190[0].vz.value = 0;
    unk_1a8.vx.value = 0xDEA000;                // 3562.0
    unk_1a8.vy.value = 0x73A000;                // 1850.0
    unk_1a8.vz.value = 0;
    for (int i = 0; i < 10; i++) {
        unk_dqv_168[i] = 1;
    }
    unkfunc_dqv_02032440(0);
    unk_24c = 0;
    unk_224 = 0;
    unk_228 = 0;
    unk_240 = 0;
    unk_248 = 0;
    unk_244 = 0;
    unk_1f0 = 0x2D3;
    unk_1ec = 0x10001;
    unk_1fc = 0;
    unkfunc_dqv_02032438(0);
    unk_1f4 = -1;
    unk_284 = 0;
    g_cmnPartyInfo.rideOnType_ = (cmn::PARTY_RIDE_ON_TYPE)0;
    g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
    data_020dc07c.unk_0c = 0;
    g_cmnPartyInfo.unk_dqv_9c = 0;
    unk_288 = 0;
    unkfunc_dqv_02031ed8(2);
    initSymbolFlag();
    initFurnFlag();
    unkfunc_dqv_02031e58();
    setMapVeil(1);
    initPuzzle();
}

THUMB void DqvStageFlags::unkfunc_dqv_02031af8(int saveType, profile::PROFILE_STATE* data)
{
    for (int i = 0; i < 16; i++) {
        data->SYMBOLFLAG[i] = symbolFlag_[i].flag_;
    }
    for (int i = 0; i < 16; i++) {
        data->MAPVEIL[i] = mapVeil_[i].flag_;
    }
    for (int i = 0; i < 128; i++) {
        data->FURNFLAG[i] = furnFlag_[i].flag_;
    }
    for (int i = 0; i < 32; i++) {
        if (saveType == 3) {
            data->BREAKFLAG[i] = breakFlag_[i].flag_;
        } else {
            data->BREAKFLAG[i] = 0;
        }
    }
    for (int i = 0; i < 32; i++) {
        data->DOOROPENFLAG[i] = openFlag_[i].flag_;
    }
    for (int i = 0; i < 10; i++) {
        data->unk_214[i] = unk_0f0[i].vx.value;
        data->unk_23c[i] = unk_0f0[i].vy.value;
        data->unk_264[i] = unk_0f0[i].vz.value;
    }
}

// DQV: the door flags go the other way, into the save
THUMB void DqvStageFlags::unkfunc_dqv_02031bb0(int saveType, profile::PROFILE_STATE* data)
{
    for (int i = 0; i < 16; i++) {
        symbolFlag_[i].flag_ = data->SYMBOLFLAG[i];
    }
    for (int i = 0; i < 16; i++) {
        mapVeil_[i].flag_ = data->MAPVEIL[i];
    }
    for (int i = 0; i < 128; i++) {
        furnFlag_[i].flag_ = data->FURNFLAG[i];
    }
    for (int i = 0; i < 32; i++) {
        if (saveType == 3) {
            breakFlag_[i].flag_ = data->BREAKFLAG[i];
        } else {
            breakFlag_[i].flag_ = 0;
        }
    }
    for (int i = 0; i < 32; i++) {
        data->DOOROPENFLAG[i] = openFlag_[i].flag_;
    }
    for (int i = 0; i < 10; i++) {
        unk_0f0[i].vx.value = data->unk_214[i];
        unk_0f0[i].vy.value = data->unk_23c[i];
        unk_0f0[i].vz.value = data->unk_264[i];
    }
}

THUMB void DqvStageFlags::setMapVeil(int flag)
{
    if (flag != 0) {
        for (int i = 0; i < 16; i++) {
            mapVeil_[i].flag_ = mapVeil_[i].flag_ | 0xFFFF;
        }
    } else {
        for (int i = 0; i < 16; i++) {
            mapVeil_[i].flag_ = 0;
        }
    }
}

THUMB void DqvStageFlags::unkfunc_dqv_02031c90(int x, int y, int a)
{
    if (data_020d4718.unk_04 != 5) {
        int xBit = (x << 4) / 256;
        int yIndex = (y << 4) / 256;
        mapVeil_[yIndex].flag_ &= ~(1 << xBit);
    }
}

THUMB int DqvStageFlags::isMapVeil(int x, int y)
{
    unsigned short val = mapVeil_[y].flag_;
    int mask = 1 << x;
    return (val & mask) != 0;
}

THUMB void DqvStageFlags::setSymbolFlag(int index)
{
    symbolFlag_[index / 8].flag_ |= (1 << (index % 8));
}

THUMB int DqvStageFlags::getSymbolFlag(int index)
{
    unsigned char val = symbolFlag_[index / 8].flag_;
    return (val & (1 << (index % 8))) != 0;
}

THUMB void DqvStageFlags::initSymbolFlag()
{
    for (int i = 0; i < 16; i++) {
        symbolFlag_[i].flag_ = 0;
    }
}

THUMB void DqvStageFlags::setFurnFlag(int index)
{
    furnFlag_[index / 8].flag_ |= (1 << (index % 8));
}

THUMB bool DqvStageFlags::getFurnFlag(int index)
{
    int byteIndex = index / 8;
    unsigned char flag = furnFlag_[byteIndex].flag_;
    int bitPos = index % 8;
    return (flag & (1 << bitPos)) != 0;
}

THUMB void DqvStageFlags::removeFurnFlag(int index)
{
    furnFlag_[index / 8].flag_ &= ~(1 << (index % 8));
}

THUMB void DqvStageFlags::initFurnFlag()
{
    for (int i = 0; i < 128; i++) {
        furnFlag_[i].flag_ = 0;
    }
}

THUMB void DqvStageFlags::setDoorOpenFlag(int index)
{
    openFlag_[index / 8].flag_ |= (1 << (index % 8));
}

THUMB void DqvStageFlags::removeDoorOpenFlag(int index)
{
    openFlag_[index / 8].flag_ &= ~(1 << (index % 8));
}

THUMB bool DqvStageFlags::getDoorOpenFlag(int index)
{
    int byteIndex = index / 8;
    unsigned char flag = openFlag_[byteIndex].flag_;
    int bitPos = index % 8;
    return (flag & (1 << bitPos)) != 0;
}

THUMB void DqvStageFlags::unkfunc_dqv_02031e58()
{
    for (int i = 0; i < 32; i++) {
        openFlag_[i].flag_ = 0;
    }
}

THUMB void DqvStageFlags::setFurnBreakFlag(int index)
{
    breakFlag_[index / 8].flag_ |= (1 << (index % 8));
}

THUMB int DqvStageFlags::getFurnBreakFlag(int index)
{
    int byteIndex = index / 8;
    unsigned char flag = breakFlag_[byteIndex].flag_;
    int bitPos = index % 8;
    return (flag & (1 << bitPos)) != 0;
}

THUMB void DqvStageFlags::unkfunc_dqv_02031ec4()
{
    for (int i = 0; i < 32; i++) {
        breakFlag_[i].flag_ = 0;
    }
}

THUMB void DqvStageFlags::unkfunc_dqv_02031ed8(int zone)
{
    timeZone_ = zone;
    switch (zone) {
    case 1:
        worldTime_ = cmn::WorldLocation::unkfunc_dqv_0201892c();
        break;
    case 2:
        worldTime_ = cmn::WorldLocation::unkfunc_dqv_02018930();
        break;
    case 3:
        worldTime_ = cmn::WorldLocation::unkfunc_dqv_02018960();
        break;
    case 4:
        worldTime_ = cmn::WorldLocation::unkfunc_dqv_02018990();
        break;
    }
}

THUMB int DqvStageFlags::unkfunc_dqv_02031f2c()
{
    return cmn::WorldLocation::unkfunc_dqv_020188b8();
}

THUMB int DqvStageFlags::getTimeZone()
{
    return timeZone_;
}

THUMB void DqvStageFlags::setWorldTime(int time)
{
    worldTime_ = time;
    timeZone_ = cmn::WorldLocation::getCurrentTimeZone();
}

THUMB int DqvStageFlags::getWorldTime()
{
    return worldTime_;
}

THUMB void DqvStageFlags::unkfunc_dqv_02031f5c(unsigned short mapNo)
{
    int index = -1;
    int night = -1;
    unk_1b4 = unk_1c0;
    MapChurchData::load();
    for (unsigned int i = 0; i < MapChurchData::s_table.count_; i++) {
        if (mapNo == MapChurchData::get(i)->mapNo_) {
            MapChurchRecord* record = MapChurchData::get(i);
            int chapter = record->getChapter();
            if (chapter == data_020d4718.unk_04 || chapter == 0) {
                index = i;
                night = record->getTime();
                break;
            }
        }
    }
    if (MapChurchData::get(index)->isSaveOnly()) {
        unk_1d8 = index;
    } else {
        unk_1d4 = index;
        unk_1d8 = index;
        if (night) {
            switch (getTimeZone()) {
            case 0:
            case 1:
            case 2:
            case 3:
                break;
            case 4:
                unk_1d8++;
                break;
            }
        }
    }
    MapChurchData::unload();
}

THUMB void DqvStageFlags::unkfunc_dqv_02032078()
{
    dss::Fix32Vector3 pos;
    int mapNo;
    int index = unk_1d4;
    unkfunc_dqv_02031e58();
    unkfunc_dqv_02031ec4();
    MapChurchData::load();
    for (unsigned int i = 0; i < MapChurchData::s_table.count_; i++) {
        if (MapChurchData::get(i)->checkFlag_ != 0 && data_020d432c.check(MapChurchData::get(i)->checkFlag_)) {
            if (i == 0x1E) {
                status::g_Party.setBattleMode();
                for (int j = 0; j < status::g_Party.getCount(); j++) {
                    if (status::g_Party.getPlayerStatus(j)->isAlive()) {
                        index = i;
                        data_020d432c.set(MapChurchData::get(index)->setFlag_);
                        status::g_BattleResult.playerDemolitionMessage_ = 2;
                        break;
                    }
                }
            } else {
                index = i;
                data_020d432c.set(MapChurchData::get(index)->setFlag_);
                status::g_BattleResult.playerDemolitionMessage_ = 2;
            }
            break;
        }
    }
    pos.vx = MapChurchData::get(index)->x_;
    pos.vy = MapChurchData::get(index)->y_;
    pos.vz = MapChurchData::get(index)->z_;
    unsigned short dir = MapChurchData::get(index)->dir_;
    mapNo = MapChurchData::get(index)->mapNo_;
    int type = g_charaData.getFloorMapType(mapNo);
    unsigned int count = PlayerCarriageData::s_table.count_;
    unk_21c = 0;
    PlayerCarriageData::load();
    for (unsigned int i = 0; i < count; i++) {
        PlayerCarriageRecord* record = PlayerCarriageData::get(i);
        if (type == record->unk_02 && (record->isRevival() == 1 || type == 6)) {
            unk_21c = 1;
            break;
        }
    }
    PlayerCarriageData::unload();
    data_020a10f8.setExtraLinkTown(mapNo, &pos, (short)dir);
    if (data_020d4718.unk_04 != 1) {
        data_020d4478.unkfunc_dqv_02031ed8(2);
    }
    MapChurchData::unload();
}

THUMB void DqvStageFlags::unkfunc_dqv_020322e4()
{
    dss::Fix32Vector3 pos;
    MapChurchData::load();
    pos.vx = MapChurchData::get(unk_1d8)->x_;
    pos.vy = MapChurchData::get(unk_1d8)->y_;
    pos.vz = MapChurchData::get(unk_1d8)->z_;
    short dir = MapChurchData::get(unk_1d8)->dir_;
    data_020a10f8.setExtraLinkTown(MapChurchData::get(unk_1d8)->mapNo_, &pos, dir);
    MapChurchData::unload();
}

THUMB void DqvStageFlags::initPuzzle()
{
    unk_1e0[0][0] = 1;
    unk_1e0[1][0] = 2;
    unk_1e0[2][0] = 3;
    unk_1e0[0][1] = 4;
    unk_1e0[1][1] = 5;
    unk_1e0[2][1] = 6;
    unk_1e0[0][2] = 7;
    unk_1e0[1][2] = 0;
    unk_1e0[2][2] = 8;
}

THUMB unsigned char DqvStageFlags::unkfunc_dqv_02032400(int x, int y)
{
    return unk_1e0[x][y];
}

THUMB void DqvStageFlags::unkfunc_dqv_02032410(int v, int x, int y)
{
    unk_1e0[x][y] = v;
}

THUMB void DqvStageFlags::unkfunc_dqv_02032424(int exitIndex)
{
    unk_1f8 = data_0209d6cc.mapNo_;
    unk_1f4 = exitIndex;
}

THUMB void DqvStageFlags::unkfunc_dqv_02032438(int v)
{
    unk_1f8 = v;
}

THUMB void DqvStageFlags::unkfunc_dqv_02032440(int flag)
{
    unk_22c = flag;
    if (flag == 1) {
        if (g_GlobalDQ4.isPartId(6)) {
            unkfunc_dqv_ov005_02130e54();
            cmn::PlayerManager::setLock(1);
        } else {
            TownPlayerManager::getSingleton()->setLock(1);
        }
    }
}

THUMB void DqvStageFlags::unkfunc_dqv_02032474(int fieldType)
{
    unk_230 = fieldType;
}

THUMB int DqvStageFlags::unkfunc_dqv_0203247c()
{
    return unk_230;
}

THUMB void DqvStageFlags::setFallFlag(int flag)
{
    fallFlag_ = flag;
}

THUMB int DqvStageFlags::getFallFlag()
{
    return fallFlag_;
}

THUMB void DqvStageFlags::pushCameraAngle(dss::Vector3short angle)
{
    backupCameraAngle_.vx = angle.vx;
    backupCameraAngle_.vy = angle.vy;
    backupCameraAngle_.vz = angle.vz;
}

THUMB dss::Vector3short* DqvStageFlags::popCameraAngle()
{
    return &backupCameraAngle_;
}

THUMB void DqvStageFlags::unkfunc_dqv_020324c4()
{
    unk_240 = 0;
    unk_228 = 0;
    unk_224 = 0;
    unk_244 = 0;
    unkfunc_dqv_02031e58();
    g_cmnPartyInfo.rideOnType_ = (cmn::PARTY_RIDE_ON_TYPE)0;
    g_cmnPartyInfo.unkfunc_dqv_020154f4(0);
    data_020dc07c.unk_0c = 0;
    g_cmnPartyInfo.unk_dqv_9c = 0;
}

THUMB void DqvStageFlags::unkfunc_dqv_02032504()
{
    if (g_GlobalDQ4.isPartId(4)) {
        TownPlayerManager::getSingleton()->player_.action19_.unk_04.unkfunc_dqv_0212bd20();
        return;
    }
    unk_200[0] = 0;
    unk_200[1] = 0;
    unk_200[2] = 0;
    unk_200[3] = 0;
}

THUMB void DqvStageFlags::unkfunc_dqv_02032544()
{
    unkfunc_dqv_02041e24();
}
