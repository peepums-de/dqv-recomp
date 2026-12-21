// Dragon Quest V: using an item that needs no target from the town menu
// (overlay 19, DQV's own menu; the name is ours). The code is DQIV's
// TownMenuItemSelectCommand (useItemNoTarget, resultItem,
// setSpecialResultMessages, openUseItemMessage) and PlayerItemInfo's
// message copy, changed to DQV's: main's functions use the item, a script
// may take it over (data_020ef2f0), the jingles of items 0xC3 and 0xC6, the
// music changed by item 0xD3 comes back, a member may comment instead.
#pragma ipa file
#include "ov019/DqvItemUseMenu.hpp"
#include "ov019/DqvSpecialtyRequestMenu.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectChara.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemUseManager.hpp"
#include "ov016/TownMenu_ROOT/TownMenu_ROOT.hpp"
#include "ov016/TownMenuItemSelectItem/TownMenuItemSelectItem.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov005/fld/DqvFieldPlayerManager.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/NonBattleActionManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020ef330.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/StageStatus.hpp"
#include "main/text/TextAPI.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" void drawPartyStatusWindows();                // DQV: draws the menu screen
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartySortIndex(int chara);        // DQV: the member with the character
extern "C" int getPartyMemberItem(int member, int slot);     // DQV: the member's item
extern "C" int isPartyMemberType(int member, int);  // DQV: the member's state
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int isPartyMemberInState(int member, int);  // DQV: the member's state (1: DQIV's isDeath)
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status
extern "C" int getSackItemCount();                 // DQV: DQIV's FukuroItemInfo::getItemMaxCount
extern "C" int getSackItem(int index, int page);      // DQV: the bag's item
extern "C" int usePartyMemberItem(status::UseActionParam* param, int member, int slot, int target);   // DQV: uses a member's item
extern "C" int useSackItem(status::UseActionParam* param, int index, int target); // DQV: uses the bag's item

THUMB void DqvItemUseMenu::menuSetup()
{
    setPartyMode(1);
    if (TownMenuPlayerControl::getSingleton()->activeFukuro_ == 1) {
        char page = TownMenuPlayerControl::getSingleton()->activeItemPage_;
        itemID_ = getSackItem(TownMenuPlayerControl::getSingleton()->index_, page);
    } else {
        int chara = TownMenuPlayerControl::getSingleton()->member_;
        itemID_ = getPartyMemberItem(chara, TownMenuPlayerControl::getSingleton()->getActiveItemIndexToAll());
    }
    isResult_ = 0;
    jinglePlayed_ = 0;
    openMessage_ = 0;
    updataMP_ = -1;
    useItemPlayer_ = 0;
    frame_ = -1;
    bgm_ = SoundManager::bgmIndex_;
    subBgm_ = SoundManager::subBgmIndex_;
    if (subBgm_ != 0x66) {
        subBgm_ = 0;
    }
    for (int i = 0; i < 4; i++) {
        updataHP_[i] = -1;
    }
    for (int i = 0; i < 8; i++) {
        resultMes_[i] = -1;
    }
    useItemNoTarget();
}

THUMB void DqvItemUseMenu::menuDraw()
{
    setPartyMode(1);
    drawPartyStatusWindows();
}

