// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenu_ITEM/TownMenu_ITEM_USE.cpp, changed to DQV's
// DQV: four members a page (the target and its page kept in the player
// control); main's functions use the item (useSackItem from the bag,
// usePartyMemberItem from a member); a script may take the item over
// (data_020ef2f0); the target's states 3 and 4 are put back after the use;
// healing messages wait for a key and show one by one (openHealMessage).
#pragma ipa file
#include "ov016/TownMenu_ITEM/TownMenu_ITEM_USE.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectChara.hpp"
#include "ov016/TownMenu_ROOT/TownMenu_ROOT.hpp"
#include "ov016/TownMenuItemSelectItem/TownMenuItemSelectItem.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov005/fld/DqvFieldPlayerManager.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/window/MenuControl.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020ef330.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/StageStatus.hpp"
#include "main/status/UseActionMacro.hpp"
#include "main/text/TextAPI.hpp"
#include "ov016/MenuTemplate/MenuTemplate_town.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberItem(int member, int slot);     // DQV: the member's item
extern "C" int isPartyMemberType(int member, int);  // DQV: the member's state (2: not with the party)
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int isPartyMemberInState(int member, int);  // DQV: the member's state (1: DQIV's isDeath)
extern "C" void setPartyMemberState(int member, int state);   // DQV: gives the member the state back
extern "C" void curePartyMemberState(int member, int state);   // DQV: takes the state from the member
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status
extern "C" int getSackItemCount();                 // DQV: DQIV's FukuroItemInfo::getItemMaxCount
extern "C" int getSackItem(int index, int page);      // DQV: the bag's item
extern "C" int usePartyMemberItem(status::UseActionParam* param, int member, int slot, int target);   // DQV: uses a member's item
extern "C" int useSackItem(status::UseActionParam* param, int index, int target); // DQV: uses the bag's item

THUMB void TownMenu_ITEM_USE::menuSetup()
{
    setPartyMode(1);
    itemIndex_ = TownMenuPlayerControl::getSingleton()->getActiveItemIndexToAll();
    setPartyMode(2);
    charaItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    navigator_.setupBase();
    navigator_.setup(2, 2, getPartyMemberCount(0));
    updateHP_ = 0;
    updateMP_ = 0;
    openMessage_ = 0;
    itemsGone_ = 0;
    fromBag_ = TownMenuPlayerControl::getSingleton()->activeFukuro_;
    for (int i = 0; i < 4; i++) {
        resultMes_[i] = 0;
    }
    initActiveChara();
    if (fromBag_ == 1) {
        short item = TownMenuPlayerControl::getSingleton()->index_;
        itemID_ = getSackItem(item, TownMenuPlayerControl::getSingleton()->activeItemPage_);
    } else {
        itemID_ = getPartyMemberItem(activeChara_, itemIndex_);
    }
    int page = TownMenuPlayerControl::getSingleton()->targetPage_;
    int active = TownMenuPlayerControl::getSingleton()->targetMember_ - page * 4;
    charaItem_.active_ = dss::clamp<int>(0, active, 3);
    navigator_.setPageNo(page);
}

THUMB void TownMenu_ITEM_USE::menuExecute()
{
    setPartyMode(2);
    MenuTemplate_town::townMenuPageTargetChara(&charaItem_, navigator_.getCountInPage(), charaItem_.active_);
}

THUMB void TownMenu_ITEM_USE::menuDraw()
{
    setPartyMode(2);
    int messageOpen = g_TownMenuMessage.isOpen();
    drawItemUseTargetScreen(messageOpen, itemID_, navigator_.getPageNo());
    if (!messageOpen) {
        charaItem_.drawActive();
    }
}

THUMB void TownMenu_ITEM_USE::menuUpdate()
{
    setPartyMode(2);
    if (g_TownMenuMessage.isOpen()) {
        if (g_TownMenuMessage.isMessageWAITPROG() == 1) {
            g_TownMenuMessage.clearMessageWAITPROG();
            openHealMessage();
            return;
        }
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK || g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            close();
            if ((itemID_ == 0xa5 || itemID_ == 0x27) && isResult_ == 1) {
                gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
                cmn::GameManager::getSingleton()->resetParty();
                unkfunc_dqv_02034660();
                return;
            }
            if (itemsGone_ == 1) {
                gTownMenuItemSelectChara.fromMateriel_ = 0;
                gTownMenuItemSelectChara.open();
            } else {
                gTownMenuItemSelectItem.fromMateriel_ = 0;
                gTownMenuItemSelectItem.open();
            }
        }
        return;
    }
    navigator_.setup(2, 2, getPartyMemberCount(0));
    int result = MenuUpdate_Assist::menuSelect(charaItem_, navigator_);
    if (result != 0) {
        TownMenuPlayerControl::getSingleton()->setTargetMember(navigator_.getIndex(charaItem_.active_));
        TownMenuPlayerControl::getSingleton()->setTargetPage(navigator_.getPageNo());
        if (result == 3) {
            TownMenuPlayerControl::getSingleton()->targetMember_ = 0;
            TownMenuPlayerControl::getSingleton()->targetPage_ = 0;
            close();
            gTownMenuItemSelectItem.fromMateriel_ = 0;
            gTownMenuItemSelectItem.open();
        }
        if (result == 2) {
            itemUse();
        }
        redraw_ = 1;
    }
}

