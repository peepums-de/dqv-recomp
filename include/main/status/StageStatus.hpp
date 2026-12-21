#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/profile/Profile.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/param/Param.hpp"
#include "main/global/Global.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/profile/Profile.hpp"
#include "main/cmn/PlayerManager.hpp"

namespace status{
    struct StageFlaguint : dss::BitFlaguint {
        StageFlaguint() { flag_ = 0; }
    };
    struct StageFlagushort : dss::BitFlagushort {
        StageFlagushort() { flag_ = 0; }
    };
    struct StageFlaguchar : dss::BitFlaguchar {
        StageFlaguchar() { flag_ = 0; }
    };
    struct StageVector3short : dss::Vector3short {
        StageVector3short() { vx = 0; vy = 0; vz = 0; }
    };

    // DQV's (g_Stage at 0x020DE5F0, 0xB0 bytes): DQIV's map flags and names, the
    // rest of DQIV's stage state lives elsewhere in DQV
    struct StageStatus {
        static int toramana_;                   // 0x020DE5E0
        StageFlaguint flag_;                    // 0x00
        char mapName_[32];                      // 0x04
        int mapNo_;                             // 0x24  DQV: the map's number
        int btlMapNo_;                          // 0x28  DQV: the battle map's number (dq5ds battle map records)
        int evBtlMapNo_;                        // 0x2C  DQV
        char* map_;                             // 0x30
        char btlMapName_[32];                   // 0x34
        unsigned short battleBackDrop_;         // 0x54  DQV: the battle backdrop colour
        char* btlMap_;                          // 0x58
        char evBtlMapName_[32];                 // 0x5C
        char* evBtlMap_;                        // 0x7C
        unsigned char unk_dqv_80[0x20];         // 0x80
        int unk_dqv_a0;                         // 0xA0  DQV: from g_charaData by the map's number
        int unk_dqv_a4;                         // 0xA4  DQV
        int unk_dqv_a8;                         // 0xA8  DQV: the map's first record of dq5ds_furniture_data.dat (-1: none)
        int unk_dqv_ac;                         // 0xAC  DQV
        StageStatus();
        ~StageStatus();
        void initialize();
        void setup(char *mapname, int mapNo, int a);  // DQV: the map's number and one more
        void setupField();
        void cleanup();
        void setTimeZoneEnable(int flag);
        int isTimeZoneEnable();
        void setTimeZone(TIME_ZONE time);
        TIME_ZONE getTimeZone();
        void setWorldTime(int wt);
        int getWorldTime();
        void setMapIcon(int flag);
        bool isMapIcon();
        void setShopIcon(int flag);
        bool isShopIcon();
        void setCameraIcon(int flag);
        bool isCameraIcon();
        void setRula(int flag);
        bool isRula();
        void setRulaDisable(int flag);
        bool isRulaDisable();
        void setRiremito(int flag);
        bool isRiremito();
        void setRiremitoDisable(int flag);
        bool isRiremitoDisable();
        void setLanaruta(int flag);
        bool isLanaruta();
        void setLanarutaDisable(int flag);
        bool isLanarutaDisable();
        void unkfunc_dqv_02039424(int flag);    // DQV: flag 0x200000 (set with Lanaruta on the field)
        bool unkfunc_dqv_02039440();
        void unkfunc_dqv_02039454(int flag);    // DQV: flag 0x80000
        bool unkfunc_dqv_02039470();
        bool unkfunc_dqv_02039484();            // DQV: flag 0x400000
        void unkfunc_dqv_02039498(int flag);
        static void setToramana(int flag);
        static int isToramana();
        void setBashaEnter(int flag);
        bool isBashaEnter();
        void setBashaEnable(bool flag);
        bool isBashaEnable();
        void setEncount(int flag);
        int isEncount();                        // DQV: int (callers turn it into 0 or 1)
        void setEventEncount(bool flag);
        void setAbortSave(int flag);
        void unkfunc_dqv_0203958c(int flag);    // DQV: flag 0x100000 (set by setup)
        bool unkfunc_dqv_020395a8();
        bool isAbortSave();
        int isAbortSaveTown();
        int isAbortSaveDungeon();
        void setBtlMapName(char* name);
        void setBtlMapNameOnField(LandType land);
        char* getTraderMapName();
        char* getInnKeeperMapName();
        char* getBtlMapName();
        unsigned short getBattleBackDrop();     // DQV: the battle backdrop colour (+0x54)
        void unkfunc_dqv_020398dc();            // DQV: does nothing
        void setEvBtlMapName(char* name);
        char* getEvBtlMapName();
        void updateBattleMap();
        void setMapName(char* name);
        char* getMapName();
        void setChurchMapName(char *name);
        char* getChurchMapName();
        void pushCameraAngle(dss::Vector3short pos);
        dss::Vector3short * popCameraAngle();
        void setMapVeil(int flag);
        void setMapVeil(int x, int y, int flag);
        int isMapVeil(int x, int y);
        void setSymbolFlag(int index);
        int getSymbolFlag(int index);
        void initSymbolFlag();
        void setFurnFlag(int index);
        bool getFurnFlag(int index);
        void removeFurnFlag(int index);
        void initFurnFlag();
        void setDoorOpenFlag(int index);
        void removeDoorOpenFlag(int index);
        bool getDoorOpenFlag(int index);
        void initDoorOpenFlag();
        void setFurnBreakFlag(int index);
        int getFurnBreakFlag(int index);
        void initFurnBreakFlag();
        void playerClearFlag();
        void playerFlagClear();
        void setRuraFlag(int rura);
        void setRuraTownID(int id);
        int getRuraTownID();
        void setRanaMap(int id);
        void setRanaMapName(char* name);
        void collectMapFlag(profile::SAVETYPE savetype, profile::PROFILE_PARTY* pparty);
        void deliverMapFlag(profile::SAVETYPE savetype, profile::PROFILE_PARTY *pparty);
        void setFallFlag(int flag);
        int getFallFlag();
        int restartChurch();
    };

}
extern status::StageStatus g_Stage; //data_020d08e0

struct FieldPlayerManager;

// DQV: a map's record, found by the map's number (two 4-bit values a byte from 0x04)
struct DqvMapRecord {
    unsigned char bgm_[2];                      // 0x00  the town's music by day, at night (TownSystem)
    signed char btlMapNo;                       // 0x02
    signed char evBtlMapNo;                     // 0x03
    signed char flags[7];                       // 0x04

    signed char lo(int i) { return flags[i] & 0xf; }
    signed char hi(int i) { return (flags[i] & 0xf0) >> 4; }
};
DqvMapRecord* unkfunc_dqv_020398e0(int mapNo);

#ifndef DQ5_PC  // (mwcc takes a member's declaration here; clang wants it in the class)
extern "C" {
    FieldPlayerManager* FieldPlayerManager::getSingleton();
}
#endif

