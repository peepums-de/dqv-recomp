// Dragon Quest V: DQIV's CommonCommand.cpp (script commands of main: flags,
// the player's lock, items, gold, coins, random flags, counters, the
// sugoroku board, the casino, the ending), rewritten. DQV-only commands are
// named by address (cmd_dqv_<address>).
#pragma ipa file
#include "main/fld/FLDObject.hpp"
#pragma thumb on
#include "main/Commands/CommonCommand.hpp"
#include "main/CommandParameter/CommandParameter.hpp"
#include "main/script/ScriptBaseCommand.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/status/MemberStore.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownSystem.hpp"
#include "ov001/fld/FieldSystem.hpp"
#include "ov005/fld/DqvFieldPlayerManager.hpp"
#include "ov005/fld/FieldParts.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020d45f8.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/text/DqvNameCheck.hpp"
#include "main/text/TextAPI.hpp"
#include "main/dss/Random.hpp"
#include "main/global/DqvSaveTargets.hpp"
#include "main/status/StageStatus.hpp"
#include "main/status/HaveItemSack.hpp"
#include "main/status/StatusChange.hpp"
#include "main/status/StatusChangeOne.hpp"
#include "main/dss/ModelResource.hpp"
#include "main/dss/PaletteEffect.hpp"
#include "main/Commands/CommonScriptCommand.hpp"
#include "ov000/town/DqvTownUnk02152b9c.hpp"
#include "ov001/fld/FieldStage.hpp"
#include "ov004/Opening.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/DssMath.hpp"
#include "main/dss/UnkLanguage.hpp"
#include "main/global/DqvSugoroku.hpp"
#include "main/global/DqvUnk020ef330.hpp"
#include "main/object/DisplayCharacter.hpp"
#include "main/sound/Sound.hpp"
#include "main/window/ShopMenuControl.hpp"
#include "main/Commands/DqvScriptCommand.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/Global.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "ov000/town/TownWindowSystem.hpp"
#include "ov000/town/riseup/TownRiseup.hpp"
#include "ov000/town/TownCharacter.hpp"
#include "main/part/DqvEndingFinPart.hpp"
#include "ov016/casino/MaterielMenuPoker/MaterielMenuPokerSelectcard.hpp"

THUMB int cmd_get_flag(int* param)
{
    switch (param[0]) {
    case 0:
        if (param[2] != 0) {
            if (data_020d432c.check(param[1])) {
                return 1;
            }
        } else if (!data_020d432c.check(param[1])) {
            return 1;
        }
        return 0;
    case 1:
        if (param[2] != 0) {
            if (data_020d42ac.check(param[1])) {
                return 1;
            }
        } else if (!data_020d42ac.check(param[1])) {
            return 1;
        }
        return 0;
    case 2:
        if (param[2] != 0) {
            if (data_020d43ac.check(param[1])) {
                return 1;
            }
        } else if (!data_020d43ac.check(param[1])) {
            return 1;
        }
        return 0;
    }
    return 0;
}

// DQIV's cmd_set_flag (DQV: no Rura map)
THUMB int cmd_dqv_0202e1e0(int* param)
{
    switch (param[0]) {
    case 0:
        if (param[2] != 0) {
            data_020d432c.set(param[1]);
        } else {
            data_020d432c.remove(param[1]);
        }
        break;
    case 1:
        if (param[2] != 0) {
            data_020d42ac.set(param[1]);
        } else {
            data_020d42ac.remove(param[1]);
        }
        break;
    case 2:
        if (param[2] != 0) {
            data_020d43ac.set(param[1]);
        } else {
            data_020d43ac.remove(param[1]);
        }
        break;
    }
    return 1;
}

THUMB int cmd_setup(int* param)
{
    ScriptObjectId id;
    id.id_ = param[0];
    setScriptObjectEnable(*(int*)&id, true);
    return 1;
}

static int g_scp_fade_flag;

// DQIV's cmd_player_lock
THUMB int cmd_dqv_0202e260(int* param)
{
    if (param[0] != 0) {
        g_scp_fade_flag++;
        if (g_GlobalDQ4.isPartId(4) != 0) {
            TownPlayerManager::getSingleton()->setLock(1);
            TownPlayerManager::getSingleton()->charaColl_ = 0;
            TownSystem::getSingleton()->eventCount_.unkfunc_dqv_021312b4(1);
        } else {
            unkfunc_dqv_ov005_02130e54();
            cmn::PlayerManager::setLock(1);
            FieldSystem::getSingleton()->part9_.setLock(1);
        }
        cmn::PartyTalk::getSingleton()->resetPartyTalk();
    } else {
        g_scp_fade_flag--;
        if (g_GlobalDQ4.isPartId(4) != 0) {
            TownPlayerManager::getSingleton()->setLock(0);
            if (!cmn::PlayerManager::isLock()) {
                TownPlayerManager::getSingleton()->charaColl_ = 1;
                TownPlayerManager::getSingleton()->flagMapLink_ = 1;
            }
            TownSystem::getSingleton()->eventCount_.unkfunc_dqv_021312b4(0);
        } else {
            unkfunc_dqv_ov005_02130e54();
            cmn::PlayerManager::setLock(0);
            FieldSystem::getSingleton()->part9_.setLock(0);
        }
    }
    return 1;
}

