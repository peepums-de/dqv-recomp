// Dragon Quest V: from DQIV-DECOMP's src/main/status/UseAction.cpp, changed to DQV's
// (DQV's own action record from data/leveldata/dq5ds_action.dat; the flag words,
// AI and action types are DQV's own; the message macros are DQV's own sets)
#include "main/status/UseAction.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/BaseActionStatus.hpp"
#include "main/status/UseActionMacro.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/HaveAction.hpp"
#include "main/status/HaveEquipment.hpp"
#include "main/status/StatusChange.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/text/TextAPI.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/global/Global.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/dss/Random.hpp"
#include "ov003/status/MonsterParty.hpp"
#include "ov000/town/TownFurniture.hpp"
#include "main/status/DqvActionExecute.hpp"



// DQV's action statics (data_020a3138; defined at the end so they keep their order)
struct DqvUseActionData {
    status::UseActionParam* useActionParam_;   // +0  the action being executed
    ActionDataRecord* actionParam_;            // +4  the action record last read
    int unk_08_;                               // +8  not 0: effect values are the maximum
};
extern DqvUseActionData data_020a3138;
extern int data_020a3144;

ARM void status::UseAction::func_02021b4c(int index)
{
    data_020a3138.actionParam_ = ActionData::get(index);
}

THUMB void status::UseAction::initialize()
{
}

THUMB int status::UseAction::func_02021b9c(int actionIndex)
{
    func_02021b4c(actionIndex);
    return data_020a3138.actionParam_->unk37;
}

THUMB int status::UseAction::func_02021bb0(int actionIndex)
{
    func_02021b4c(actionIndex);
    return data_020a3138.actionParam_->defenceKind;
}

THUMB int status::UseAction::func_02021bc4(int actionIndex)
{
    func_02021b4c(actionIndex);
    return (data_020a3138.actionParam_->defence & 0x38) << 0x15 >> 0x18;
}

THUMB bool status::UseAction::func_02021be0(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_3b & 0x80) << 0x11) >> 0x18) == 1) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::func_02021c08(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_3b & 0x20) << 0x13) >> 0x18) == 1) {
        return 1;
    }
    return 0;
}

THUMB int status::UseAction::getUseMp(int actionIndex)
{
    func_02021b4c(actionIndex);
    return data_020a3138.actionParam_->useMP;
}

THUMB int status::UseAction::getMenuMessage(int actionIndex)
{
    func_02021b4c(actionIndex);
    return data_020a3138.actionParam_->menuMes;
}

THUMB int status::UseAction::getWordDBIndex(int actionIndex)
{
    func_02021b4c(actionIndex);
    return actionIndex;
}

THUMB status::UseItem::UseType status::UseAction::getUseType(int itemIndex)
{
    func_02021b4c(itemIndex);
    switch ((char)(data_020a3138.actionParam_->unk_3d & 7)) {
    case 0:
        return status::UseItem::None;
    case 1:
        return status::UseItem::Myself;
    case 2:
        return status::UseItem::Friend;
    case 3:
        return status::UseItem::Enemy;
    case 4:
        return status::UseItem::Both;
    default:
        return status::UseItem::None;
    }
}

THUMB status::UseItem::UseArea status::UseAction::getUseArea(int itemIndex)
{
    func_02021b4c(itemIndex);
    switch ((data_020a3138.actionParam_->unk_3d & 0x38) << 0x15 >> 0x18) {
    case 0:
        return status::UseItem::Zero;
    case 1:
        return status::UseItem::One;
    case 2:
        return status::UseItem::Group;
    case 3:
        return status::UseItem::All;
    case 4:
        return status::UseItem::Horse;
    case 5:
        return status::UseItem::UsuallyHorse;
    case 6:
        return status::UseItem::BattleHorse;
    default:
        return status::UseItem::One;
    }
}

THUMB int status::UseAction::getEffectValueToMonster(int actionIndex)
{
    func_02021b4c(actionIndex);
    unsigned int minVal = data_020a3138.actionParam_->monsterMin;
    unsigned int maxVal = data_020a3138.actionParam_->monsterMax;
    if (data_020a3138.unk_08_ == 0) {
        maxVal = minVal + dssrand::rand((maxVal - minVal + 1));
    }
    return maxVal;
}

