// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/furniture/TownFurnitureManager.cpp, changed to DQV's
// DQV reads the map's objects from dq5ds_furniture_data.dat (the map's records follow each
// other from g_Stage.unk_dqv_a8) and their settings from dq5ds_furniture_param.dat; types 1-3
// are slot machines, 4 a menu, 0x12-0x13 the mirror, whose messages depend on the leader.
#pragma ipa file
#include "ov000/town/TownFurniture.hpp"
#include "ov000/town/TownFurnitureControl.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/TownWindowSystem.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/Random.hpp"
#include "main/fld/FldStage.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/menu/MaterielMenu_SlotEnter.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StageStatus.hpp"
#include "main/window/ShopMenuControl.hpp"
#include "ov000/town/riseup/TownRiseup.hpp"

static dss::Fix32Vector3 boxTestRotate;
static dss::Fix32Vector3 boxTestScale(0.96f, 0.96f, 0.96f);
static GXBoxTestParam boxTestParam;
static dss::Fix32 boxTestRate(FX32_ONE);

THUMB TownFurnitureManager::TownFurnitureManager()
{
}

THUMB TownFurnitureManager::~TownFurnitureManager()
{
}

THUMB TownFurnitureManager* TownFurnitureManager::getSingleton()
{
    static TownFurnitureManager m_singleton;
    return &m_singleton;
}

THUMB void TownFurnitureManager::initialize()
{
    first_ = g_Stage.unk_dqv_a8;
    if (g_Stage.unk_dqv_a8 >= 0) {
        size_ = FurnitureData::get(first_)->ListSize;
    } else {
        size_ = 0;
    }
    returnFurnitureEncount();
    for (int i = 0; i < size_; i++) {
        if (data_020d4478.getFurnFlag(FurnitureData::get(first_ + i)->flagIndex) && FurnitureData::get(first_ + i)->type == 0x44) {
            TownStageManager::getSingleton()->setObjectDraw(FurnitureData::get(first_ + i)->uid, 3, 1);
        }
        if (data_020d4478.getDoorOpenFlag(FurnitureData::get(first_ + i)->openIndex)) {
            TownStageManager::getSingleton()->eraseObject(FurnitureData::get(first_ + i)->uid, 1);
        }
        if (data_020d4478.getFurnBreakFlag(FurnitureData::get(first_ + i)->furnIndex)) {
            TownStageManager::getSingleton()->eraseObject(FurnitureData::get(first_ + i)->uid, 1);
        }
    }
    object_ = NULL;
    TownFurnitureControlManager::getSingleton()->initialize();
    boxTestParam.x = 0;
    boxTestParam.y = 0;
    boxTestParam.z = 0;
    boxTestParam.width = FX32_ONE;
    boxTestParam.height = FX32_ONE;
    boxTestParam.depth = FX32_ONE;
    force_ = 0;
    prevCheck_ = 0;
    phase_ = 0;
    remiIndex_ = -1;
}

THUMB void TownFurnitureManager::terminate()
{
    object_ = NULL;
    TownFurnitureControlManager::getSingleton()->terminate();
}

THUMB void TownFurnitureManager::execute()
{
    TownFurnitureControlManager::getSingleton()->execute();
    if (object_ != NULL) {
        object_->execute();
        if (object_->isFinish()) {
            object_ = NULL;
            TownPlayerManager::getSingleton()->setLock(0);
        }
    }
    if (remiIndex_ >= 0) {
        if (TownRiseupManager::getSingleton()->isFinish(remiIndex_)) {
            TownPlayerManager::getSingleton()->setLock(0);
            remiIndex_ = -1;
        }
    }
}

THUMB bool TownFurnitureManager::isProcess()
{
    return object_ != NULL;
}

THUMB int TownFurnitureManager::getFurnitureIndex(int uid)
{
    int index = -1;
    for (int i = 0; i < size_; i++) {
        if (uid == FurnitureData::get(first_ + i)->uid) {
            index = first_ + i;
            break;
        }
    }
    return index;
}

THUMB void TownFurnitureManager::draw()
{
    switch (phase_) {
    case 0:
        break;
    case 1:
        setTwinklePoint();
        phase_ = 2;
        break;
    case 2:
        setTwinklePoint();
        phase_ = 3;
        break;
    case 3:
        drawTwinklePoint();
        phase_ = 0;
        break;
    }
}