THUMB void DqvItemUseMenu::menuUpdate()
{
    setPartyMode(1);
    if (frame_ > -1) {
        if (frame_ > 15) {
            close();
            gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
        }
        frame_++;
        return;
    }
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK || g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            if (isResult_ == 1 && openMessage_ == 1) {
                g_TownMenuMessage.restartMessage();
                if (itemID_ == 0xa6) {
                    SoundManager::playSe(0x1f5, 0);
                    TextAPI::setMACRO0(1, 0x50000000, useItemPlayer_);
                    g_TownMenuMessage.addMessage(0xc40f8);
                    g_TownMenuMessage.setMessageLastCursor(false);
                    setPartyMode(2);
                    for (int i = 0; i < getPartyMemberCount(2); i++) {
                        getPartyMemberStatusInfo(i)->setHp(updataHP_[i]);
                    }
                    setPartyMode(1);
                }
                if (itemID_ == 0xa8) {
                    SoundManager::playSe(0x1f5, 0);
                    int chara = TownMenuPlayerControl::getSingleton()->member_;
                    TextAPI::setMACRO0(1, 0x50000000, getPartyMemberIndex(chara));
                    TextAPI::setMACRO0(0x51, 0xf0000000, getPartyMemberStatusInfo(chara)->effectValue_);
                    g_TownMenuMessage.addMessage(0xc4100);
                    if (resultMes_[2] != -1) {
                        g_TownMenuMessage.addMessage(resultMes_[2]);
                    }
                    getPartyMemberStatusInfo(chara)->setMp(updataMP_);
                }
                redraw_ = 1;
                openMessage_ = 0;
                return;
            }
            g_TownMenuMessage.close();
            if (itemID_ == 0xc3 && jinglePlayed_ == 0) {
                data_020c3d30.unkfunc_dqv_02030944(6, 0);
                jinglePlayed_ = 1;
                return;
            }
            if (itemID_ == 0xc6 && jinglePlayed_ == 0) {
                data_020c3d30.unkfunc_dqv_02030944(7, 0);
                jinglePlayed_ = 1;
                return;
            }
            resultItem();
        }
        return;
    }
    if (data_020c3d30.unk_20 == 1) {
        data_020c3d30.unkfunc_dqv_02030a84();
        return;
    }
    if (jinglePlayed_ == 1) {
        int count = 0;
        g_TownMenuMessage.openMessageForMENU();
        while (resultMes_[count] != -1) {
            if (count > 4) {
                break;
            }
            g_TownMenuMessage.addMessage(resultMes_[count]);
            count++;
        }
        if (count == 0) {
            close();
            gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
        }
    }
}

THUMB void DqvItemUseMenu::useItemNoTarget()
{
    int activeChara = TownMenuPlayerControl::getSingleton()->member_;
    int itemIndex = TownMenuPlayerControl::getSingleton()->getActiveItemIndexToAll();
    int mesCount = 0;
    int useMes[4] = { -1 };
    for (int i = 0; i < 4; i++) {
        useMes[i] = -1;
    }
    int resultMes[4] = { -1 };
    for (int i = 0; i < 4; i++) {
        resultMes[i] = -1;
    }
    short nowHP[4] = { -1 };
    for (int i = 0; i < 4; i++) {
        nowHP[i] = -1;
    }
    status::UseActionParam useActionParam;
    int fukuro = TownMenuPlayerControl::getSingleton()->activeFukuro_;
    setPartyMode(2);
    for (int i = 0; i < getPartyMemberCount(2); i++) {
        updataHP_[i] = getPartyMemberStatusInfo(i)->getHp();
    }
    setPartyMode(1);
    if (fukuro == 1) {
        int count = 0;
        int maxCharaCount = getPartyMemberCount(0);
        while (isPartyMemberInState(count, 1) == 1) {
            count++;
            if (count > maxCharaCount) {
                count = 0;
            }
        }
        useItemPlayer_ = getPartyMemberIndex(count);
        isResult_ = useSackItem(&useActionParam, itemIndex, -1);
        TownMenuPlayerControl::getSingleton()->setFukuroActiveItemByChangeMax();
    } else {
        updataMP_ = getPartyMemberStatusInfo(activeChara)->getMp();
        useItemPlayer_ = getPartyMemberIndex(activeChara);
        isResult_ = usePartyMemberItem(&useActionParam, activeChara, itemIndex, -1);
        TownMenuPlayerControl::getSingleton()->setPlayerActiveItemByChangeMax();
    }
    data_020ef2f0.unk_40.unk_10 = useActionParam.actorCharacterStatus_->haveStatusInfo_.haveStatus_.playerIndex_;
    cmn::PartyTalk::getSingleton()->unkfunc_dqv_02016f4c(itemID_);
    if (data_020ef2f0.unkfunc_dqv_0203f170(itemID_) == 1) {
        close();
        if (data_0209d6cc.mapType_ == 0x5d) {
            data_020ef2f0.unkfunc_dqv_0203f1a0();
            data_ov019_0218324c.wanted_ = itemID_;
            data_ov019_0218324c.open();
        } else {
            data_020ef2f0.unk_2c = 1;
            gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
            if (g_GlobalDQ4.isPartId(4)) {
                TownPlayerManager::getSingleton()->setLock(1);
            } else if (g_GlobalDQ4.isPartId(6)) {
                unkfunc_dqv_ov005_02130e54();
                cmn::PlayerManager::setLock(1);
            }
        }
        return;
    }
    setUseMessages(&useActionParam, useMes, resultMes);
    setPartyMode(2);
    for (int i = 0; i < getPartyMemberCount(2); i++) {
        if (isPartyMemberInState(i, 1) == 1) {
            nowHP[i] = 0;
        } else {
            nowHP[i] = getPartyMemberStatusInfo(i)->getHpMax();
        }
        getPartyMemberStatusInfo(i)->setHp(updataHP_[i]);
        updataHP_[i] = nowHP[i];
    }
    setPartyMode(1);
    if (fukuro == 0) {
        int nowMP = getPartyMemberStatusInfo(activeChara)->getMp();
        getPartyMemberStatusInfo(activeChara)->setMp(updataMP_);
        updataMP_ = nowMP;
    }
    if (itemID_ == 0xa6 || itemID_ == 0xa8) {
        openMessage_ = 1;
    }
    if (itemID_ == 0xc3 || itemID_ == 0xc6) {
        g_TownMenuMessage.openMessageForMENU();
        TextAPI::setMACRO0(1, 0x50000000, useItemPlayer_);
        TextAPI::setMACRO0(10, 0x40000000, itemID_);
        MenuAPI::addMessageSerial(useMes[0]);
        resultMes_[0] = 0xc424e;
        return;
    }
    if (itemID_ == 0xd3 && bgm_ != 0x14) {
        if (subBgm_ != 0) {
            SoundManager::stopSub(0);
        }
        SoundManager::play(0x14, 5);
    }
    if (itemID_ == 0xf7) {
        SoundManager::playSe(0x256, 0);
    }
    while (useMes[mesCount] != -1) {
        if (mesCount > 4) {
            break;
        }
        resultMes_[mesCount] = useMes[mesCount];
        mesCount++;
    }
    int resCount = 0;
    while (resultMes[resCount] != -1) {
        if (resCount > 4) {
            break;
        }
        resultMes_[mesCount] = resultMes[resCount];
        mesCount++;
        resCount++;
    }
    setSpecialResultMessages();
    openUseItemMessage();
}