THUMB int cmd_dqv_0202e334(int* param)
{
    return 0;
}

// DQV: gives (param[3] 0) or takes (1) param[2] of the item param[1] (0xD1,
// the mini medals, are counted apart) to the member param[0], anyone (0) or
// the bag
THUMB int cmd_dqv_0202e338(int* param)
{
    status::g_Party.setPlayerMode();
    int item = param[1];
    if (item == 0xd1) {
        if (param[3] == 0) {
            status::g_Party.addPlayerMedalCoin(param[2]);
            data_020d4718.setMedalExplained(1);
        } else {
            status::g_Party.unkfunc_dqv_020330e0(status::g_Party.unk_28 - param[2]);
        }
        return 1;
    }
    if (param[3] == 0) {
        cmn::PartyTalk::getSingleton()->setPreItem(item);
    }
    if (param[3] == 0 && param[0] != 0) {
        int index = status::g_Party.getSortIndex(param[0]);
        if (index != -1 && !status::g_Party.getPlayerStatus(index)->haveStatusInfo_.isDeath()) {
            int given = 0;
            status::HaveItem* items = &status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveItem_;
            for (unsigned int i = 0; i < (unsigned int)param[2]; i++) {
                items->add(param[1]);
                given++;
                if (items->getCount() == 0xc) {
                    break;
                }
            }
            int rest = param[2];
            if ((unsigned int)rest > (unsigned int)given) {
                rest -= given;
                status::g_Party.getHaveItemSack()->adds(param[1], rest);
            }
            return 1;
        }
    }
    int count = status::g_Party.getCount();
    if (param[3] == 0) {
        int toBag = 1;
        if (param[0] == 0) {
            for (int i = 0; i < count; i++) {
                status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
                if (info->isDeath() == 1) {
                    continue;
                }
                int n = info->haveItem_.getCount();
                if (n + param[2] <= 0xc) {

                    for (unsigned int j = 0; j < (unsigned int)param[2]; j++) {
                        info->haveItem_.add(param[1]);
                    }
                    toBag = 0;
                    break;
                }
            }
        }
        if (toBag == 1) {
            status::g_Party.getHaveItemSack()->adds(param[1], param[2]);
        }
        TextAPI::setMACRO0(0xa, 0x40000000, param[1]);
    } else {
        int left = param[2];
        for (int k = 0; k < count; k++) {
            status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(k)->haveStatusInfo_;
            if (info->haveItem_.isItem(param[1])) {
                for (int i = 0; i < info->haveItem_.getCount(); i++) {
                    if (param[1] == info->haveItem_.getItem(i)) {
                        info->execThrow(i);
                        left--;
                        i--;
                        if (left == 0) {
                            return 1;
                        }
                    }
                }
            }
        }
        if (status::g_Party.unk_08 != 0 && status::g_Party.getHaveItemSack()->isItem(param[1])) {
            for (int i = 0; i < status::g_Party.getHaveItemSack()->getCount(); i++) {
                if (param[1] == status::g_Party.getHaveItemSack()->getItem(i)) {
                    int n = status::g_Party.getHaveItemSack()->getItemCount(i);
                    for (int j = 0; j < n; j++) {
                        status::g_Party.getHaveItemSack()->execThrow(i);
                        if (--left == 0) {
                            return 1;
                        }
                    }
                    break;
                }
            }
        }
    }
    return 1;
}

// DQV: adds (param[1] 0) or takes param[0] gold (not below 0)
THUMB int cmd_dqv_0202e574(int* param)
{
    if (param[1] == 0) {
        status::g_Party.setGold(param[0] + status::g_Party.gold_);
    } else {
        int gold = status::g_Party.gold_ - param[0];
        if (gold < 0) {
            gold = 0;
        }
        status::g_Party.setGold(gold);
    }
    return 1;
}

// DQV: the same for the casino coins
THUMB int cmd_dqv_0202e5a8(int* param)
{
    if (param[1] == 0) {
        status::g_Party.setCasinoCoin(param[0] + status::g_Party.unk_24);
    } else {
        int coins = status::g_Party.unk_24 - param[0];
        if (coins < 0) {
            coins = 0;
        }
        status::g_Party.setCasinoCoin(coins);
    }
    return 1;
}

THUMB int cmd_set_random(int* param)
{
    if (dssrand::rand(param[1]) % param[1] == 0) {
        data_020d43ac.set(param[0]);
    } else {
        data_020d43ac.remove(param[0]);
    }
    return 1;
}

THUMB int cmd_set_random2(int* param)
{
    if ((unsigned int)(dssrand::rand(param[2]) % param[2]) < (unsigned int)param[1]) {
        data_020d43ac.set(param[0]);
    } else {
        data_020d43ac.remove(param[0]);
    }
    return 1;
}

THUMB int cmd_set_ruura_lock(int* param)
{
    g_Stage.setRulaDisable(param[1]);
    g_Stage.setRiremitoDisable(param[0]);
    return 1;
}