THUMB int status::UseAction::getEffectValueToPlayer(int actionIndex)
{
    func_02021b4c(actionIndex);
    unsigned int minVal = data_020a3138.actionParam_->playerMin;
    unsigned int maxVal = data_020a3138.actionParam_->playerMax;
    if (data_020a3138.unk_08_ == 0) {
        maxVal = minVal + dssrand::rand((maxVal - minVal + 1));
    }
    return maxVal;
}

THUMB int status::UseAction::getEffectValueForAvarage(int actionIndex)
{
    func_02021b4c(actionIndex);
    unsigned int sum = data_020a3138.actionParam_->monsterMin + data_020a3138.actionParam_->monsterMax;
    int tmp = sum + (sum >> 31);
    return (tmp >> 1);
}

THUMB int status::UseAction::getEffectValueToMonsterMin(int actionIndex)
{
    func_02021b4c(actionIndex);
    return data_020a3138.actionParam_->monsterMin;
}

THUMB int status::UseAction::getEffectValueToPlayerMin(int actionIndex)
{
    func_02021b4c(actionIndex);
    return data_020a3138.actionParam_->playerMin;
}

THUMB status::UseAction::DamageType status::UseAction::getDamageType(int actionIndex)
{
    func_02021b4c(actionIndex);
    switch (data_020a3138.actionParam_->canceltype) {
    case 0:
        return DamageTypeNone;
    case 1:
        return DamageTypeDamage;
    case 2:
        return DamageTypeRecovery;
    case 3:
        return DamageTypeInstantDeath;
    case 4:
        return DamageTypeRebirth;
    case 5:
        return DamageTypeAddMp;
    case 6:
        return DamageTypeSubMp;
    case 7:
        return DamageTypeStatusClear;
    case 18:
        return DamageTypeAstoron;
    case 19:
        return DamageTypeSpazz;
    case 20:
        return DamageTypeSleep;
    case 22:
        return DamageTypeBaikiruto;
    case 26:
        return DamageTypeMahokanta;
    case 29:
        return DamageTypeMahoton;
    case 31:
        return DamageTypeConfusion;
    case 33:
        return DamageTypePoison;
    case 23:
        return DamageTypeDefenceChange;
    case 13:
        return DamageTypeAgilityChange;
    case 30:
        return DamageTypeDragoram;
    case 21:
        return DamageTypeManusa;
    case 25:
        return DamageTypeFubaha;
    case 40:
        return DamageTypeDefence;
    case 41:
        return DamageTypeFizzleZone;
    case 27:
        return DamageTypeMosyasu;
    case 32:
        return DamageTypePath1;
    case 28:
        return DamageTypePowerSave;
    case 42:
        return DamageTypeTimeStop;
    case 34:
    case 39:
        return DamageTypeNone;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 14:
    case 15:
    case 16:
    case 17:
    case 24:
    case 35:
    case 36:
    case 37:
    case 38:
    default:
        return DamageTypeNone;
    }
}

THUMB bool status::UseAction::func_02021e80(int actionIndex)
{
    func_02021b4c(actionIndex);
    return (char)(data_020a3138.actionParam_->unk_38 & 1);
}

THUMB bool status::UseAction::func_02021ea0(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_38 & 2) << 0x17) >> 0x18)) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::func_02021ec4(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_38 & 4) << 0x16) >> 0x18)) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::func_02021ee8(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_38 & 0x10) << 0x14) >> 0x18)) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::func_02021f0c(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_38 & 0x20) << 0x13) >> 0x18)) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::func_02021f30(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_38 & 0x40) << 0x12) >> 0x18)) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::func_02021f54(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_38 & 0x80) << 0x11) >> 0x18)) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::func_02021f78(int actionIndex)
{
    func_02021b4c(actionIndex);
    return (char)(data_020a3138.actionParam_->unk_39 & 1);
}

THUMB bool status::UseAction::func_02021f98(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_39 & 2) << 0x17) >> 0x18)) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::func_02021fbc(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_39 & 4) << 0x16) >> 0x18)) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::func_02021fe0(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_39 & 8) << 0x15) >> 0x18)) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::func_02022004(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_39 & 0x10) << 0x14) >> 0x18)) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::func_02022028(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_39 & 0x80) << 0x11) >> 0x18)) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::func_0202204c(int actionIndex)
{
    func_02021b4c(actionIndex);
    return (char)(data_020a3138.actionParam_->unk_3a & 1);
}

