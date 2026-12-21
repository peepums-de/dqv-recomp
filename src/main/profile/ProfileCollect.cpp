// Dragon Quest V: from DQIV-DECOMP's src/main/profile/ProfileCollect.cpp, changed to
// DQV's (Thumb): DQV's game state into DQV's save
#include "main/profile/Profile.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvSaveTargets.hpp"
#include "main/status/GameStatus.hpp"
#include "main/status/OptionStatus.hpp"
#include "main/status/StageStatus.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/MemberStore.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/encount/Encount.hpp"
#include "main/dss/TextConvert.hpp"
#include <string.h>

#define PROFILE_MAGIC 0x65747261                // 'arte'
#define PROFILE_VERSION 0x0bf807ce

THUMB int profile::Profile::collectDATA(int bookNo, int saveType)
{
    data_0209d6cc.unkfunc_dqv_0200a280();
    func_0203fc40(bookNo, saveType);
    func_0203fcb4();
    func_0203feb0();
    collectDATA_PLAYER();
    func_020401c8();
    collectDATA_ENVOY();
    func_0203fb54();
    if (saveType != SAVETYPE_NEW && data_0209d6cc.unkfunc_dqv_0200a298()) {
        dss::strcpy_s(this->pPLACE->RESTART, 0x10, "cdf3b");
        this->pSYSTEM->SAVETYPE = SAVETYPE_NEW;
    }
    if (saveType == SAVETYPE_NEW) {
        dss::strcpy_s(this->pPLACE->RESTART, 0x10, "cdf3b");
    }
    calcCheckSum();
    return 1;
}

THUMB void profile::Profile::func_0203fb54()
{
    profile::PROFILE_MONSTER* pm = this->pMONSTER;
    for (int i = 0; i < 202; i++) {
        pm->KILL = status::g_BattleResult.result_[i].monsterCount_;
        pm->ITEMCOUNT = status::g_BattleResult.result_[i].itemCount_;
        pm->LEVEL = status::g_BattleResult.result_[i].level_;
        pm->ENCOUNT = status::g_BattleResult.isEncount(i);
        pm++;
    }
}

THUMB void profile::Profile::collectDATA_ENVOY()
{
    profile::PROFILE_ENVOY* pe = this->pENVOY;
    for (int i = 0; i < 24; i++) {
        DqvEnvoy* envoy = &data_020f0ed8.envoy_[i];
        dss::memset(pe, 0, sizeof(*pe));
        if (envoy->enable_ != 0) {
            pe->UNIQUE = envoy->enable_;
            pe->unk_04 = envoy->unk_04;
            pe->unk_08 = envoy->unk_08;
            pe->unk_0c = envoy->unk_0c;
            pe->unk_0d = envoy->unk_0d;
            dss::memcpy(pe->NAME, envoy->name_, sizeof(pe->NAME));
            dss::memcpy(pe->HERONAME, envoy->heroName_, sizeof(pe->HERONAME));
            dss::memcpy(pe->unk_44, envoy->comment_, sizeof(pe->unk_44));
        }
        pe++;
    }
    DqvEnvoy* envoy = &data_020f0ed8.myEnvoy_;
    dss::memset(pe, 0, sizeof(*pe));
    if (envoy->enable_ != 0) {
        pe->UNIQUE = envoy->enable_;
        pe->unk_04 = envoy->unk_04;
        pe->unk_08 = envoy->unk_08;
        pe->unk_0c = envoy->unk_0c;
        pe->unk_0d = envoy->unk_0d;
        dss::memcpy(pe->NAME, envoy->name_, sizeof(pe->NAME));
        dss::memcpy(pe->HERONAME, envoy->heroName_, sizeof(pe->HERONAME));
        dss::memcpy(pe->unk_44, envoy->comment_, sizeof(pe->unk_44));
    }
}

