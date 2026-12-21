// Dragon Quest V: from DQIV-DECOMP's src/main/status/StageStatus.cpp, changed to DQV's
// (DQV reads each map's flags from a record; most of DQIV's stage state is elsewhere)
#include "main/status/StageStatus.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/global/DqvGlobal.hpp"

// DQV: a battle map's record (its backdrop colour and name)
struct DqvBtlMapRecord {
    unsigned char r;                            // 0x00
    unsigned char g;                            // 0x01
    unsigned char b;                            // 0x02
    unsigned char unk_03;
    char name[12];                              // 0x04
    signed char flags;                          // 0x10  bit 0: no time of day in the name

    unsigned short color() { return (b << 10) | (r | (g << 5)); }
    signed char isTimeless() { return flags & 1; }
};
DqvBtlMapRecord* unkfunc_dqv_02039948(int btlMapNo);

extern int data_020d445c;

extern char map_caf1[8];
extern char map_btl_pl_d[12];
extern char map_btl_dk3[8];
extern char map_btl_dk2[8];
extern char map_btl_dk1[8];
extern char map_btl_sn_d[12];
extern char map_btl_se_d[12];
extern char map_btl_sd_d[12];
extern char map_btl_mt_d[12];
extern char map_btl_po_d[12];
extern char map_btl_wd_d[12];
extern char map_btl_is_d[12];

int status::StageStatus::toramana_;
status::StageStatus g_Stage;

THUMB status::StageStatus::StageStatus()
{
}

THUMB status::StageStatus::~StageStatus()
{
}

THUMB void status::StageStatus::initialize()
{
    this->flag_.flag_ = 0;
    dss::strcpy_s(this->mapName_, 0x20, map_caf1);
    this->map_ = 0;
    dss::strcpy_s(this->btlMapName_, 0x20, map_btl_pl_d);
    this->btlMap_ = 0;
    dss::strcpy_s(this->evBtlMapName_, 0x20, map_btl_pl_d);
    this->evBtlMap_ = 0;
    this->unk_dqv_a0 = -1;
    this->unk_dqv_a4 = -1;
}

THUMB void status::StageStatus::setup(char* mapname, int mapNo, int a)
{
    this->flag_.flag_ = 0;
    setMapName(mapname);
    this->mapNo_ = mapNo;
    DqvMapRecord* rec = unkfunc_dqv_020398e0(mapNo);
    g_Stage.setTimeZoneEnable(rec->lo(0));
    g_Stage.setMapIcon(rec->hi(0));
    g_Stage.setShopIcon(rec->lo(1));
    g_Stage.setCameraIcon(rec->hi(1));
    g_Stage.setRula(rec->lo(2) == 1 ? 1 : 0);
    g_Stage.setRulaDisable(rec->lo(2) == 2 ? 1 : 0);
    g_Stage.setRiremito(rec->hi(2) == 1 ? 1 : 0);
    g_Stage.setRiremitoDisable(rec->hi(2) == 2 ? 1 : 0);
    g_Stage.setLanaruta(rec->lo(3));
    g_Stage.setAbortSave(rec->lo(5));
    g_Stage.unkfunc_dqv_02039424(rec->hi(5));
    if (rec->hi(3) != 0) {
        g_Stage.setBashaEnable(1);
        g_Stage.setBashaEnter(1);
    } else {
        g_Stage.setBashaEnable(0);
        g_Stage.setBashaEnter(0);
    }
    if (rec->lo(4) != 0) {
        g_Stage.setBashaEnable(0);
    } else {
        g_Stage.setBashaEnable(1);
    }
    if (rec->hi(4) != 0) {
        g_Stage.setBashaEnable(1);
        g_Stage.setBashaEnter(0);
    }
    if (data_020d4718.unk_04 != 1 && (unsigned int)(this->mapNo_ - 0x6c) <= 2) {
        g_Stage.setTimeZoneEnable(1);
        g_Stage.setMapIcon(1);
        g_Stage.setShopIcon(1);
        g_Stage.setCameraIcon(1);
        g_Stage.setRula(1);
        g_Stage.setRulaDisable(0);
        g_Stage.setRiremito(0);
        g_Stage.setRiremitoDisable(0);
        g_Stage.setLanaruta(1);
        g_Stage.setAbortSave(0);
        g_Stage.setBashaEnable(0);
        g_Stage.setBashaEnter(0);
        g_Stage.setBashaEnable(1);
        g_Stage.setBashaEnable(1);
        g_Stage.setBashaEnter(0);
        g_Stage.unkfunc_dqv_02039424(1);
    }
    {
        int encount = 0;
        if (rec->lo(6) == 1 || rec->lo(6) == 2) {
            encount = 1;
        }
        g_Stage.setEncount(encount);
    }
    {
        bool eventEncount = 0;
        if (rec->lo(6) == 3 || rec->lo(6) == 4) {
            eventEncount = 1;
        }
        g_Stage.setEventEncount(eventEncount);
    }
    this->btlMapNo_ = rec->btlMapNo;
    DqvBtlMapRecord* btl = unkfunc_dqv_02039948(this->btlMapNo_);
    setBtlMapName(btl->name);
    this->battleBackDrop_ = btl->color();
    this->evBtlMapNo_ = rec->evBtlMapNo;
    setEvBtlMapName(unkfunc_dqv_02039948(this->evBtlMapNo_)->name);
    g_Stage.unkfunc_dqv_0203958c(1);
    this->unk_dqv_a0 = g_charaData.getColorCorrectRecord(mapNo);
    this->unk_dqv_a4 = g_charaData.getShopIndexRecord(a, data_020d445c);
    this->unk_dqv_a8 = g_charaData.getFurnitureRecord(mapNo);
}