THUMB bool status::UseAction::func_0202206c(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_3a & 2) << 0x17) >> 0x18)) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::func_02022090(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_3a & 8) << 0x15) >> 0x18)) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::func_020220b4(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_3a & 0x10) << 0x14) >> 0x18)) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::func_020220d8(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_3a & 0x40) << 0x12) >> 0x18)) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::isMahoton(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_3b & 0x10) << 0x14) >> 0x18)) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::func_02022120(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_3b & 2) << 0x17) >> 0x18)) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::func_02022144(int actionIndex)
{
    func_02021b4c(actionIndex);
    if ((((data_020a3138.actionParam_->unk_39 & 0x40) << 0x12) >> 0x18)) {
        return 1;
    }
    return 0;
}

THUMB bool status::UseAction::isUse(int actionIndex, status::HaveStatusInfo* actorStatusInfo)
{
    int useMp = getUseMp(actionIndex);
    int mp = actorStatusInfo->getMp();

    if (useMp <= mp) {
        return true;
    }

    useMp = getUseMp(actionIndex);
    if (useMp == 0xff && actorStatusInfo->getMp() != 0) {
        return true;
    }

    return false;
}

THUMB status::UseAction::AIType status::UseAction::getAIType(int actionIndex)
{
    func_02021b4c(actionIndex);
    switch ((char)(data_020a3138.actionParam_->unk_3e & 0xf)) {
    case 1:
        return Attack;
    case 2:
        return Defence;
    case 3:
        return Assist;
    case 4:
        return Recovery;
    case 0:
        return Invalid;
    default:
        return Attack;
    }
}

THUMB status::UseAction::ActionType status::UseAction::getActionType(int actionIndex)
{
    func_02021b4c(actionIndex);
    switch (data_020a3138.actionParam_->type) {
    case 1:
    case 3:
        return ActionTypeMagic;
    case 2:
    case 4:
        return ActionTypeSkill;
    case 0:
    default:
        return ActionTypeNone;
    }
}

THUMB void status::UseAction::execUse(status::UseActionParam* useActionParam)
{
    data_020a3138.useActionParam_ = useActionParam;
    if (status::HaveAction::isBattleMode()) {
        execAction(useActionParam, 1);
    } else {
        execAction(useActionParam, 0);
    }
}

THUMB void status::UseActionMacro::setBeforeMacro(status::CharacterStatus* actor, int actionIndex)
{
    TextAPI::setMACRO0(0x11, 0x70000000, status::UseAction::getWordDBIndex(actionIndex));
}

THUMB void status::UseActionMacro::setExecMacro(status::CharacterStatus* actor, status::CharacterStatus* target, int actionIndex)
{
    TextAPI::setMACRO0(0x11, 0x70000000, status::UseAction::getWordDBIndex(actionIndex));
    if (actor->haveBattleStatus_.getSelectCommand() == status::HaveBattleStatus::UseItem) {
        TextAPI::setMACRO0(0xa, 0x40000000, actor->haveBattleStatus_.selectItem_);
    }
    if (actionIndex == 0xf2) {
        TextAPI::setMACRO0(0xa, 0x40000000, 0x6f);
    }
    if (actionIndex == 0xea && target != 0) {
        TextAPI::setMACRO0(0xd, 0x60000000, target->characterIndex_);
    }
    if (actionIndex == 0x5a) {
        TextAPI::setMACRO0(4, 0x70000000, 0x5a);
    }
    if (actionIndex == 0x5b) {
        TextAPI::setMACRO0(4, 0x70000000, 0x5b);
    }
    if (actionIndex == 0x5d) {
        TextAPI::setMACRO0(4, 0x70000000, 0x5d);
    }
    if (actionIndex == 0xcc) {
        int r2 = 0;
        switch (status::BaseAction::callMonster_[0]) {
        case 0:
            r2 = 1;
            break;
        case 1:
            r2 = 2;
            break;
        case 2:
            r2 = 5;
            break;
        case 3:
            r2 = 3;
            break;
        case 4:
            r2 = 4;
            break;
        case 5:
            r2 = 6;
            break;
        }
        TextAPI::setMACRO0(0x83, 0x90000000, r2);
    }
    if (actionIndex >= 0x1b9 && actionIndex <= 0x1d3) {
        TextAPI::setMACRO0(0x11, 0x70000000, status::UseAction::getWordDBIndex(0x42));
    }
    if (actionIndex == 0x1ad) {
        status::g_Party.setBattleMode();
        data_020a3144 = status::g_Party.getPlayerStatus(dssrand::rand(status::g_Party.getCarriageOutAliveCount()))->haveStatusInfo_.haveStatus_.playerIndex_;
        TextAPI::setMACRO2(0x12, 0x50000000, data_020a3144);
    }
}