THUMB void TownFurnitureManager::returnFurnitureEncount()
{
    if (data_020d4678.encountMapUid_ != 0 && status::g_BattleResult.playerVictory_ == 1) {
        data_020d4478.setFurnFlag(FurnitureData::get(getFurnitureIndex(data_020d4678.encountMapUid_))->flagIndex);
    }
    data_020d4678.encountMapUid_ = 0;
}

THUMB void TownFurnitureManager::openDoor(int uid)
{
    int index = getFurnitureIndex(uid);
    if (index >= 0) {
        data_020d4478.setDoorOpenFlag(FurnitureData::get(index)->openIndex);
    }
}

THUMB void TownFurnitureManager::closeDoor(int uid)
{
    int index = getFurnitureIndex(uid);
    if (index >= 0) {
        data_020d4478.removeDoorOpenFlag(FurnitureData::get(index)->openIndex);
    }
}

THUMB bool TownFurnitureManager::isOpenDoor(int uid)
{
    int index = getFurnitureIndex(uid);
    if (index < 0) {
        return false;
    }
    return data_020d4478.getDoorOpenFlag(FurnitureData::get(index)->openIndex);
}

THUMB void TownFurnitureManager::setFurnFlag(int uid, int flag)
{
    int index = getFurnitureIndex(uid);
    if (index >= 0) {
        if (flag) {
            data_020d4478.setFurnFlag(FurnitureData::get(index)->flagIndex);
        } else {
            data_020d4478.removeFurnFlag(FurnitureData::get(index)->flagIndex);
        }
    }
}

THUMB bool TownFurnitureManager::checkObject(int uid, int rev, int search, int floor)
{
    bool nothing = false;
    param::CommonParam* pCommon;
    int index = getFurnitureIndex(uid);
    if (index < 0) {
        return false;
    }
    FurnitureRecord* list = FurnitureData::get(index);
    force_ = 0;
    switch (list->type) {
    case 0x22:
    case 0x45:
    case 0x46:
    case 0x47:
    case 0x49:
        if (list->message == 0 && list->item == 0 && list->gold == 0 && !(char)(list->byte_1 & 1)) {
            return false;
        }
        break;
    }
    if (rev && checkRevMessage(index)) {
        return true;
    }
    if (list->type == 0) {
        if (list->message == 0 && list->item == 0 && list->gold == 0) {
            return false;
        }
        pCommon = FurnitureParamData::get(0);
    } else {
        pCommon = FurnitureParamData::get(list->type);
    }
    if (list->type == 1 || list->type == 2 || list->type == 3) {
        bootSlot(list->uid);
        return true;
    }
    if (list->type == 4) {
        if (data_020d4718.unk_04 == 5) {
            TownWindowSystem::getSingleton()->openMessage(0xccd8b, 1);
        } else if (data_020d42ac.check(0xe)) {
            TownWindowSystem::getSingleton()->openMessage(0xccd89, 1);
        } else {
            data_020d9af0.menuType_ = 0x27;
            data_020d9af0.state_ = 7;
        }
        return true;
    }
    TownPlayerManager::getSingleton()->setLock(1);
    if (list->type == 0x12 || list->type == 0x13) {
        return mirrorTalk();
    }
    if ((char)(pCommon->byte_1 & 1) && !search) {
        data_020d4478.setFurnBreakFlag(list->furnIndex);
    }
    if (list->item != 0 || list->gold != 0 || list->encount != 0) {
        if (data_020d4478.getFurnFlag(list->flagIndex)) {
            nothing = true;
        }
    } else if (list->message == 0 && list->item == 0 && list->gold == 0 && list->encount == 0) {
        nothing = true;
    }
    if (nothing) {
        prevCheck_ = 0;
        if (floor == 1) {
            TownPlayerManager::getSingleton()->setLock(0);
            return false;
        }
        object_ = &nothingObject_;
        object_->setup(list->uid, pCommon->NothingMsg, pCommon, search);
        if (list->type == 0x44) {
            if (!data_020d4478.getFurnFlag(list->flagIndex)) {
                data_020d4478.setFurnFlag(list->flagIndex);
                object_->furniture_.flag_ &= ~TownFurnitureObject::CLOSE_ANIM_ENABLE;
            } else {
                object_->furniture_.flag_ &= ~(TownFurnitureObject::OPEN_ANIM_ENABLE | TownFurnitureObject::CLOSE_ANIM_ENABLE | TownFurnitureObject::CHECK_ANIM_FLAG);
            }
        }
    } else {
        if (list->message != 0) {
            prevCheck_ = 1;
            object_ = &msgObject_;
            object_->setup(list->uid, list->message, pCommon, search);
        } else if (list->item != 0) {
            prevCheck_ = 2;
            object_ = &itemObject_;
            object_->setup(list->uid, list->item, pCommon, search);
            data_020d4478.setFurnFlag(list->flagIndex);
        } else if (list->gold != 0) {
            prevCheck_ = 3;
            object_ = &goldObject_;
            object_->setup(list->uid, list->gold, pCommon, search);
            data_020d4478.setFurnFlag(list->flagIndex);
        } else if (list->encount != 0) {
            prevCheck_ = 4;
            object_ = &encountObject_;
            object_->setup(list->uid, list->encount, pCommon, search);
            object_->setupExtend(EncountSpecialData::get(EncountTableData::get(list->encount)->special)->monster);
        }
        if (list->type == 0x44) {
            object_->furniture_.flag_ &= ~TownFurnitureObject::CLOSE_ANIM_ENABLE;
        }
    }
    return true;
}