THUMB void DqvItemUseMenu::openItemListOrCharaSelect()
{
    int count;
    if (TownMenuPlayerControl::getSingleton()->activeFukuro_ == 1) {
        count = getSackItemCount();
    } else {
        count = getPartyMemberItemCount(TownMenuPlayerControl::getSingleton()->member_);
    }
    close();
    if (count == 0) {
        gTownMenuItemSelectChara.fromMateriel_ = 0;
        gTownMenuItemSelectChara.open();
    } else {
        gTownMenuItemSelectItem.fromMateriel_ = 0;
        gTownMenuItemSelectItem.open();
    }
}

THUMB void DqvItemUseMenu::resultItem()
{
    jinglePlayed_ = 0;
    if (TownMenuItemUseManager::getSingleton()->getDefaultCloseMenuItem(itemID_)) {
        close();
        gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
        return;
    }
    switch (itemID_) {
    case 0x90:
    case 0xa4:
        close();
        gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
        if (resultMes_[1] != -1) {
            break;
        }
        if (isResult_ == 1) {
            g_cmnPartyInfo.unkfunc_dqv_020154f4(8);
            cmn::PartyTalk::getSingleton()->resetPartyTalk();
            return;
        }
        if (g_Stage.isRula()) {
            return;
        }
        g_cmnPartyInfo.unkfunc_dqv_020154f4(2);
        return;
    case 0xc0:
        close();
        gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
        if (g_Stage.isRulaDisable() == 1) {
            break;
        }
        if (g_Stage.isRula() == 1) {
            g_cmnPartyInfo.unkfunc_dqv_020154f4(9);
            cmn::PartyTalk::getSingleton()->resetPartyTalk();
            return;
        }
        g_cmnPartyInfo.unkfunc_dqv_020154f4(2);
        return;
    case 0xb4:
        if (isResult_ == 1) {
            close();
            gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
            g_cmnPartyInfo.unkfunc_dqv_020154f4(5);
            cmn::NonBattleActionManager::getSingleton()->setAction(cmn::ACTION_RANARUTA);
            cmn::PartyTalk::getSingleton()->resetPartyTalk();
            return;
        }
        openItemListOrCharaSelect();
        return;
    case 0xc2:
        if (isResult_ == 1) {
            close();
            gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
            DqvTownUnk02152b9c::getSingleton()->setMaskAroundPlayer();
            DqvTownUnk02152b9c::getSingleton()->setLastModelLight(1);
            TownPlayerManager::getSingleton()->partyDraw_.unk_dqv_2590 = 1;
            SoundManager::playSe(0x45b, 0);
            data_020d43ac.set(1);
            return;
        }
        openItemListOrCharaSelect();
        return;
    case 0xbe:
        if (isResult_ == 1) {
            close();
            gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
            g_cmnPartyInfo.unkfunc_dqv_020154f4(0xe);
            return;
        }
        openItemListOrCharaSelect();
        return;
    case 0xd3: {
        int stopped = 0;
        if (subBgm_ != 0) {
            SoundManager::stop(0xf);
            SoundManager::playSub(subBgm_, 0);
            stopped = 1;
        }
        if (bgm_ == 0) {
            SoundManager::stop(5);
            stopped = 1;
        } else if (bgm_ != 0x14) {
            SoundManager::play(bgm_, 5);
            frame_ = 0;
        } else {
            frame_ = 0;
        }
        if (stopped == 1) {
            close();
            gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
            return;
        }
        break;
    }
    default:
        openItemListOrCharaSelect();
        break;
    }
}