THUMB void profile::Profile::func_0203fc40(int bookNo, int saveType)
{
    this->pSYSTEM->MAGIC = PROFILE_MAGIC;
    this->pSYSTEM->VER = PROFILE_VERSION;
    this->pSYSTEM->CHECKSUM = 0;
    this->pSYSTEM->UNIQUEID = status::g_Game.getUniqueID();
    if (bookNo != 3) {
        data_020d4678.profileBank_ = bookNo;
        this->pSYSTEM->BOOKNO = bookNo;
    } else {
        this->pSYSTEM->BOOKNO = data_020d4678.profileBank_;
    }
    this->pSYSTEM->SAVETYPE = saveType;
    if (data_020d432c.check(0x226)) {
        this->pSYSTEM->unk_12 = 1;
    } else {
        this->pSYSTEM->unk_12 = 0;
    }
}

THUMB void profile::Profile::func_0203fcb4()
{
    this->pSTATE->SACKSORT = g_Option.getSackSort();
    this->pSTATE->BGM_VOLUME = g_Option.getBgmVolume();
    this->pSTATE->SE_VOLUME = g_Option.getSeVolume();
    this->pSTATE->BATTLE_SPEED = g_Option.getBattleSpeed();
    collectGameFlag(this->pSTATE->GLOBALFLAG, &data_020d432c);
    if (this->pSYSTEM->SAVETYPE == SAVETYPE_INTERVAL) {
        for (int i = 0; i < 0x80; i++) {
            this->pSTATE->AREAFLAG[i] = 0;
        }
    } else {
        collectGameFlag(this->pSTATE->AREAFLAG, &data_020d42ac);
    }
    this->pSTATE->unk_104 = data_020d4718.flag_.flag_;
    this->pSTATE->CHAPTER = data_020d4718.unk_04;
    for (int i = 0; i < 9; i++) {
        this->pSTATE->unk_10a[i] = data_020d4718.unk_08[i];
    }
    this->pSTATE->PLAYTIME = status::g_Game.getPlayTime();
    this->pSTATE->WORLDTIME = data_020d4478.getWorldTime();
    this->pSTATE->TIMEZONE = data_020d4478.getTimeZone();
    this->pSTATE->unk_123 = g_Stage.unk_dqv_ac;
    data_020d4478.unkfunc_dqv_02031af8(this->pSYSTEM->SAVETYPE, this->pSTATE);
    for (int i = 0; i < 10; i++) {
        this->pSTATE->unk_314[i] = data_020f3348.record_[i].unk_00;
        this->pSTATE->unk_33c[i] = data_020f3348.record_[i].unk_04;
    }
    this->pSTATE->unk_346 = unkfunc_dqv_020130e8();
    this->pSTATE->unk_348 = unkfunc_dqv_0201313c();
    this->pSTATE->unk_34a = unkfunc_dqv_02013194();
    this->pSTATE->unk_34c = status::StageStatus::isToramana();
    this->pSTATE->unk_34e = unkfunc_dqv_0203fe88();
    this->pSTATE->unk_350 = unkfunc_dqv_0203fe9c();
    this->pSTATE->ENCOUNT = encount::Encount::getSingleton()->enable_;
    for (int i = 0; i < 0x58; i++) {
        this->pSTATE->unk_354[i] = data_020ef1dc[i];
    }
    for (int i = 0; i < 0x40; i++) {
        this->pSTATE->unk_2d4[i] = data_020f0ed8.unk_14b8[i];
    }
    for (int i = 0; i < 8; i++) {
        this->pSTATE->unk_29c[i] = data_020d4274.dayCounter_[i];
    }
}

ARM unsigned char unkfunc_dqv_0203fe88()
{
    return status::HaveAction::learnedLevel81_;
}

ARM unsigned char unkfunc_dqv_0203fe9c()
{
    return status::HaveAction::learnedLevel42_;
}