THUMB bool TownFurnitureManager::checkRevMessage(int index)
{
    param::CommonParam* pCommon = FurnitureParamData::get(FurnitureData::get(index)->type);
    if (pCommon->BackMsg != 0) {
        ui_MsgSndSet(0x30);
        TownWindowSystem::getSingleton()->openCommonMessage();
        unsigned int msg = pCommon->checkMsg;
        if (msg != 0) {
            TownWindowSystem::getSingleton()->addCommonMessage(msg);
        }
        TownWindowSystem::getSingleton()->serialCommonMessage(pCommon->BackMsg);
        return true;
    }
    return false;
}

THUMB int TownFurnitureManager::checkCoffer(int uid)
{
    int index = getFurnitureIndex(uid);
    if (index < 0) {
        return 0;
    }
    if (data_020d4478.getFurnFlag(FurnitureData::get(index)->flagIndex)) {
        return 1;
    }
    if (FurnitureData::get(index)->item != 0) {
        return 3;
    }
    if (FurnitureData::get(index)->gold != 0) {
        return 4;
    }
    if (FurnitureData::get(index)->encount != 0) {
        return 5;
    }
    return 2;
}

THUMB int TownFurnitureManager::getCofferType(int uid)
{
    int index = getFurnitureIndex(uid);
    if (index < 0) {
        return 0;
    }
    return FurnitureData::get(index)->type;
}

THUMB int TownFurnitureManager::searchFloorItem()
{
    int count = 0;
    for (int i = 0; i < size_; i++) {
        if (FurnitureData::get(i + first_)->item == 0 && FurnitureData::get(i + first_)->gold == 0 && FurnitureData::get(i + first_)->encount == 0) {
            continue;
        }
        if (data_020d4478.getFurnFlag(FurnitureData::get(i + first_)->flagIndex)) {
            continue;
        }
        if (FurnitureData::get(i + first_)->uid < 30000) {
            count++;
        }
    }
    return count;
}

THUMB void TownFurnitureManager::setTwinklePoint()
{
    for (int i = 0; i < floorItem_; i++) {
        if (fldBoxTest((VecFx32*)&twinkle[i].position, (VecFx32*)&boxTestRotate, (VecFx32*)&boxTestScale, (VecFx32*)&boxTestParam, &boxTestRate)) {
            twinkle[i].enable = 1;
        }
    }
}

THUMB void TownFurnitureManager::drawTwinklePoint()
{
    int count = 0;
    for (int i = 0; i < floorItem_; i++) {
        if (twinkle[i].enable) {
            remiIndex_ = TownRiseupManager::getSingleton()->setupSpriteNear(twinkleEffect, twinkle[i].position, 1, count * 32);
            count++;
        }
    }
    if (remiIndex_ < 0) {
        TownPlayerManager::getSingleton()->setLock(0);
    }
}

THUMB bool TownFurnitureManager::unkfunc_dqv_02147770()
{
    return object_ != NULL;
}

THUMB void TownFurnitureManager::bootSlot(int uid)
{
    int index = getFurnitureIndex(uid);
    data_020d9af0.menuType_ = 0x1b;
    data_020d9af0.state_ = 7;
    gMaterielMenu_SlotEnter.setSlotType((char)((FurnitureData::get(index)->byte_1 & 0x1e) >> 1));
}