THUMB void status::StageStatus::setupField()
{
    this->flag_.flag_ = 0;
    if (data_0209d6cc.getFieldType() != 3) {
        g_Stage.setTimeZoneEnable(1);
    } else {
        g_Stage.setTimeZoneEnable(0);
    }
    if (data_0209d6cc.getFieldType() == 0) {
        g_Stage.setMapIcon(1);
    } else {
        g_Stage.setMapIcon(0);
    }
    g_Stage.setShopIcon(0);
    g_Stage.setCameraIcon(0);
    g_Stage.setRula(true);
    g_Stage.setRiremito(false);
    if (data_0209d6cc.getFieldType() == 0) {
        g_Stage.setLanaruta(1);
        g_Stage.unkfunc_dqv_02039424(1);
    } else {
        g_Stage.setLanaruta(0);
        g_Stage.unkfunc_dqv_02039424(0);
    }
    g_Stage.setBashaEnter(true);
    g_Stage.setBashaEnable(true);
    g_Stage.setEncount(true);
    setBtlMapNameOnField((LandType)6);
    setEvBtlMapName(this->btlMapName_);
}

THUMB void status::StageStatus::cleanup()
{
    return;
}

// the flag functions: DQIV's shape (set or clear one bit, test it)
#define STAGE_SET(SET, BIT)                                  \
    THUMB void status::StageStatus::SET(int flag)            \
    {                                                        \
        if (flag) {                                          \
            this->flag_.flag_ = this->flag_.flag_ | (BIT);   \
            return;                                          \
        } else {                                             \
            this->flag_.flag_ = this->flag_.flag_ & ~(BIT);  \
            return;                                          \
        }                                                    \
        return;                                              \
    }
#define STAGE_IS(IS, BIT)                                    \
    THUMB bool status::StageStatus::IS()                     \
    {                                                        \
        if (this->flag_.flag_ & (BIT)) {                     \
            return 1;                                        \
        }                                                    \
        return 0;                                            \
    }

THUMB void status::StageStatus::setTimeZoneEnable(int flag)
{
    if (flag) {
        this->flag_.flag_ = this->flag_.flag_ | 1;
        return;
    } else {
        this->flag_.flag_ = this->flag_.flag_ & 0xfffffffe;
        return;
    }
    return;
}

THUMB int status::StageStatus::isTimeZoneEnable()
{
    return (this->flag_.flag_ & 1) != 0;
}