THUMB void profile::Profile::func_0203feb0()
{
    this->pPARTY->GOLD = status::g_Party.gold_;
    this->pPARTY->unk_004 = status::g_Party.unk_20;
    this->pPARTY->unk_008 = status::g_Party.unk_24;
    this->pPARTY->unk_010 = status::g_Party.unk_28;
    this->pPARTY->unk_014 = status::g_Party.basha_;
    for (int i = 0; i < 263; i++) {
        int item = status::g_Party.haveItemSack_.getItem(i);
        int count = status::g_Party.haveItemSack_.getItemCount(i);
        if (count > 99) {
            count = 99;
        }
        this->pPARTY->SACKITEM[i] = item;
        this->pPARTY->SACKCOUNT[i] = count;
    }
    DqvPartySlots* slots = status::g_Party.getSlots();
    for (int i = 0; i < 10; i++) {
        status::PlayerStatus* player = slots->getPlayer(i);
        if (slots->member_[i].flag_ != 0) {
            this->pPARTY->unk_336[i] = player->index_;
            this->pPARTY->unk_34c[i] = slots->member_[i].flag_;
        } else {
            this->pPARTY->unk_336[i] = 0;
            this->pPARTY->unk_34c[i] = 0;
        }
    }
    for (int i = 0; i < 4; i++) {
        this->pPARTY->unk_374[i] = slots->unkfunc_dqv_02037a14(i);
    }
    for (int i = 0; i < 7; i++) {
        this->pPARTY->unk_384[i] = slots->unkfunc_dqv_02037a20(i);
    }
    for (int i = 0; i < 2; i++) {
        this->pPARTY->unk_3a0[i] = slots->unkfunc_dqv_02037a30(i);
        unsigned short icon = 0;
        if (slots->unkfunc_dqv_02037a30(i) != -1) {
            icon = slots->getPlayer(slots->unkfunc_dqv_02037a30(i))->getIconIndex();
        }
        this->pPARTY->unk_3a8[i] = icon;
    }
    for (int i = 0; i < 26; i++) {
        this->pPARTY->unk_3ac[i] = data_020f2490.entry_[i].unk_04;
    }
    status::HaveItemSack* sack = status::g_Party.getHaveItemSack();
    dss::strcpy_s(this->pPARTY->SACKNAME, 0x1a, sack->name_);
    this->pPARTY->unk_3fc = sack->unk_448;
}

THUMB void profile::Profile::collectDATA_PLAYER()
{
    status::g_Party.unkfunc_dqv_0200bc98();
    profile::PROFILE_PLAYER* pp = this->pPLAYER;
    for (int i = 0; i < 97; i++) {
        pp[i].INDEX = 0;
    }
    for (int i = 0; i < 0xe8; i++) {
        MemberStore* store = &g_MemberStore[i];
        unsigned char v = data_020df6d4[i];
        bool save = false;
        if (i >= 1 && i <= 15) {
            save = true;
        }
        if (i == 16) {
            save = true;
        }
        if (i == 19) {
            save = true;
        }
        if (v != 0) {
            save = true;
        }
        if (save) {
            convertUtf8ToSjisWork(store->name_);
            pp->INDEX = i;
            pp->unk_26 = v;
            pp->unk_27 = store->unk_00;
            func_0203faa4(pp->NAME, sizeof(pp->NAME), store->name_);
            pp->unk_42 = store->unk_110;
            if (store->unk_20 == 1) {
                pp->unk_42 |= 0x80;
            }
            pp->unk_3a = store->unk_24;
            pp->unk_3b = store->unk_26;
            pp->EXP = store->status_.exp_;
            pp->STRENGTH = store->status_.strength_;
            pp->PROTECTION = store->status_.protection_;
            pp->HP = store->status_.hp_;
            pp->HPMAX = store->status_.hpMax_;
            pp->MP = store->status_.mp_;
            pp->MPMAX = store->status_.mpMax_;
            pp->AGILITY = store->status_.agility_;
            pp->WISDOM = store->status_.wisdom_;
            pp->LUCK = store->status_.luck_;
            pp->LEVEL = store->status_.level_;
            for (int j = 0; j < 12; j++) {
                status::ItemData* item = &store->haveItem_.itemArray_[j];
                pp->ITEM[j] = item->index_;
                if (item->isEquip()) {
                    pp->ITEM[j] |= 0x8000;
                }
            }
            pp++;
        }
    }
}