THUMB int cmd_dqv_0202e658(int* param)
{
    g_Stage.setLanarutaDisable(param[0]);
    return 1;
}

// DQV: the gold is at least (param[1] 0) or below param[0]
THUMB int cmd_dqv_0202e66c(int* param)
{
    int result = 0;
    if (param[1] == 0) {
        if (status::g_Party.gold_ >= (unsigned int)param[0]) {
            result = 1;
        }
    } else {
        if (status::g_Party.gold_ < (unsigned int)param[0]) {
            result = 1;
        }
    }
    return result;
}

// DQIV's cmd_set_wait_counter
THUMB int cmd_dqv_0202e698(int* param)
{
    data_020d4274.setWaitZero(param[0]);
    return 1;
}

// DQIV's cmd_is_wait_counter
THUMB int cmd_dqv_0202e6ac(int* param)
{
    return data_020d4274.isEndWaitCounter();
}

// DQIV's cmd_is_push_key
THUMB int cmd_dqv_0202e6bc(int* param)
{
    return data_020d4274.checkBottun();
}

THUMB int cmd_set_day_count(int* param)
{
    data_020d4274.setDayCounter(param[0], param[1]);
    return 1;
}

THUMB int cmd_is_day_count(int* param)
{
    return data_020d4274.isEndDayCounter(param[0]);
}

THUMB int cmd_dqv_0202e6f8(int* param)
{
    data_020d4274.setChangeDay();
    return 1;
}

// DQV: an event (param[0] 2): the members 3 and 4 join; 3 takes 4's
// equipment and gets 4's level + 10; the kept monster 0x11 takes member 0x10's
// name and level; then all of them leave again. The three special statuses
// are cleared and the menu background gets param[0]
THUMB int cmd_dqv_0202e708(int* param)
{
    if (param[0] == 2) {
        g_Stage.setMapName("xbb1b2a");
        status::g_Party.add(3, 1);
        status::g_Party.add(4, 1);
        status::g_Party.setPlayerMode();
        int first = status::g_Party.getSortIndex(3);
        int second = status::g_Party.getSortIndex(4);
        status::PlayerStatus* from = status::g_Party.getPlayerStatus(first);
        status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(second)->haveStatusInfo_;
        int equip[4];
        equip[0] = info->haveEquipment_.getEquipItem(0, 0);
        equip[1] = info->haveEquipment_.getEquipItem(1, 0);
        equip[2] = info->haveEquipment_.getEquipItem(2, 0);
        equip[3] = info->haveEquipment_.getEquipItem(3, 0);
        info->levelup(from->haveStatusInfo_.haveStatus_.level_ + 10);
        int count = info->haveItem_.getCount();
        for (int i = 0; i < count; i++) {
            info->execThrow(0);
        }
        for (int i = 0; i < 4; i++) {
            info->haveItem_.add(equip[i]);
        }
        for (int i = 0; i < 4; i++) {
            info->setEquipment(3);
        }
        status::g_Party.del(second);
        status::g_Party.setPlayerMode();
        status::g_Party.del(status::g_Party.getSortIndex(3));
        int store = getMemberStoreBase(0x11);
        if (status::g_Party.getSortIndex(0x10) == -1) {
            status::g_Party.add(0x10, 1);
        }
        status::g_Party.add(store, 1);
        status::g_Party.setPlayerMode();
        int third = status::g_Party.getSortIndex(0x10);
        int fourth = status::g_Party.getSortIndex(store);
        status::PlayerStatus* name = status::g_Party.getPlayerStatus(third);
        status::HaveStatusInfo* monster = &status::g_Party.getPlayerStatus(fourth)->haveStatusInfo_;
        MemberStore* rec = &g_MemberStore[store];
        rec->setName(g_MemberStore[0x10].name_);
        int level = name->haveStatusInfo_.haveStatus_.level_;
        if (level > rec->status_.level_) {
            monster->levelup(level);
        }

        status::g_Party.del(fourth);
        status::g_Party.setPlayerMode();
        status::g_Party.del(status::g_Party.getSortIndex(0x10));
    }
    status::StatusChange::status2b_.clear();
    status::StatusChange::status2c_.clear();
    status::StatusChange::status2f_.clear();
    data_020d4718.unkfunc_dqv_020326dc(param[0]);
    return 1;
}

// DQV: the hero's level is between param[0] and param[1]
THUMB int cmd_dqv_0202e900(int* param)
{
    int index = status::g_Party.getSortIndex(1);
    if (index == -1) {
        return 0;
    }
    unsigned int level = status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveStatus_.level_;
    if (level >= (unsigned int)param[0] && level <= (unsigned int)param[1]) {
        return 1;
    }
    return 0;
}

THUMB int cmd_dqv_0202e93c(int* param)
{
    return 1;
}

THUMB int cmd_dqv_0202e940(int* param)
{
    return 1;
}

// DQV: the party enters the wagon (param[0] 0) or leaves it
THUMB int cmd_dqv_0202e944(int* param)
{
    int enter;
    if (param[0] == 0) {
        enter = 1;
    } else {
        enter = 0;
    }
    g_Stage.setBashaEnter(enter);
    if (g_GlobalDQ4.isPartId(4) != 0) {
        TownPlayerManager::getSingleton()->resetParty();
    }
    return 1;
}