STAGE_SET(setMapIcon, 0x2)
STAGE_IS(isMapIcon, 0x2)
STAGE_SET(setShopIcon, 0x4)
STAGE_IS(isShopIcon, 0x4)
STAGE_SET(setCameraIcon, 0x8)
STAGE_IS(isCameraIcon, 0x8)
STAGE_SET(setRula, 0x10)
STAGE_IS(isRula, 0x10)
STAGE_SET(setRulaDisable, 0x800)
STAGE_IS(isRulaDisable, 0x800)
STAGE_SET(setRiremito, 0x20)
STAGE_IS(isRiremito, 0x20)
STAGE_SET(setRiremitoDisable, 0x1000)
STAGE_IS(isRiremitoDisable, 0x1000)
STAGE_SET(setLanaruta, 0x40)
STAGE_IS(isLanaruta, 0x40)
STAGE_SET(setLanarutaDisable, 0x40000)
STAGE_IS(isLanarutaDisable, 0x40000)
STAGE_SET(unkfunc_dqv_02039424, 0x200000)
STAGE_IS(unkfunc_dqv_02039440, 0x200000)
STAGE_SET(unkfunc_dqv_02039454, 0x80000)
STAGE_IS(unkfunc_dqv_02039470, 0x80000)
STAGE_IS(unkfunc_dqv_02039484, 0x400000)
STAGE_SET(unkfunc_dqv_02039498, 0x400000)

THUMB void status::StageStatus::setToramana(int flag)
{
    toramana_ = flag;
}

THUMB int status::StageStatus::isToramana()
{
    return toramana_;
}

STAGE_SET(setBashaEnter, 0x80)
STAGE_IS(isBashaEnter, 0x80)

THUMB void status::StageStatus::setBashaEnable(bool flag)
{
    if (flag) {
        this->flag_.flag_ = this->flag_.flag_ | 0x100;
        return;
    } else {
        this->flag_.flag_ = this->flag_.flag_ & ~0x100;
        return;
    }
    return;
}

STAGE_IS(isBashaEnable, 0x100)
STAGE_SET(setEncount, 0x200)
THUMB int status::StageStatus::isEncount()
{
    if (this->flag_.flag_ & 0x200) {
        return 1;
    }
    return 0;
}

THUMB void status::StageStatus::setEventEncount(bool flag)
{
    if (flag) {
        this->flag_.flag_ = this->flag_.flag_ | 0x400;
        return;
    } else {
        this->flag_.flag_ = this->flag_.flag_ & ~0x400;
        return;
    }
    return;
}

STAGE_SET(setAbortSave, 0x20000)
STAGE_SET(unkfunc_dqv_0203958c, 0x100000)
STAGE_IS(unkfunc_dqv_020395a8, 0x100000)

THUMB void status::StageStatus::setBtlMapName(char* name)
{
    dss::strcpy_s(this->btlMapName_, 0x20, name);
    this->btlMap_ = this->btlMapName_;
    return;
}

THUMB void status::StageStatus::setBtlMapNameOnField(LandType land)
{
    if (data_0209d6cc.getFieldType() == 3) {
        switch (land) {
        case 4:
            this->btlMapNo_ = 0x19;
            dss::strcpy_s(this->btlMapName_, 0x20, map_btl_dk3);
            break;
        case 1:
            this->btlMapNo_ = 0x18;
            dss::strcpy_s(this->btlMapName_, 0x20, map_btl_dk2);
            break;
        default:
            this->btlMapNo_ = 0x17;
            dss::strcpy_s(this->btlMapName_, 0x20, map_btl_dk1);
            break;
        }
    } else if (data_0209d6cc.getFieldType() == 1) {
        this->btlMapNo_ = 0x16;
        dss::strcpy_s(this->btlMapName_, 0x20, map_btl_sn_d);
    } else {
        switch (land) {
        case 8:
            this->btlMapNo_ = 1;
            dss::strcpy_s(this->btlMapName_, 0x20, map_btl_pl_d);
            break;
        case 0:
            this->btlMapNo_ = 0xa;
            dss::strcpy_s(this->btlMapName_, 0x20, map_btl_se_d);
            break;
        case 1:
            this->btlMapNo_ = 4;
            dss::strcpy_s(this->btlMapName_, 0x20, map_btl_sd_d);
            break;
        case 2:
        case 3:
            this->btlMapNo_ = 7;
            dss::strcpy_s(this->btlMapName_, 0x20, map_btl_mt_d);
            break;
        case 4:
            this->btlMapNo_ = 0xd;
            dss::strcpy_s(this->btlMapName_, 0x20, map_btl_po_d);
            break;
        case 5:
        case 6:
            this->btlMapNo_ = 1;
            dss::strcpy_s(this->btlMapName_, 0x20, map_btl_pl_d);
            break;
        case 7:
            this->btlMapNo_ = 0x13;
            dss::strcpy_s(this->btlMapName_, 0x20, map_btl_wd_d);
            break;
        case 9:
            this->btlMapNo_ = 0x10;
            dss::strcpy_s(this->btlMapName_, 0x20, map_btl_is_d);
            break;
        }
    }
    getBtlMapName();
    this->battleBackDrop_ = unkfunc_dqv_02039948(this->btlMapNo_)->color();
    this->btlMap_ = this->btlMapName_;
}