THUMB void profile::Profile::func_020401c8()
{
    dss::Fix32Vector3 pos;
    short dir[2];
    g_cmnPartyInfo.getPartyInfo(&pos, &dir[1]);
    this->pPLACE->PARTY_X = pos.vx.value;
    this->pPLACE->PARTY_Y = pos.vy.value;
    this->pPLACE->PARTY_Z = pos.vz.value;
    this->pPLACE->PARTY_D = dir[1];
    this->pPLACE->RIDEON = g_cmnPartyInfo.rideOnType_;
    this->pPLACE->unk_34 = g_cmnPartyInfo.unk_94[0];

    dss::Fix32Vector3 ship;
    g_cmnPartyInfo.getShipInfo(&ship, &dir[0]);
    this->pPLACE->SHIP_X = ship.vx.value;
    this->pPLACE->SHIP_Y = ship.vy.value;
    this->pPLACE->SHIP_Z = ship.vz.value;
    this->pPLACE->SHIP_D = dir[0];
    this->pPLACE->SHIP_MAP = g_cmnPartyInfo.getShipMapNo();

    dss::Fix32Vector3 v = g_cmnPartyInfo.unkfunc_dqv_0201544c();
    this->pPLACE->unk_20[0] = v.vx.value;
    this->pPLACE->unk_20[1] = v.vy.value;
    this->pPLACE->unk_20[2] = v.vz.value;
    this->pPLACE->unk_2c = g_cmnPartyInfo.unkfunc_dqv_02015444();

    dss::memset(this->pPLACE->RESTART, 0, 0x10);
    dss::memset(this->pPLACE->CHURCH, 0, 0x10);
    char* church = 0;
    char* map = g_Stage.getMapName();
    int fieldType = 0;
    if (map == 0) {
        map = "";
    }
    if (church == 0) {
        church = map;
    }
    if (this->pSYSTEM->SAVETYPE == SAVETYPE_CHURCH) {
        map = church;
    }
    if (strcmp(map, "field") == 0) {
        fieldType = data_0209d6cc.getFieldType();
    }
    dss::strcpy_s(this->pPLACE->CHURCH, 0x10, church);
    dss::strcpy_s(this->pPLACE->RESTART, 0x10, map);
    this->pPLACE->FIELDTYPE = fieldType;

    func_0203fab4(&this->pPLACE->unk_74, &data_020d45f8.unk_10);
    func_0203fab4(&this->pPLACE->unk_80, &data_020d45f8.unk_1c);
    func_0203fab4(&this->pPLACE->unk_8c, &data_020d45f8.unk_28);
    func_0203fab4(&this->pPLACE->unk_98, &data_020d45f8.unk_34);
    func_0203fab4(&this->pPLACE->unk_a4, &data_020d45f8.unk_40);
    this->pPLACE->unk_b0 = data_020d45f8.unk_54;
    this->pPLACE->unk_b4 = data_020d45f8.unk_58;
    for (int i = 0; i < 9; i++) {
        this->pPLACE->unk_b8[i] = data_020d4478.unkfunc_dqv_02032400(i % 3, i / 3);
    }
    this->pPLACE->unk_c4 = data_020d45f8.unk_6c;
    this->pPLACE->unk_c8 = data_020d45f8.unk_70;
    this->pPLACE->unk_cc = data_020d45f8.unk_74;
    this->pPLACE->unk_d0 = data_020d45f8.unk_78;
    this->pPLACE->unk_d4 = data_020d45f8.unk_7c;
    this->pPLACE->unk_d8 = data_020d45f8.unk_5c;
    data_020d4478.unkfunc_dqv_02032504();
    this->pPLACE->unk_dc[0] = data_020d4678.unk_00[0];
    this->pPLACE->unk_dc[1] = data_020d4678.unk_00[1];
    this->pPLACE->unk_dc[2] = data_020d4678.unk_00[2];
    this->pPLACE->unk_dc[3] = data_020d4678.unk_00[3];
}