THUMB void DqvItemUseMenu::setSpecialResultMessages()
{
    if (itemID_ == 0xc0) {
        if (!g_Stage.isRula()) {
            return;
        }
        if (g_Stage.isRulaDisable() == 1) {
            return;
        }
        resultMes_[1] = -1;
    }
    if (itemID_ == 0x9a) {
        int chara = TownMenuPlayerControl::getSingleton()->member_;
        int user = getPartySortIndex(useItemPlayer_);
        if (TownMenuPlayerControl::getSingleton()->activeFukuro_ == 1) {
            chara = user;
        }
        if (getPartyMemberIndex(chara) != 1) {
            resultMes_[0] = 0xc40de;
            resultMes_[1] = 0xc424c;
        }
    }
    if (unkfunc_dqv_ov019_02170890() == 1) {
        resultMes_[1] = -1;
    }
    if (itemID_ == 0xd3 && isPartyMemberType(getPartySortIndex(useItemPlayer_), 1) == 1) {
        resultMes_[0] = 0x153b;
        resultMes_[1] = -1;
    }
}

THUMB void DqvItemUseMenu::setUseMessages(status::UseActionParam* param, int* execMessage, int* resultMessage)
{
    int count = 0;
    status::UseActionMessage* message = &param->message_[0];
    if (itemID_ == 0xbe || itemID_ == 0xbf) {
        *execMessage = message->resultMessage_[0];
        return;
    }
    for (; message->execMessage_[count] != 0; count++) {
        *execMessage++ = message->execMessage_[count];
    }
    if (itemID_ != 0xc0 || (itemID_ == 0xc0 && g_Stage.isRulaDisable() == 1)) {
        count = 0;
        int j = 0;
        for (; message->resultMessage_[count] != 0; count++) {
            resultMessage[count] = message->resultMessage_[count];
            if (itemID_ == 0xa9 && isResult_ == 1) {
                resultMessage[count] = 0xc4256;
            }
        }
        for (; message->addMessage_[j] != 0; j++) {
            resultMessage[count] = message->addMessage_[j];
            count++;
        }
    }
}

