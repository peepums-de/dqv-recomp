// Dragon Quest V: from DQIV-DECOMP's src/main/profile/ProfileDeliver.cpp, changed to
// DQV's (Thumb): DQV's save back into DQV's game state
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
#include "main/cmn/PartyTalk.hpp"
#include "main/encount/Encount.hpp"
#include "main/sound/Sound.hpp"

THUMB int profile::Profile::deliverDATA(int)
{
    if (!isValidData()) {
        return 0;
    }
    if (!calcCheckSum()) {
        return 0;
    }
    DqvPartySlots* slots = status::g_Party.getSlots();
    data_0209d6cc.initialize();
    status::g_Party.unkfunc_dqv_0200bc68();
    Sound::unkfunc_0205594c(0xf);
    func_020406b4();
    func_020406dc();
    func_0204088c();
    deliverDATA_PLAYER();
    func_02040b80();
    deliverDATA_ENVOY();
    func_0204055c();
    for (int i = 0; i < 10; i++) {
        if (this->pPARTY->unk_336[i] != 0) {
            slots->unkfunc_dqv_020377ac(i, this->pPARTY->unk_336[i]);
        }
    }
    for (int i = 0; i < 10; i++) {
        if (this->pPARTY->unk_336[i] != 0) {
            slots->member_[i].flag_ = this->pPARTY->unk_34c[i];
        }
    }
    for (int i = 0; i < 4; i++) {
        slots->unkfunc_dqv_02037cac(i, this->pPARTY->unk_374[i]);
    }
    for (int i = 0; i < 7; i++) {
        slots->unkfunc_dqv_02037cb8(i, this->pPARTY->unk_384[i]);
    }
    for (int i = 0; i < 2; i++) {
        int slot = this->pPARTY->unk_3a0[i];
        if (slot != -1) {
            unsigned short icon = this->pPARTY->unk_3a8[i];
            slots->getPlayer(slot)->setIconIndex(icon);
        }
    }
    cmn::PartyTalk::getSingleton()->unkfunc_dqv_02016ad8();
    data_020f0ed8.unkfunc_dqv_020426d4();
    dss::Fix32Vector3 pos;
    pos.vx.value = this->pPLACE->PARTY_X;
    pos.vy.value = this->pPLACE->PARTY_Y;
    pos.vz.value = this->pPLACE->PARTY_Z;
    deliverRESTART_MAP(&pos, this->pPLACE->PARTY_D);
    return 1;
}

THUMB void profile::Profile::func_0204055c()
{
    profile::PROFILE_MONSTER* pm = this->pMONSTER;
    for (int i = 0; i < 202; i++) {
        status::g_BattleResult.result_[i].monsterCount_ = pm->KILL;
        status::g_BattleResult.result_[i].itemCount_ = pm->ITEMCOUNT;
        status::g_BattleResult.result_[i].level_ = pm->LEVEL;
        status::g_BattleResult.setEncount(i, pm->ENCOUNT);
        pm++;
    }
}

THUMB void profile::Profile::deliverDATA_ENVOY()
{
    profile::PROFILE_ENVOY* pe = this->pENVOY;
    for (int i = 0; i < 24; i++) {
        DqvEnvoy* envoy = &data_020f0ed8.envoy_[i];
        if (pe->UNIQUE != 0) {
            envoy->enable_ = pe->UNIQUE;
            envoy->unk_04 = pe->unk_04;
            envoy->unk_08 = pe->unk_08;
            envoy->unk_0c = pe->unk_0c;
            envoy->unk_0d = pe->unk_0d;
            dss::memcpy(envoy->name_, pe->NAME, sizeof(pe->NAME));
            dss::memcpy(envoy->heroName_, pe->HERONAME, sizeof(pe->HERONAME));
            dss::memcpy(envoy->comment_, pe->unk_44, sizeof(pe->unk_44));
        }
        pe++;
    }
    DqvEnvoy* envoy = &data_020f0ed8.myEnvoy_;
    if (pe->UNIQUE != 0) {
        envoy->enable_ = pe->UNIQUE;
        envoy->unk_04 = pe->unk_04;
        envoy->unk_08 = pe->unk_08;
        envoy->unk_0c = pe->unk_0c;
        envoy->unk_0d = pe->unk_0d;
        dss::memcpy(envoy->name_, pe->NAME, sizeof(pe->NAME));
        dss::memcpy(envoy->heroName_, pe->HERONAME, sizeof(pe->HERONAME));
        dss::memcpy(envoy->comment_, pe->unk_44, sizeof(pe->unk_44));
    }
}

THUMB void profile::Profile::deliverRESTART_MAP(dss::Fix32Vector3* pos, short dir)
{
    if (this->pSYSTEM->SAVETYPE == SAVETYPE_CHURCH) {
        data_020d4478.unkfunc_dqv_020322e4();
        data_020d4678.unk_54 = 1;
        return;
    }
    if (this->pSYSTEM->SAVETYPE == SAVETYPE_INTERVAL && this->pSYSTEM->unk_12 != 0) {
        data_020d4478.unkfunc_dqv_020322e4();
        data_020d4678.unk_54 = 1;
        return;
    }
    if (dss::strcmp(this->pPLACE->RESTART, "field") == 0) {
        data_020a10f8.setExtraLinkFieldAbsPos(this->pPLACE->FIELDTYPE, pos, 4);
        return;
    }
    data_020a10f8.setExtraLinkTown(data_0209d6cc.mapNoOf(this->pPLACE->RESTART), pos, dir);
}