// DQV: a town request runs (data_020d46f8[2] 1-3), or not (param[0] 1)
THUMB int cmd_dqv_0202e97c(int* param)
{
    int result;
    switch (data_020d46f8[2]) {
    case 0:
        result = 0;
        break;
    case 1:
    case 2:
    case 3:
        result = 1;
        break;
    default:
        result = 0;
        break;
    }
    if (param[0] == 1) {
        if (result == 0) {
            result = 1;
        } else {
            result = 0;
        }
    }
    return result;
}

// DQV: the wagon is given; the party (up to 9) is kept in the stage flags
THUMB int cmd_dqv_0202e9bc()
{
    g_Stage.setBashaEnable(true);
    status::g_Party.basha_ = 1;
    status::g_Party.setNormalMode();
    for (int i = 0; i < 9; i++) {
        if (status::g_Party.getCount() > i) {
            data_020d4478.unk_dqv_264[i] = status::g_Party.getPlayerIndex(i);
        } else {
            data_020d4478.unk_dqv_264[i] = 0;
        }
    }
    return 1;
}

THUMB int cmd_map_black(int* param)
{
    NNSG3dResTex* obj = getLastModelTexture();
    dss::Fix32Vector3 pos(0, 0, 0);
    applyModelPaletteRgbRate(obj, pos);
    return 1;
}

// DQV: the inn's greeting (param[0] 0 or 1: the first, else the second)
THUMB int cmd_dqv_0202ea4c(int* param)
{
    if (param[0] == 0 || param[0] + 1 == 2) {
        if (data_020d4478.unkfunc_dqv_02031f2c() == 1) {
            return 1;
        }
        return 0;
    }
    if (data_020d4478.unkfunc_dqv_02031f2c() == 2) {
        return 1;
    }
    return 0;
}

// DQV: the time zone is param[0] (1-4)
THUMB int cmd_dqv_0202ea84(int* param)
{
    if (data_020d4478.getTimeZone() == 1 && param[0] == 1) {
        return 1;
    }
    if (data_020d4478.getTimeZone() == 2 && param[0] == 2) {
        return 1;
    }
    if (data_020d4478.getTimeZone() == 3 && param[0] == 3) {
        return 1;
    }
    if (data_020d4478.getTimeZone() == 4 && param[0] == 4) {
        return 1;
    }
    return 0;
}

// DQV: sets the time zone (param[0] + 1) and reloads the stage
THUMB int cmd_dqv_0202eae0(int* param)
{
    data_020d4478.unkfunc_dqv_02031ed8(param[0] + 1);
    if (g_GlobalDQ4.isPartId(6) == 1) {
        fld::FieldStage::getSingleton()->ChangeTime(1);
    } else {
        DqvTownUnk02152b9c::getSingleton()->loadStage();
    }
    return 1;
}

THUMB int cmd_dqv_0202eb1c(int* param)
{
    g_Stage.unk_dqv_ac = param[0];
    return 1;
}

THUMB void __cmd_key_wait_type_b::initialize(char* scriptParam)
{
}

THUMB void __cmd_key_wait_type_b::execute()
{
}

THUMB int __cmd_key_wait_type_b::isEnd()
{
    return data_020d4274.checkBottun();
}

__cmd_key_wait_type_b g_cmd_key_wait_type_b;

// DQV: the placement character's rotation (degrees param[0..2])
THUMB int cmd_dqv_0202eb44(int* param)
{
    dss::Vector3<short> rot;
    dss::Fix32 x;
    dss::Fix32 y;
    dss::Fix32 z;
    x.value = param[0];
    y.value = param[1];
    z.value = param[2];
    rot.vx = degreeToAngle(x);
    rot.vy = degreeToAngle(y);
    rot.vz = degreeToAngle(z);
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setRotate(ctrl, rot);
    return 1;
}

// DQV: the sleeping characters' offsets (param[1..3], 0: the set's default;
// param[0]: 0 one set, 1 the other)
THUMB int cmd_dqv_0202ebc0(int* param)
{
    dss::Fix32 body = 0L;
    body.value = param[1];
    dss::Fix32 head = 0L;
    head.value = param[2];
    dss::Fix32 height = 0L;
    height.value = param[3];
    if (param[0] == 0) {
        if (body == dss::Fix32(0L)) {
            body = dss::Fix32(0.27f);
        }
        if (head == dss::Fix32(0L)) {
            head = dss::Fix32(0.173f);
        }
        if (height == dss::Fix32(0L)) {
            height = dss::Fix32(0.194f);
        }
    } else if (param[0] == 1) {
        if (body == dss::Fix32(0L)) {
            body = dss::Fix32(0.254f);
        }
        if (head == dss::Fix32(0L)) {
            head = dss::Fix32(0.169f);
        }
        if (height == dss::Fix32(0L)) {
            height = dss::Fix32(0.455f);
        }
    }
    DisplayCharacter::sleepBodyOffset_ = dss::Fix32(body);
    DisplayCharacter::sleepHeadOffset_ = dss::Fix32(head);
    DisplayCharacter::sleepHeight_ = dss::Fix32(height);
    return 1;
}