THUMB void DqvItemUseMenu::openUseItemMessage()
{
    if (itemID_ == 0xbf) {
        if (isResult_ == 1) {
            close();
            gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
            g_cmnPartyInfo.unkfunc_dqv_020154f4(0xf);
            return;
        }
        cmn::g_talkSound.setOrderMessage(cmn::TalkSoundManager::MESSAGESOUND_NONE);
        cmn::g_talkSound.setOrderMessage((cmn::TalkSoundManager::MESSAGESOUND)0x33);
        cmn::g_talkSound.setMessageSound(2, -1);
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(resultMes_[0]);
        if (g_GlobalDQ4.isPartId(6) == 1 && data_0209d6cc.getFieldType() == 0) {
            g_TownMenuMessage.addMessage(resultMes_[0] + 1);
        }
        return;
    }
    if (itemID_ == 0xc2 && !g_GlobalDQ4.isPartId(6) && DqvTownUnk02152b9c::getSingleton()->mask_.visible_ == 0 &&
        data_020d4718.unk_04 == 1 && data_0209d6cc.mapNo_ == 10 && !data_020d432c.check(0x51)) {
        isResult_ = 1;
        g_TownMenuMessage.openMessageForMENU();
        MenuAPI::addMessageSerial(0x4f4);
        cmn::PartyTalk::getSingleton()->setPreMessageNo(0x4f5);
        return;
    }
    int count = 1;
    int chara = TownMenuPlayerControl::getSingleton()->member_;
    int user = getPartySortIndex(useItemPlayer_);
    if (TownMenuPlayerControl::getSingleton()->activeFukuro_ == 1) {
        chara = user;
    }
    TextAPI::setMACRO0(1, 0x50000000, useItemPlayer_);
    TextAPI::setMACRO0(10, 0x40000000, itemID_);
    TextAPI::setMACRO0(0x82, 0xc0000000, data_0209d6cc.mapNo_);
    if (itemID_ == 0xa8) {
        TextAPI::setMACRO0(0x51, 0xf0000000, getPartyMemberStatusInfo(user)->effectValue_);
        TextAPI::setMACRO0(0x12, 0x50000000, useItemPlayer_);
    } else {
        TextAPI::setMACRO0(0x12, 0x50000000, useItemPlayer_);
        TextAPI::setMACRO0(0x51, 0xf0000000, getPartyMemberStatusInfo(chara)->effectValue_);
    }
    if (data_020ef2f0.unk_20[0] != 0 && (itemID_ == 0xa4 || itemID_ == 0x90 || itemID_ == 0xb4 || itemID_ == 0xc0) && isResult_ == 0) {
        for (int i = 0; i < 3; i++) {
            cmn::g_talkSound.setOrderMessage((cmn::TalkSoundManager::MESSAGESOUND)data_020ef2f0.unk_00[i]);
        }
        cmn::g_talkSound.setMessageSound(3, -1);
        g_TownMenuMessage.openMessageForTALK();
        for (int i = 0; i < 3; i++) {
            int message = data_020ef2f0.unk_20[i];
            if (message != 0) {
                g_TownMenuMessage.addMessage(message);
                cmn::PartyTalk::getSingleton()->setPreMessageNo(message);
            }
        }
        return;
    }
    g_TownMenuMessage.openMessageForMENU();
    if (resultMes_[0] == -1) {
        if (itemID_ == 0xbe) {
            if (isResult_ == 1) {
                close();
                gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
                g_cmnPartyInfo.unkfunc_dqv_020154f4(0xe);
            }
        } else {
            openItemListOrCharaSelect();
        }
    } else if ((itemID_ == 0xa6 || itemID_ == 0xa8) && isResult_ == 1) {
        g_TownMenuMessage.addMessage(resultMes_[0]);
        resultMes_[1] = -1;
    } else {
        MenuAPI::addMessageSerial(resultMes_[0]);
    }
    while (resultMes_[count] != -1) {
        if (count > 8) {
            break;
        }
        g_TownMenuMessage.addMessage(resultMes_[count]);
        count++;
    }
    if ((itemID_ == 0xa6 || itemID_ == 0xa8) && isResult_ == 1) {
        g_TownMenuMessage.setMessageCursor(true);
    }
}

THUMB int DqvItemUseMenu::unkfunc_dqv_ov019_02170890()
{
    if (itemID_ == 0xa4 || itemID_ == 0x90) {
        if (g_Stage.isRulaDisable() == 1) {
            return 0;
        }
        if (g_Stage.isRula() == 0) {
            return 1;
        }
        return 0;
    }
    return 0;
}