THUMB void status::UseActionMacro::setResultMacro(status::CharacterStatus* actor, status::CharacterStatus* target, int actionIndex)
{
    int damage = 0;
    if (target) {
        damage = target->haveStatusInfo_.effectValue_;
    }
    TextAPI::setMACRO0(0x12, 0x50000000, target->haveStatusInfo_.haveStatus_.playerIndex_);
    switch (status::UseAction::getDamageType(actionIndex)) {
    case status::UseAction::DamageTypeRecovery:
        TextAPI::setMACRO0(0x4d, 0xf0000000, damage);
        break;
    case status::UseAction::DamageTypeAddMp:
    case status::UseAction::DamageTypeSubMp:
        TextAPI::setMACRO0(0x51, 0xf0000000, damage);
        break;
    case status::UseAction::DamageTypeDefenceChange:
        TextAPI::setMACRO0(0x52, 0xf0000000, damage);
        break;
    }
    if (actor->haveStatusInfo_.unkfunc_dqv_02010514()) {
        if (actionIndex == 0x47 && actor && actor->characterType_ == 0) {
            TextAPI::setMACRO0(0xa, 0x40000000, actor->haveStatusInfo_.haveEquipment_.getEquipItem(0, 0));
        }
        if (actionIndex == 0x69 && target) {
            TextAPI::setMACRO0(0xd, 0x60000000, g_monster.getMonsterCallIndex());
        }
        if (actionIndex == 0xea && target) {
            TextAPI::setMACRO0(0xd, 0x60000000, target->characterIndex_);
        }
        if (actor->haveStatusInfo_.isWeaponAddDamage()) {
            actor->haveStatusInfo_.setWeaponAddDamage(0);
            TextAPI::setMACRO0(0xa, 0x40000000, actor->haveStatusInfo_.haveEquipment_.getEquipItem(0, 0));
        }
        if (actionIndex == 0xfe) {
            TextAPI::setMACRO0(0x2, 0x50000000, ((status::MonsterStatus*)target)->mosyasIndex_);
        }
        if ((unsigned int)(actionIndex - 0x29) <= 3) {
            TextAPI::setMACRO0(0x52, 0xf0000000, damage);
        }
        if (actionIndex == 0xf6 || actionIndex == 0x143) {
            TextAPI::setMACRO0(0x17, 0xe0000000, 0x11c);
            TextAPI::setMACRO0(0x52, 0xf0000000, damage);
        }
        if (actionIndex == 0xf7 || actionIndex == 0x145) {
            TextAPI::setMACRO0(0x17, 0xe0000000, 0xd9);
            TextAPI::setMACRO0(0x52, 0xf0000000, damage);
        }
        if (actionIndex == 0xf8 || actionIndex == 0x146) {
            TextAPI::setMACRO0(0x17, 0xe0000000, 0xda);
            TextAPI::setMACRO0(0x52, 0xf0000000, damage);
        }
        if (actionIndex == 0xf9 || actionIndex == 0x144) {
            TextAPI::setMACRO0(0x17, 0xe0000000, 0x11e);
            TextAPI::setMACRO0(0x52, 0xf0000000, damage);
        }
        if (actionIndex == 0xfa || actionIndex == 0x147) {
            TextAPI::setMACRO0(0x17, 0xe0000000, 0x3dd);
            TextAPI::setMACRO0(0x4d, 0xf0000000, damage);
        }
        if (actionIndex == 0xfb || actionIndex == 0x148) {
            TextAPI::setMACRO0(0x17, 0xe0000000, 0x3de);
            TextAPI::setMACRO0(0x51, 0xf0000000, damage);
        }
        if (actionIndex == 0x8a && g_GlobalDQ4.isPartId(0x4) == 1) {
            TextAPI::setMACRO0(0x3d, 0xf0000000, TownFurnitureManager::getSingleton()->searchFloorItem());
        }
        if (actionIndex == 0x88 || actionIndex == 0x176) {
            TextAPI::setMACRO0(0x82, 0xc0000000, data_0209d6cc.mapNo_);
        }
        if (actionIndex == 0x1b9) {
            TextAPI::setMACRO0(0xd, 0x60000000, status::BaseAction::callMonster_[0]);
        }
        if (actionIndex == 0x1d1) {
            TextAPI::setMACRO0(0xd, 0x60000000, status::BaseAction::callMonster_[0]);
        }
        if (actionIndex == 0x1c2) {
            TextAPI::setMACRO2(0x2b, 0xf0000000, target->haveStatusInfo_.effectValue_);
        }
        if (actionIndex == 0x10c) {
            TextAPI::setMACRO0(0xd, 0x60000000, status::BaseAction::callMonster_[0]);
        }
        if (actionIndex == 0x1c3) {
            TextAPI::setMACRO0(0xd, 0x60000000, status::BaseAction::callMonster_[0]);
        }
        if (actionIndex == 0x19e) {
            int r6 = status::BaseActionStatus::work_;
            TextAPI::setMACRO0(0xa, 0x40000000, r6);
            TextAPI::setMACRO0(0x52, 0xf0000000, status::UseItem::getSellPrice(r6));
        }
        if (actionIndex == 0x1ad) {
            TextAPI::setMACRO2(0x12, 0x50000000, data_020a3144);
        }
        if (actionIndex == 0x1eb) {
            TextAPI::setMACRO0(0x80, 0x50000000, target->haveStatusInfo_.haveStatus_.playerIndex_);
        }
        if (target->haveStatusInfo_.unkfunc_dqv_0200ff08()) {
            target->haveStatusInfo_.unkfunc_dqv_0200fedc(0);
            TextAPI::setMACRO0(0x80, 0x50000000, target->haveStatusInfo_.haveStatus_.playerIndex_);
        }
    }
}