// DQV: the casino games (param[0] 0, 1: a minigame), the menus 0x1A, 0x24,
// 0x27 (2-4), or the board game (5: the town kept to come back to)
THUMB int cmd_dqv_0202ed28(int* param)
{
    switch (param[0]) {
    case 0:
    case 1:
        TownPlayerManager::getSingleton()->setLock(1);
        g_cmnPartyInfo.unk_dqv_9c = 1;
        data_0209d6cc.setMinigame(param[0]);
        data_ov019_02185d44.gameKind_ = param[1];
        data_0209d6cc.unkfunc_dqv_02009c3c();
        break;
    case 3: {
        int ctrl = getPlacementCtrlId();
        TownCharacterManager::getSingleton()->setPlayerDirection(ctrl);
        data_020d9af0.menuType_ = 0x24;
        data_020d9af0.state_ = 7;
        g_cmnPartyInfo.unk_c0[0] = ctrl;
        break;
    }
    case 4: {
        int ctrl = getPlacementCtrlId();
        TownCharacterManager::getSingleton()->setPlayerDirection(ctrl);
        data_020d9af0.menuType_ = 0x27;
        data_020d9af0.state_ = 7;
        g_cmnPartyInfo.unk_c0[0] = ctrl;
        break;
    }
    case 2: {
        int ctrl = getPlacementCtrlId();
        TownCharacterManager::getSingleton()->setPlayerDirection(ctrl);
        data_020d9af0.menuType_ = 0x1a;
        data_020d9af0.state_ = 7;
        g_cmnPartyInfo.unk_c0[0] = ctrl;
        break;
    }
    case 5: {
        g_cmnPartyInfo.unkfunc_dqv_020154fc(1, data_0209d6cc.mapNo_, 0);
        dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
        data_020de2fc.unk_38 = data_0209d6cc.mapNo_;
        data_020de2fc.unk_3c = pos;
        data_020de2fc.unk_48 = TownPlayerManager::getSingleton()->getDirection();
        data_020dc07c.unk_0c = 1;
        data_0209d6cc.startTown(data_0209d6cc.mapNo_);
        break;
    }
    }
    return 1;
}

THUMB int cmd_dqv_0202ee5c(int* param)
{
    return 1;
}

// DQV: back to the title, the save info set to param[0] and the place param[1..3]
THUMB int cmd_dqv_0202ee60(int* param)
{
    data_0209d6cc.startTitle();
    unkfunc_dqv_02043afc()->count_ = 1;
    int value = param[0];
    unkfunc_dqv_02043afc()->unk08_ = value;
    dss::Fix32Vector3 pos;
    pos.vx.value = param[1];
    pos.vy.value = param[2];
    pos.vz.value = param[3];
    unkfunc_dqv_02043afc()->unk0c_ = pos;
    Sound::unkfunc_02055998(0xf);
    return 1;
}

THUMB int cmd_dqv_0202eeac(int* param)
{
    data_0209d6cc.startTheEnd();
    return 1;
}

THUMB int cmd_dqv_0202eebc(int* param)
{
    if (unkfunc_dqv_020464e8() == 1) {
        return EndingTheEndPart::getSingleton()->isEnd();
    }
    return ((DqvEndingFinPart*)unkfunc_dqv_0208ae8c())->isEnd();
}

THUMB int cmd_dqv_0202eedc(int* param)
{
    return EndingPetalPart::getSingleton()->isEnd();
}

THUMB int cmd_dqv_0202eee8(int* param)
{
    g_Stage.setTimeZoneEnable(1);
    data_020d4478.unkfunc_dqv_02031ed8(param[0]);
    return 1;
}

// DQV: the player stands inside the box param[0..2] - param[3..5]
THUMB int cmd_dqv_0202ef08(int* param)
{
    dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
    if (param[0] < pos.vx.value && param[3] > pos.vx.value
        && param[1] < pos.vy.value && param[4] > pos.vy.value
        && param[2] < pos.vz.value && param[5] > pos.vz.value) {
        return 1;
    }
    return 0;
}

THUMB int cmd_dqv_0202ef6c(int* param)
{
    int words = 0;
    if (param[0] == 0) {
        words = param[1];
    }
    data_020ef2f0.unk_20[0] = words;
    return 1;
}

// DQV: three members' words (param[2], [4], [6]) and their talk sounds (param[1], [3], [5])
THUMB int cmd_dqv_0202ef84(int* param)
{
    int words[3];
    words[0] = param[2];
    words[1] = param[4];
    words[2] = param[6];
    signed char kind[3];
    kind[0] = param[1];
    kind[1] = param[3];
    kind[2] = param[5];
    for (int i = 0; i < 3; i++) {
        data_020ef2f0.unk_20[i] = words[i];
        int sound = 0x30;
        switch (kind[i]) {
        case 1:
            sound = 0x31;
            break;
        case 2:
            sound = 0x32;
            break;
        case 3:
            sound = 0x33;
            break;
        case 4:
            sound = 0x39;
            break;
        }
        data_020ef2f0.unk_00[i] = sound;
    }
    return 1;
}