THUMB char* status::StageStatus::getBtlMapName()
{
    if (isTimeZoneEnable() != 0) {
        int no = this->btlMapNo_;
        if (unkfunc_dqv_02039948(no)->isTimeless()) {
            return this->btlMap_;
        }
        this->btlMapName_[6] = '_';
        switch (data_020d4478.getTimeZone()) {
        case 0:
        case 1:
        case 2:
            this->btlMapName_[7] = 'd';
            break;
        case 4:
            no += 2;
            this->btlMapName_[7] = 'n';
            break;
        case 3:
            no += 1;
            this->btlMapName_[7] = 'e';
            break;
        }
        this->btlMapName_[8] = 0;
        if (this->btlMapNo_ != 0) {
            this->battleBackDrop_ = unkfunc_dqv_02039948(no)->color();
        }
    }
    return this->btlMap_;
}

THUMB void status::StageStatus::setEvBtlMapName(char* name)
{
    dss::strcpy_s(this->evBtlMapName_, 0x20, name);
    this->evBtlMap_ = this->evBtlMapName_;
}

THUMB char* status::StageStatus::getEvBtlMapName()
{
    this->battleBackDrop_ = unkfunc_dqv_02039948(this->evBtlMapNo_)->color();
    if (isTimeZoneEnable() != 0) {
        int no = this->evBtlMapNo_;
        if (unkfunc_dqv_02039948(no)->isTimeless()) {
            return this->evBtlMap_;
        }
        this->evBtlMap_[6] = '_';
        switch (data_020d4478.getTimeZone()) {
        case 0:
        case 1:
        case 2:
            this->evBtlMap_[7] = 'd';
            break;
        case 4:
            no += 2;
            this->evBtlMap_[7] = 'n';
            break;
        case 3:
            no += 1;
            this->evBtlMap_[7] = 'e';
            break;
        }
        if (this->evBtlMapNo_ != 0) {
            this->battleBackDrop_ = unkfunc_dqv_02039948(no)->color();
        }
    }
    return this->evBtlMap_;
}

THUMB void status::StageStatus::updateBattleMap()
{
    char* evBtlMapName;
    evBtlMapName = getEvBtlMapName();
    this->btlMap_ = evBtlMapName;
    return;
}

THUMB void status::StageStatus::setMapName(char* name)
{
    dss::strcpy_s(this->mapName_, 0x20, name);
    this->map_ = this->mapName_;
    return;
}

THUMB char* status::StageStatus::getMapName()
{
    return this->map_;
}

THUMB unsigned short status::StageStatus::getBattleBackDrop()
{
    return this->battleBackDrop_;
}

THUMB void status::StageStatus::unkfunc_dqv_020398dc()
{
}

char map_caf1[8] = "caf1";
char map_btl_pl_d[12] = "btl_pl_d";
char map_btl_dk3[8] = "btl_dk3";
char map_btl_dk2[8] = "btl_dk2";
char map_btl_dk1[8] = "btl_dk1";
char map_btl_sn_d[12] = "btl_sn_d";
char map_btl_se_d[12] = "btl_se_d";
char map_btl_sd_d[12] = "btl_sd_d";
char map_btl_mt_d[12] = "btl_mt_d";
char map_btl_po_d[12] = "btl_po_d";
char map_btl_wd_d[12] = "btl_wd_d";
char map_btl_is_d[12] = "btl_is_d";