THUMB void profile::Profile::func_020406b4()
{
    data_020d4678.profileBank_ = this->pSYSTEM->BOOKNO;
    data_020d4678.saveType_ = this->pSYSTEM->SAVETYPE;
    status::g_Game.setUniqueID(this->pSYSTEM->UNIQUEID);
}

THUMB void profile::Profile::func_020406dc()
{
    g_Option.setSackSort(this->pSTATE->SACKSORT);
    g_Option.setBgmVolume(this->pSTATE->BGM_VOLUME);
    g_Option.setSeVolume(this->pSTATE->SE_VOLUME);
    g_Option.setBattleSpeed(this->pSTATE->BATTLE_SPEED);
    deliverGameFlag(&data_020d432c, this->pSTATE->GLOBALFLAG);
    deliverGameFlag(&data_020d42ac, this->pSTATE->AREAFLAG);
    data_020d4718.flag_.flag_ = this->pSTATE->unk_104;
    data_020d4718.unkfunc_dqv_020326dc(this->pSTATE->CHAPTER);
    for (int i = 0; i < 9; i++) {
        data_020d4718.unk_08[i] = this->pSTATE->unk_10a[i];
    }
    status::g_Game.setPlayTime(this->pSTATE->PLAYTIME);
    data_020d4478.unkfunc_dqv_02031ed8(this->pSTATE->TIMEZONE);
    data_020d4478.setWorldTime(this->pSTATE->WORLDTIME);
    g_Stage.unk_dqv_ac = this->pSTATE->unk_123;
    data_020d4478.unkfunc_dqv_02031bb0(this->pSYSTEM->SAVETYPE, this->pSTATE);
    for (int i = 0; i < 10; i++) {
        DqvUnk020f3348::Record* record = &data_020f3348.record_[i];
        record->unk_00 = this->pSTATE->unk_314[i];
        record->unk_04 = this->pSTATE->unk_33c[i];
    }
    unkfunc_dqv_020130c0(this->pSTATE->unk_346);
    unkfunc_dqv_02013114(this->pSTATE->unk_348);
    unkfunc_dqv_0201316c(this->pSTATE->unk_34a);
    status::StageStatus::setToramana(this->pSTATE->unk_34c);
    int encount = this->pSTATE->ENCOUNT;
    encount::Encount::getSingleton()->enable_ = encount;
    for (int i = 0; i < 0x58; i++) {
        data_020ef1dc[i] = this->pSTATE->unk_354[i];
    }
    for (int i = 0; i < 0x40; i++) {
        data_020f0ed8.unk_14b8[i] = this->pSTATE->unk_2d4[i];
    }
    for (int i = 0; i < 8; i++) {
        data_020d4274.dayCounter_[i] = this->pSTATE->unk_29c[i];
    }
}

THUMB void profile::Profile::func_0204088c()
{
    status::g_Party.setGold(this->pPARTY->GOLD);
    status::g_Party.unkfunc_dqv_020330b0(this->pPARTY->unk_004);
    status::g_Party.setCasinoCoin(this->pPARTY->unk_008);
    status::g_Party.unkfunc_dqv_020330e0(this->pPARTY->unk_010);
    status::g_Party.basha_ = this->pPARTY->unk_014;
    status::g_Party.haveItemSack_.clear();
    for (int i = 0; i < 263; i++) {
        status::g_Party.haveItemSack_.adds(this->pPARTY->SACKITEM[i], this->pPARTY->SACKCOUNT[i]);
    }
    DqvPartySlots* slots = status::g_Party.getSlots();
    for (int i = 0; i < 4; i++) {
        slots->unkfunc_dqv_02037cac(i, -1);
    }
    for (int i = 0; i < 7; i++) {
        slots->unkfunc_dqv_02037cb8(i, -1);
    }
    for (int i = 0; i < 2; i++) {
        slots->unkfunc_dqv_02037cc8(i, -1);
    }
    for (int i = 0; i < 26; i++) {
        DqvUnk020f2490::Entry* entry = data_020f2490.getEntry(i);
        entry->unk_04 = this->pPARTY->unk_3ac[i];
    }
    status::HaveItemSack* sack = status::g_Party.getHaveItemSack();
    sack->setName(this->pPARTY->SACKNAME);
    sack->unk_448 = this->pPARTY->unk_3fc;
}


// DQV: whether a member's name is taken from the save
static inline bool isNameSaved(int index)
{
    switch (index) {
    case 0:
        return true;
    case 1:
        return true;
    case 2:
        return false;
    case 3:
        return false;
    case 4:
        return false;
    case 5:
        return false;
    case 6:
        return false;
    case 7:
        return false;
    case 8:
        return false;
    case 9:
        return false;
    case 10:
        return false;
    case 11:
        return false;
    case 12:
        return false;
    case 13:
        return true;
    case 14:
        return true;
    case 15:
        return false;
    case 16:
        return true;
    case 19:
        return true;
    }
    return true;
}