// DQV: an action a script waited for has gone to it (unk_2c): the player is
// free again; else data_020ef2f0.unk_40.unk_00[0] = param[0]
THUMB int cmd_dqv_0202eff8(int* param)
{
    if (data_020ef2f0.unk_2c == 1) {
        if (g_GlobalDQ4.isPartId(4) != 0) {
            TownPlayerManager::getSingleton()->setLock(0);
        } else {
            unkfunc_dqv_ov005_02130e54();
            cmn::PlayerManager::setLock(0);
        }
        data_020ef2f0.unkfunc_dqv_0203f1a0();
        data_020ef2f0.unk_2c = 0;
        return 1;
    }
    data_020ef2f0.unk_40.unk_00[0] = param[0];
    return 0;
}

THUMB int cmd_dqv_0202f04c(int* param)
{
    short value[8];
    value[0] = param[0];
    value[1] = param[1];
    value[2] = param[2];
    value[3] = param[3];
    value[4] = param[4];
    value[5] = param[5];
    value[6] = param[6];
    value[7] = param[7];
    if (data_020ef2f0.unk_2c == 1) {
        TownPlayerManager::getSingleton()->setLock(0);
        data_020ef2f0.unkfunc_dqv_0203f1a0();
        data_020ef2f0.unk_2c = 0;
        return 1;
    }
    data_020ef2f0.setActions(value, 8);
    return 0;
}

THUMB int cmd_dqv_0202f0a8(int* param)
{
    if (param[0] == data_020ef2f0.unk_40.unk_14) {
        return 1;
    }
    return 0;
}

THUMB int cmd_dqv_0202f0c0(int* param)
{
    if (data_020ef2f0.unk_2c == 1) {
        TownPlayerManager::getSingleton()->setLock(0);
        data_020ef2f0.unkfunc_dqv_0203f1a0();
        data_020ef2f0.unk_2c = 0;
        return 1;
    }
    data_020ef2f0.unk_40.unk_00[0] = param[0];
    return 0;
}

// DQV: the sugoroku board's walk starts (25 steps), by the placement character
THUMB void __cmd_dqv_0202f0f8::initialize(char* scriptParam)
{
    g_cmnPartyInfo.unk_c0[0] = getPlacementCtrlId();
    unkfunc_dqv_0214baa8()->unk_1460 = 0;
    unkfunc_dqv_0214baa8()->nextCommand_ = 0x19;
}

THUMB void __cmd_dqv_0202f0f8::execute()
{
}

THUMB int __cmd_dqv_0202f0f8::isEnd()
{
    return unkfunc_dqv_0214baa8()->unk_1738;
}

__cmd_dqv_0202f0f8 g_cmd_dqv_0202f0f8;

THUMB int cmd_dqv_0202f138(int* param)
{
    data_020dc07c.unk_0c = 7;
    return 1;
}

// DQV: off the sugoroku board: the party gathers on the player and the
// player is free; on map 0x223 the player falls
THUMB int cmd_dqv_0202f148(int* param)
{
    dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
    TownPlayerManager::getSingleton()->setPartyToFirst(pos);
    TownPlayerManager::getSingleton()->unkVirtual_14();
    g_cmnPartyInfo.unkfunc_dqv_020154fc(0, 0, 1);
    data_020de2fc.unk_7c = 0;
    TownPlayerManager::getSingleton()->setLock(0);
    if (data_0209d6cc.mapNo_ == 0x223) {
        TownPlayerManager::getSingleton()->player_.actionType_ = (TOWN_PLAYER_ACTION_TYPE)3;
        TownPlayerManager::getSingleton()->player_.fallAction_.setCollFall();
        TownPlayerManager::getSingleton()->player_.fallAction_.count_ = 3;
    }
    return 1;
}

// DQV: puts param[2] of the item param[0] into the bag (param[1] 0) or takes
// them out of it (0xD1, the mini medals, are counted apart)
THUMB int cmd_dqv_0202f1fc(int* param)
{
    status::HaveItemSack* sack = status::g_Party.getHaveItemSack();
    if (param[1] == 0) {
        if (param[0] == 0xd1) {
            status::g_Party.addPlayerMedalCoin(param[2]);
            data_020d4718.setMedalExplained(1);
            return 1;
        }
        sack->adds(param[0], param[2]);
        cmn::PartyTalk::getSingleton()->setPreItem(param[0]);
    } else {
        if (param[0] == 0xd1) {
            status::g_Party.unkfunc_dqv_020330e0(status::g_Party.unk_28 - param[2]);
            return 1;
        }
        if (!sack->isItem(param[0])) {
            return 1;
        }
        int count = sack->getCount();
        int index = 0;
        for (int i = 0; i < count; i++) {
            if (param[0] == sack->getItem(i)) {
                index = i;
                break;
            }
        }
        for (unsigned int i = 0; i < (unsigned int)param[2]; i++) {
            sack->execThrow(index);
            if (!sack->isItem(param[0])) {
                break;
            }
        }
    }
    return 1;
}