THUMB bool TownFurnitureManager::mirrorTalk()
{
    unsigned int msg[32];
    int counter = 0;
    for (unsigned int i = 0; i < MirrorMessageData::s_table.count_; i++) {
        switch (data_020d4718.unk_04) {
        case 1:
            if (!(char)(MirrorMessageData::get(i)->byte_5 & 1)) {
                continue;
            }
            break;
        case 2:
            if (!(char)((MirrorMessageData::get(i)->byte_5 & 2) >> 1)) {
                continue;
            }
            break;
        case 3:
            if (!(char)((MirrorMessageData::get(i)->byte_5 & 4) >> 2)) {
                continue;
            }
            break;
        }
        switch (getLeaderIndex()) {
        case 0:
            if (MirrorMessageData::get(i)->leader != 0) {
                continue;
            }
            break;
        case 1:
            if (MirrorMessageData::get(i)->leader != 1) {
                continue;
            }
            break;
        case 2:
            if (MirrorMessageData::get(i)->leader != 2) {
                continue;
            }
            break;
        case 3:
            if (MirrorMessageData::get(i)->leader != 3) {
                continue;
            }
            break;
        case 4:
            if (MirrorMessageData::get(i)->leader != 4) {
                continue;
            }
            break;
        case 6:
            if (MirrorMessageData::get(i)->leader != 6) {
                continue;
            }
            break;
        case 7:
            if (MirrorMessageData::get(i)->leader != 7) {
                continue;
            }
            break;
        case 8:
            if (MirrorMessageData::get(i)->leader != 8) {
                continue;
            }
            break;
        case 9:
            if (MirrorMessageData::get(i)->leader != 9) {
                continue;
            }
            break;
        case 13:
            if (MirrorMessageData::get(i)->leader != 13) {
                continue;
            }
            break;
        case 14:
            if (MirrorMessageData::get(i)->leader != 14) {
                continue;
            }
            break;
        case 16:
        case 17:
            if (MirrorMessageData::get(i)->leader != 16) {
                continue;
            }
            break;
        default:
            if (MirrorMessageData::get(i)->leader != 0x58) {
                continue;
            }
            break;
        }
        msg[counter] = i;
        counter++;
    }
    if (counter == 0) {
        TownPlayerManager::getSingleton()->setLock(0);
        return false;
    }
    int pick = msg[dssrand::rand(counter)];
    object_ = &msgObject_;
    int sound[5];
    sound[0] = 0;
    sound[1] = (char)((MirrorMessageData::get(pick)->byte_5 & 0x60) >> 5);
    sound[2] = (char)(MirrorMessageData::get(pick)->byte_6 & 3);
    sound[3] = (char)((MirrorMessageData::get(pick)->byte_6 & 0xc) >> 2);
    sound[4] = 0;
    if (getLeaderIndex() == 16 || getLeaderIndex() == 17) {
        for (int i = 0; i < 5; i++) {
            if (sound[i] != 0) {
                if (data_020d4718.unk_04 == 1) {
                    sound[i] = 1;
                } else {
                    sound[i] = 2;
                }
            }
        }
    }
    int msgSound[5];
    for (int i = 0; i < 5; i++) {
        switch (sound[i]) {
        case 0:
            msgSound[i] = 0x30;
            break;
        case 1:
            msgSound[i] = 0x31;
            break;
        case 2:
            msgSound[i] = 0x32;
            break;
        case 3:
            msgSound[i] = 0x33;
            break;
        }
    }
    msgSound[(char)((MirrorMessageData::get(pick)->byte_5 & 0x18) >> 3) + 1] = 0x39;
    ui_MsgSndSet(msgSound);
    TownWindowSystem::getSingleton()->unkfunc_dqv_02148d94();
    TownWindowSystem::getSingleton()->addCommonMessage(FurnitureParamData::get(0x12)->checkMsg);
    TownWindowSystem::getSingleton()->serialCommonMessage(MirrorMessageData::get(pick)->message);
    return true;
}

THUMB int TownFurnitureManager::getLeaderIndex()
{
    status::g_Party.setNormalMode();
    for (int i = 0; i < status::g_Party.getCarriageOutCount(); i++) {
        if (!status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()) {
            return CharacterInitData::get(status::g_Party.getPlayerStatus(i)->getCharaIndex())->unk_52;
        }
    }
    return 0;
}