THUMB void TownMenu_ITEM_USE::initActiveChara()
{
    if (fromBag_ == 0) {
        setPartyMode(1);
        int chara = getPartyMemberIndex(TownMenuPlayerControl::getSingleton()->member_);
        setPartyMode(2);
        for (char i = 0; i < getPartyMemberCount(0); i++) {
            if (isPartyMemberType(i, 2) != 1 && chara == getPartyMemberIndex(i)) {
                activeChara_ = i;
                return;
            }
        }
    }
}

THUMB void TownMenu_ITEM_USE::itemUse()
{
    int target = navigator_.getIndex(charaItem_.active_);
    int count = 0;
    int useMes[4] = { -1 };
    for (int i = 0; i < 4; i++) {
        useMes[i] = -1;
    }
    int resultMes[4] = { -1 };
    for (int i = 0; i < 4; i++) {
        resultMes[i] = -1;
    }
    int state3 = isPartyMemberInState(target, 3);
    int state4 = isPartyMemberInState(target, 4);
    status::UseActionParam useActionParam;
    updateHP_ = getPartyMemberStatusInfo(target)->getHp();
    updateMP_ = getPartyMemberStatusInfo(target)->getMp();
    g_TownMenuMessage.openMessageForMENU();
    if (fromBag_ == 1) {
        int user = 0;
        while (isPartyMemberType(user, 2) == 1 || isPartyMemberInState(user, 1) == 1) {
            user++;
            if (user > getPartyMemberCount(0)) {
                close();
                gTownMenuItemSelectChara.fromMateriel_ = 0;
                gTownMenuItemSelectChara.open();
                return;
            }
        }
        if (itemID_ == 0xa8) {
            TextAPI::setMACRO0(1, 0x50000000, getPartyMemberIndex(target));
        } else {
            TextAPI::setMACRO0(1, 0x50000000, getPartyMemberIndex(user));
        }
        if (checkUseCharaAlive(target) == 0) {
            return;
        }
        isResult_ = useSackItem(&useActionParam, itemIndex_, target);
        TownMenuPlayerControl::getSingleton()->setFukuroActiveItemByChangeMax();
        if (getSackItemCount() == 0) {
            itemsGone_ = 1;
        }
    } else {
        TextAPI::setMACRO0(1, 0x50000000, getPartyMemberIndex(activeChara_));
        if (checkUseCharaAlive(target) == 0) {
            return;
        }
        isResult_ = usePartyMemberItem(&useActionParam, activeChara_, itemIndex_, target);
        TownMenuPlayerControl::getSingleton()->setPlayerActiveItemByChangeMax();
        setPartyMode(2);
        if (getPartyMemberItemCount(activeChara_) == 0) {
            itemsGone_ = 1;
        }
    }
    data_020ef2f0.unk_40.unk_10 = useActionParam.actorCharacterStatus_->haveStatusInfo_.haveStatus_.playerIndex_;
    cmn::PartyTalk::getSingleton()->unkfunc_dqv_02016f4c(itemID_);
    if (data_020ef2f0.unkfunc_dqv_0203f170(itemID_) == 1) {
        data_020ef2f0.unk_2c = 1;
        close();
        gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
        if (g_GlobalDQ4.isPartId(4)) {
            TownPlayerManager::getSingleton()->setLock(1);
        } else if (g_GlobalDQ4.isPartId(6)) {
            unkfunc_dqv_ov005_02130e54();
            cmn::PlayerManager::setLock(1);
        }
        return;
    }
    setUseMessages(&useActionParam, useMes, resultMes, itemID_);
    short nowHP = getPartyMemberStatusInfo(target)->getHp();
    short nowMP = getPartyMemberStatusInfo(target)->getMp();
    getPartyMemberStatusInfo(target)->setHp(updateHP_);
    getPartyMemberStatusInfo(target)->setMp(updateMP_);
    updateHP_ = nowHP;
    updateMP_ = nowMP;
    if (state3 == 1) {
        setPartyMemberState(target, 3);
    }
    if (state4 == 1) {
        setPartyMemberState(target, 4);
    }
    status::UseActionMacro::setExecMacro(useActionParam.actorCharacterStatus_, useActionParam.targetCharacterStatus_[0], useActionParam.actionIndex_);
    status::UseActionMacro::setResultMacro(useActionParam.actorCharacterStatus_, useActionParam.targetCharacterStatus_[0], useActionParam.actionIndex_);
    getPartyMemberStatusInfo(target);                      // DQV: called, the result unused
    TextAPI::setMACRO0(10, 0x40000000, itemID_);
    openMessage_ = 1;
    if (itemID_ == 0xb9 && isResult_ == 1) {
        g_TownMenuMessage.addMessage(useMes[0]);
        resultMes[0] = useMes[0] + 1;
    } else {
        MenuAPI::addMessageSerial(useMes[0]);
    }
    if (resultMes[0] != -1 && useHealItem() == 1) {
        g_TownMenuMessage.addMessageWAITKEY();
    }
    while (resultMes[count] != -1) {
        if (count > 4) {
            break;
        }
        if (useHealItem() == 0) {
            g_TownMenuMessage.addMessage(resultMes[count]);
        } else {
            resultMes_[count] = resultMes[count];
        }
        count++;
    }
    if ((itemID_ == 0xa5 || itemID_ == 0x27) && isResult_ == 1) {
        int itemCount;
        if (fromBag_ == 1) {
            itemCount = getSackItemCount();
        } else {
            itemCount = getPartyMemberItemCount(activeChara_);
        }
        if (itemCount == 0) {
            window::MenuControl::menu_ = 3;
        } else {
            window::MenuControl::menu_ = 2;
        }
        data_020ef2f0.unk_18 = 4;
        TownMenuPlayerControl::getSingleton()->initializeLock_ = 1;
    }
}