// DQV: waits param[0] frames
THUMB void __cmd_dqv_0202f2b4::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    count_ = 0;
    wait_ = param[0];
}

THUMB void __cmd_dqv_0202f2b4::execute()
{
    count_++;
}

THUMB int __cmd_dqv_0202f2b4::isEnd()
{
    if (count_ >= wait_) {
        return 1;
    }
    return 0;
}

__cmd_dqv_0202f2b4 g_cmd_dqv_0202f2b4;

THUMB int cmd_dqv_0202f2d8(int* param)
{
    if (param[0] == 0) {
        TownPlayerManager::getSingleton()->unkfunc_dqv_0213e748();
    }
    return 1;
}

// DQV: every member's bag is full (param[0] 1) or not (0)
THUMB int cmd_dqv_0202f2ec(int* param)
{
    status::g_Party.setPlayerMode();
    int full = 1;
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveItem_.getCount() != 0xc) {
            full = 0;
            break;
        }
    }
    if ((param[0] == 0 && full == 0) || (param[0] == 1 && full == 1)) {
        return 1;
    }
    return 0;
}

// DQV: the user string 0 is the text 0x3DC when the hero's name is the text
// 0x3DB, else 0x3DB
THUMB int cmd_dqv_0202f344(int* param)
{
    char text[0x200];
    char other[0x200];
    TextAPI::extractText(text, 0x200, 0xe0000000, 0x3db);
    TextAPI::extractText(other, 0x200, 0xe0000000, 0x3dc);
    if (dss::strcmp(g_MemberStore[1].name_, text) == 0) {
        TextAPI::setUserString(0, other);
    } else {
        TextAPI::setUserString(0, text);
    }
    TextAPI::setMACRO0(0x78, 0xd0000000, 0);
    return 1;
}

// DQV: the hero pays 8 MP (to the Rura link)
THUMB int cmd_dqv_0202f3ac(int* param)
{
    g_cmnPartyInfo.unkfunc_dqv_020154f4(3);
    data_020a10f8.setRuraLink();
    status::HaveStatusInfo* info = &status::g_Party.getPlayerStatusForPlayerIndex(1)->haveStatusInfo_;
    int mp = info->getMp() - 8;
    info->setMp(dss::clamp(0, mp, 999));
    return 1;
}

// DQV: the party in the order of the four characters param[0..3]
THUMB int cmd_dqv_0202f3fc(int* param)
{
    status::g_Party.unkfunc_dqv_0200c004();
    int count = status::g_Party.getCount();
    int order[4] = {-1};
    for (int i = 0; i < 4; i++) {
        order[i] = -1;
    }
    int chara[4];
    chara[0] = param[0];
    chara[1] = param[1];
    chara[2] = param[2];
    chara[3] = param[3];
    int* out;
    int k;
    for (k = 0, out = order; k < 4; k++) {
        for (int i = 0; i < count; i++) {
            if (chara[k] == status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.charaIndex_) {
                *out++ = i;
                break;
            }
        }
    }
    status::g_Party.reorder(order[0], order[1], order[2], order[3]);
    cmn::GameManager::getSingleton()->resetParty();
    g_Stage.unkfunc_dqv_0203958c(0);
    return 1;
}

THUMB int cmd_dqv_0202f4ac(int* param)
{
    g_Stage.unkfunc_dqv_0203958c(param[0]);
    return 1;
}

// DQV: the first three monsters in the party (not 0x11) are kept
THUMB int cmd_dqv_0202f4c0(int* param)
{
    status::g_Party.setBattleMode();
    for (int i = 0; i < 3; i++) {
        data_020d4718.unk_1a[i] = -1;
    }
    int n = 0;
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
        if (info->haveStatus_.type_ == 5 && info->haveStatus_.charaIndex_ != 0x11) {
            data_020d4718.unk_1a[n] = info->haveStatus_.playerIndex_;
            n++;
        }
        if (n == 3) {
            break;
        }
    }
    return 1;
}

THUMB int cmd_dqv_0202f528(int* param)
{
    if (data_020d4718.unk_1a[param[0]] != -1) {
        return 1;
    }
    return 0;
}

// DQV: the placement character takes the kept monster param[0]'s look
THUMB int cmd_dqv_0202f544(int* param)
{
    int member = data_020d4718.unk_1a[param[0]];
    if (member != -1) {
        int ctrl = getPlacementCtrlId();
        int icon = g_MemberStore[member].getIconIndex();
        TownCharacterManager::getSingleton()->character_[ctrl]->changePose(icon);
    }
    return 1;
}

THUMB int cmd_dqv_0202f58c(int* param)
{
    TextAPI::setMACRO0(0x7e, 0x50000000, data_020d4718.unk_1a[param[0]]);
    return 1;
}

// DQV: the steps left in minutes
THUMB int cmd_dqv_0202f5ac(int* param)
{
    TextAPI::setMACRO0(0x71, 0xf0000000, data_020de37c.unk_20 / 60);
    return 1;
}