THUMB void profile::Profile::deliverDATA_PLAYER()
{
    profile::PROFILE_PLAYER* pp = this->pPLAYER;
    for (int i = 0; i < 97; i++, pp++) {
        if (pp->INDEX == 0) {
            continue;
        }
        MemberStore* store = &g_MemberStore[pp->INDEX];
        status::HaveItem* haveItem = &store->haveItem_;
        data_020df6d4[pp->INDEX] = pp->unk_26;
        if (isNameSaved(pp->INDEX)) {
            store->setName(pp->NAME);
        }
        if ((pp->unk_42 & 0x80) == 0) {
            store->unk_20 = 0;
        } else {
            store->unk_20 = 1;
        }
        store->unk_110 = pp->unk_42 & 0x7f;
        store->unk_24 = pp->unk_3a;
        store->unk_26 = pp->unk_3b;
        store->status_.exp_ = pp->EXP;
        store->status_.setStrength(pp->STRENGTH);
        store->status_.setProtection(pp->PROTECTION);
        store->status_.setHp(pp->HP);
        store->status_.setHpMax(pp->HPMAX);
        store->status_.setMp(pp->MP);
        store->status_.setMpMax(pp->MPMAX);
        store->status_.setAgility(pp->AGILITY);
        store->status_.setWisdom(pp->WISDOM);
        store->status_.setLuck(pp->LUCK);
        store->status_.level_ = pp->LEVEL;
        haveItem->clear();
        for (int j = 0; j < 12; j++) {
            unsigned short v = pp->ITEM[j];
            status::ItemData* item = &haveItem->itemArray_[j];
            item->index_ = v & 0x7fff;
            item->count_ = 1;
            if (v & 0x8000) {
                item->setEquip(true);
            }
        }
        switch (pp->unk_27) {
        case 2:
        case 5:
        case 8:
        case 15:
            break;
        default:
            store->haveAction_.unkfunc_dqv_0200da4c(pp->LEVEL, this->pSTATE->unk_34e, this->pSTATE->unk_350);
            break;
        }
    }
}

THUMB void profile::Profile::func_02040b80()
{
    g_cmnPartyInfo.rideOnType_ = (cmn::PARTY_RIDE_ON_TYPE)this->pPLACE->RIDEON;
    g_cmnPartyInfo.unk_94[0] = this->pPLACE->unk_34;
    dss::Fix32Vector3 ship;
    short mapNo = this->pPLACE->SHIP_MAP;
    ship.vx.value = this->pPLACE->SHIP_X;
    ship.vy.value = this->pPLACE->SHIP_Y;
    ship.vz.value = this->pPLACE->SHIP_Z;
    g_cmnPartyInfo.setShipInfo(mapNo, &ship, this->pPLACE->SHIP_D);
    dss::Fix32Vector3 v;
    v.vx.value = this->pPLACE->unk_20[0];
    v.vy.value = this->pPLACE->unk_20[1];
    v.vz.value = this->pPLACE->unk_20[2];
    g_cmnPartyInfo.unkfunc_dqv_02015430(this->pPLACE->unk_2c, &v);
    func_0203fac4(&data_020d45f8.unk_10, &this->pPLACE->unk_74);
    func_0203fac4(&data_020d45f8.unk_1c, &this->pPLACE->unk_80);
    func_0203fac4(&data_020d45f8.unk_28, &this->pPLACE->unk_8c);
    func_0203fac4(&data_020d45f8.unk_34, &this->pPLACE->unk_98);
    func_0203fac4(&data_020d45f8.unk_40, &this->pPLACE->unk_a4);
    data_020d45f8.unk_54 = this->pPLACE->unk_b0;
    data_020d45f8.unk_58 = this->pPLACE->unk_b4;
    for (int i = 0; i < 9; i++) {
        data_020d4478.unkfunc_dqv_02032410(i % 3, i / 3, this->pPLACE->unk_b8[i]);
    }
    data_020d45f8.unk_6c = this->pPLACE->unk_c4;
    data_020d45f8.unk_70 = this->pPLACE->unk_c8;
    data_020d45f8.unk_74 = this->pPLACE->unk_cc;
    data_020d4478.unkfunc_dqv_02032438(this->pPLACE->unk_d0);
    data_020d45f8.unk_7c = this->pPLACE->unk_d4;
    data_020d45f8.unk_5c = this->pPLACE->unk_d8;
    data_020d4678.unk_00[0] = this->pPLACE->unk_dc[0];
    data_020d4678.unk_00[1] = this->pPLACE->unk_dc[1];
    data_020d4678.unk_00[2] = this->pPLACE->unk_dc[2];
    data_020d4678.unk_00[3] = this->pPLACE->unk_dc[3];
    data_020d4478.unkfunc_dqv_02032544();
}