THUMB int TownMenu_ITEM_USE::checkUseCharaAlive(int target)
{
    if ((itemID_ == 0xa1 || itemID_ == 0xa8 || itemID_ == 0xa9 || itemID_ == 0xb9) && isPartyMemberInState(target, 1) == 1) {
        TextAPI::setMACRO0(10, 0x40000000, itemID_);
        TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(target));
        if (itemID_ == 0xa8) {
            TextAPI::setMACRO0(1, 0x50000000, getPartyMemberIndex(target));
            g_TownMenuMessage.addMessage(0xc40dc);
        } else {
            g_TownMenuMessage.addMessage(0xc41ed, 0xc41ee);
        }
        return 0;
    }
    return 1;
}

THUMB int TownMenu_ITEM_USE::useHealItem()
{
    if (itemID_ == 0x27 || itemID_ == 0xa1 || itemID_ == 0xa8 || itemID_ == 0xa9 || itemID_ == 0xa5 || itemID_ == 0xa2 || itemID_ == 0x27 || itemID_ == 0xb9) {
        return 1;
    }
    return 0;
}

THUMB void TownMenu_ITEM_USE::openHealMessage()
{
    int target = navigator_.getIndex(charaItem_.active_);
    if (resultMes_[0] != 0) {
        g_TownMenuMessage.restartMessage();
    }
    for (int count = 0; resultMes_[count] != 0; count++) {
        TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(target));
        TextAPI::setMACRO0(0x51, 0xf0000000, getPartyMemberStatusInfo(target)->effectValue_);
        g_TownMenuMessage.addMessage(resultMes_[count]);
    }
    if (isResult_ == 1) {
        SoundManager::playSe(0x1f5, 0);
    }
    getPartyMemberStatusInfo(target)->setHp(updateHP_);
    getPartyMemberStatusInfo(target)->setMp(updateMP_);
    if (itemID_ == 0xa2) {
        curePartyMemberState(target, 3);
        curePartyMemberState(target, 4);
    }
    openMessage_ = 0;
    redraw_ = 1;
}

THUMB void TownMenu_ITEM_USE::setUseMessages(status::UseActionParam* param, int* execMessage, int* resultMessage, int item)
{
    int count = 0;
    status::UseActionMessage* message = &param->message_[0];
    for (int j = 0; message->execMessage_[j] != 0; j++) {
        *execMessage++ = message->execMessage_[j];
        count++;
    }
    if (item != 0xc0 || (item == 0xc0 && g_Stage.isRulaDisable() == 1)) {
        for (count = 0; message->resultMessage_[count] != 0; count++) {
            resultMessage[count] = message->resultMessage_[count];
            if (item == 0xa9 && param->result_ == 1) {
                resultMessage[count] = 0xc4256;
            }
        }
        for (int j = 0; message->addMessage_[j] != 0; j++) {
            resultMessage[count] = message->addMessage_[j];
            count++;
        }
    }
}