// DQV: the third kept monster talks (its line and talk sound from
// dq5ds_partytalk_monster.dat)
THUMB void __cmd_dqv_0202f5cc::initialize(char* scriptParam)
{
    PartyTalkMonsterData::load();
    MemberStore* store = &g_MemberStore[data_020d4718.unk_1a[2]];
    int kind = store->charaIndex_;
    int index = kind + 0x36;
    if (kind == 0x56) {
        index = 0x8e;
    }
    if (kind == 0x57) {
        index = 0x8f;
    }
    PartyTalkMonsterRecord* data = PartyTalkMonsterData::get(index);
    int sound = 0x30;
    switch (data->sound_) {
    case 0:
        break;
    case 0x13:
        sound = 0x33;
        break;
    case 0x14:
        sound = 0x32;
        break;
    case 0x15:
        sound = 0x31;
        break;
    }
    cmn::g_talkSound.setOrderMessage((cmn::TalkSoundManager::MESSAGESOUND)sound);
    cmn::g_talkSound.setMessageSound(1, -1);
    TownWindowSystem::getSingleton()->unkfunc_dqv_02148d6c(data->message_, 1);
    PartyTalkMonsterData::unload();
}

THUMB int __cmd_dqv_0202f5cc::isEnd()
{
    if (TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec() == 0 && TownWindowSystem::getSingleton()->isOpen() == 0) {
        return 1;
    }
    return 0;
}

__cmd_dqv_0202f5cc g_cmd_dqv_0202f5cc;

THUMB int cmd_dqv_0202f69c(int* param)
{
    g_Stage.unkfunc_dqv_02039454(param[0]);
    return 1;
}

THUMB int cmd_dqv_0202f6b0(int* param)
{
    int type = 0;
    switch (param[0]) {
    case 0:
        if (data_020d4718.unk_04 == 2) {
            type = 1;
        } else {
            type = 2;
        }
        break;
    case 1:
        type = 0;
        break;
    case 2:
        type = 1;
        break;
    case 3:
        type = 2;
        break;
    }
    data_020d445c = type;
    g_Stage.unk_dqv_a4 = g_charaData.getShopIndexRecord(data_0209d6cc.mapType_, type);
    return 1;
}

THUMB int cmd_dqv_0202f710(int* param)
{
    unkfunc_dqv_02034660();
    return 1;
}

THUMB int cmd_dqv_0202f71c(int* param)
{
    switch (param[0]) {
    case 0:
        data_020d45f8.unk_70 = param[1];
        data_020d45f8.unk_6c = param[2];
        break;
    case 1:
        data_020d4478.unkfunc_dqv_02032438(param[1]);
        data_020d45f8.unk_74 = param[2];
        break;
    case 2:
        data_020d45f8.unk_7c = param[2];
        break;
    }
    return 1;
}

THUMB int cmd_dqv_0202f760(int* param)
{
    g_Stage.unkfunc_dqv_02039498(1);
    return 1;
}

// DQV: a member's equipped item (param[2]: the slot, 5-8 the accessories)
// rises up over the player or at param[4..6] (param[3] not 0); param[1] is
// the member (param[0] 0: the nth walking, else by player index)
THUMB void __cmd_dqv_0202f774::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    status::g_Party.setAllPlayerMode();
    int index;
    if (param[0] == 0) {
        index = param[1] - 1;
        if (index >= status::g_Party.getCarriageOutCount()) {
            return;
        }
    } else {
        index = status::g_Party.getSortIndex(param[1]);
        if (index == -1) {
            return;
        }
    }
    status::HaveEquipment* equip = &status::g_Party.getPlayerStatus(index)->haveStatusInfo_.haveEquipment_;
    int item = 0;
    switch (param[2]) {
    case 0:
        item = equip->getEquipItem(0, 0);
        break;
    case 1:
        item = equip->getEquipItem(1, 0);
        break;
    case 2:
        item = equip->getEquipItem(2, 0);
        break;
    case 3:
        item = equip->getEquipItem(3, 0);
        break;
    case 4:
        item = equip->getEquipItem(4, 0);
        break;
    case 5:
        item = equip->getEquipItem(4, 1);
        break;
    case 6:
        item = equip->getEquipItem(4, 2);
        break;
    case 7:
        item = equip->getEquipItem(4, 3);
        break;
    case 8:
        item = equip->getEquipItem(4, 4);
        break;
    }
    if (item != 0) {
        dss::Fix32Vector3 pos;
        if (param[3] == 0) {
            pos = TownPlayerManager::getSingleton()->getPosition();
        } else {
            pos.vx.value = param[4];
            pos.vy.value = param[5];
            pos.vz.value = param[6];
        }
        riseup_ = TownRiseupManager::getSingleton()->setup(item, pos);
    }
}

THUMB int __cmd_dqv_0202f774::isEnd()
{
    if (!TownRiseupManager::getSingleton()->isUsed(riseup_)) {
        return 1;
    }
    return 0;
}

__cmd_dqv_0202f774 g_cmd_dqv_0202f774;

THUMB int cmd_dqv_0202f8d8(int* param)
{
    g_GlobalFade.skipNext_ = 1;
    return 1;
}

THUMB int cmd_dqv_0202f8e4(int* param)
{
    unkfunc_dqv_02034674();
    return 1;
}