THUMB void status::UseActionMacro::setAddMacro(status::CharacterStatus* actor, status::CharacterStatus* target, int actionIndex)
{
    if (actionIndex == 0x47 && actor->haveStatusInfo_.haveEquipment_.isEquipItem(0x1d)) {
        TextAPI::setMACRO0(0x51, 0xf0000000, actor->haveStatusInfo_.effectValue_);
    }
    if (target) {
        if (target->haveStatusInfo_.isAddEffectMahotora()) {
            TextAPI::setMACRO0(0x51, 0xf0000000, target->haveStatusInfo_.unk_dqv_90);
        }
        if (target->haveStatusInfo_.isAddMahotoraExecute()) {
            TextAPI::setMACRO0(0x51, 0xf0000000, target->haveStatusInfo_.unk_dqv_90);
        }
    }
    if (actionIndex == 0x1ad) {
        TextAPI::setMACRO2(0x12, 0x50000000, data_020a3144);
    }
}

THUMB void status::UseActionMacro::setStatusChangeMacro(status::CharacterStatus* actor)
{
    status::StatusChange* statusChange = &actor->haveStatusInfo_.statusChange_;
    int actionIndex = statusChange->getActionIndex((status::StatusChange::Status)statusChange->isRelease());
    TextAPI::setMACRO0(0x19, 0x70000000, actionIndex);
    if (actionIndex == 0x25) {
        TextAPI::setMACRO0(0x19, 0x70000000, 0x25);
    }
    if (actionIndex == 0x1d) {
        TextAPI::setMACRO0(0x19, 0x70000000, 0x1d);
    }
    if (actionIndex == 0xe4) {
        TextAPI::setMACRO0(0x19, 0x70000000, 0x1d);
    }
    if (actionIndex == 0xef) {
        TextAPI::setMACRO0(0x19, 0x70000000, 0x25);
    }
    if (actionIndex == 0x1d3) {
        TextAPI::setMACRO0(0x19, 0x70000000, 0x1f);
    }
}

DqvUseActionData data_020a3138;
int data_020a3144;
