// Dragon Quest V: from DQIV-DECOMP's src/main/menu/TownMenu_PARTY_TALK.cpp, changed to DQV's
// DQV: the party's line is picked by PartyTalk::setPartyTalkMessage; each
// message has its own talk sound, the yes and no answers are ranges of the
// line's messages, and a line may shake the window. The speaker is a member
// awake and out of the wagon (not the hero), or the member of type 4 (once
// flag 0x35F is set for character 0x10). Message 0x7A223 names one of items
// 0xD8-0xDA the party holds.
#include "main/menu/TownMenu_PARTY_TALK.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/dss/Random.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/menu/MessageWindow.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/PartyStatus.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int checkPartyMemberCarriage(int member, int);  // DQV: the member is out of the wagon (1)
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberIconIndex(int member);       // DQV: the member's voice
extern "C" int isPartyMemberType(int member, int);  // DQV: the member's state
extern "C" int partyMemberHasItem(int member, int item);     // DQV: the member holds the item
extern "C" int isPartyMemberInState(int member, int);  // DQV: the member's state (1: DQIV's isDeath)
extern "C" int getSackItemTotal(int item);         // DQV: how many the bag holds

static inline cmn::PartyTalk::PARTY_TALK_MESSAGE* getTalkMessage(cmn::PartyTalk* partyTalk)
{
    return &partyTalk->partyTalkMessage_[partyTalk->partyTalkNo_];
}

THUMB void TownMenu_PARTY_TALK::menuSetup()
{
    setPartyMode(0);
    cmn::g_talkSound.setup();
    cmn::PartyTalk::getSingleton()->setPartyTalkMessage();
    cmn::PartyTalk* partyTalk = cmn::PartyTalk::getSingleton();
    int count = 0;
    int select = 0;
    int partyCount = getPartyMemberCount(0);
    int mesCount = getTalkMessage(partyTalk)->count;
    int list[8] = { -1 };
    for (int i = 0; i < 8; i++) {
        list[i] = -1;
    }
    for (int i = 0; i < partyCount; i++) {
        if (checkPartyMemberCarriage(i, 1) == 1 && getPartyMemberIndex(i) != 1) {
            if (isPartyMemberInState(i, 1) == 0 && isPartyMemberType(i, 1) == 0) {
                list[count] = i;
                count++;
            }
        } else if (isPartyMemberType(i, 3) == 1) {
            if (status::g_Party.unkfunc_dqv_0200bce8() != 0x10 || data_020d432c.check(0x35f)) {
                list[count] = i;
                count++;
            }
        }
    }
    talkState_ = 2;
    if (count != 0) {
        select = dssrand::rand(count);
    }
    if (mesCount != 0) {
        if (partyCount > 1) {
            if (list[select] != -1) {
                if (isPartyMemberType(list[select], 3) == 1) {
                    TextAPI::setMACRO0(1, 0x50000000, status::g_Party.unkfunc_dqv_0200bce8());
                } else {
                    TextAPI::setMACRO0(1, 0x50000000, getPartyMemberIndex(list[select]));
                }
            }
            TextAPI::setMACRO0(0x7e, 0x50000000, getTalkMessage(partyTalk)->unk_56);
            if (getTalkMessage(partyTalk)->message[0] == 0x7a223) {
                setItemMacro();
            }
        }
        if (getTalkMessage(partyTalk)->yesno == 2) {
            s_draw->shakeRequest_ = 2;
        }
        if (getTalkMessage(partyTalk)->message[0] == 0xc4292) {
            cmn::g_talkSound.setOrderMessage(cmn::g_talkSound.getPlayerVoice(getPartyMemberIconIndex(list[select])));
            cmn::g_talkSound.setMessageSound(1, -1);
        } else {
            if (getTalkMessage(partyTalk)->yesno == 1) {
                mesCount = getTalkMessage(partyTalk)->counts[0];
            }
            for (int i = 0; i < mesCount; i++) {
                cmn::g_talkSound.setOrderMessage((cmn::TalkSoundManager::MESSAGESOUND)getTalkMessage(partyTalk)->sound[i]);
            }
            cmn::g_talkSound.setMessageSound(mesCount, -1);
        }
        g_TownMenuMessage.openMessageForTALK();
        for (int i = 0; i < mesCount; i++) {
            g_TownMenuMessage.addMessage(getTalkMessage(partyTalk)->message[i]);
        }
        if (getTalkMessage(partyTalk)->yesno == 1) {
            g_TownMenuMessage.setYesNo();
            talkState_ = 1;
        }
    } else {
        close();
        gTownMenu_ROOT.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
    }
}

THUMB void TownMenu_PARTY_TALK::menuUpdate()
{
    if (!g_TownMenuMessage.isOpen()) {
        return;
    }
    if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
        cmn::PartyTalk* partyTalk = cmn::PartyTalk::getSingleton();
        g_TownMenuMessage.close();
        if (talkState_ == 2) {
            close();
            gTownMenu_ROOT.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
            return;
        }
        int start = getTalkMessage(partyTalk)->counts[0];
        int end = start + getTalkMessage(partyTalk)->counts[1];
        if (start == 0) {
            start = end;
            end = getTalkMessage(partyTalk)->counts[2];
        }
        for (int i = start; i < end; i++) {
            cmn::g_talkSound.setOrderMessage((cmn::TalkSoundManager::MESSAGESOUND)getTalkMessage(partyTalk)->sound[i]);
        }
        cmn::g_talkSound.setMessageSound(end - start, -1);
        g_TownMenuMessage.openMessageForTALK();
        for (int i = start; i < end; i++) {
            g_TownMenuMessage.addMessage(getTalkMessage(partyTalk)->message[i]);
        }
        talkState_ = 2;
    } else if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL) {
        cmn::PartyTalk* partyTalk = cmn::PartyTalk::getSingleton();
        g_TownMenuMessage.close();
        int start = getTalkMessage(partyTalk)->counts[0] + getTalkMessage(partyTalk)->counts[1];
        int end = start + getTalkMessage(partyTalk)->counts[2];
        if (getTalkMessage(partyTalk)->counts[2] == 0) {
            start = getTalkMessage(partyTalk)->counts[0];
            end = start + getTalkMessage(partyTalk)->counts[1];
        }
        for (int i = start; i < end; i++) {
            cmn::g_talkSound.setOrderMessage((cmn::TalkSoundManager::MESSAGESOUND)getTalkMessage(partyTalk)->sound[i]);
        }
        cmn::g_talkSound.setMessageSound(end - start, -1);
        g_TownMenuMessage.openMessageForTALK();
        for (int i = start; i < end; i++) {
            g_TownMenuMessage.addMessage(getTalkMessage(partyTalk)->message[i]);
        }
        talkState_ = 2;
    }
}

THUMB void TownMenu_PARTY_TALK::setItemMacro()
{
    int items[3] = { 0 };
    for (int i = 0; i < 3; i++) {
        items[i] = 0;
    }
    int partyCount = getPartyMemberCount(0);
    for (int i = 0; i < partyCount; i++) {
        if (isPartyMemberType(i, 0) == 1) {
            if (partyMemberHasItem(i, 0xd8) == 1) {
                items[0] = 0xd8;
            }
            if (partyMemberHasItem(i, 0xd9) == 1) {
                items[1] = 0xd9;
            }
            if (partyMemberHasItem(i, 0xda) == 1) {
                items[2] = 0xda;
            }
        }
    }
    if (items[0] == 0 && getSackItemTotal(0xd8) == 1) {
        items[0] = 0xd8;
    }
    if (items[1] == 0 && getSackItemTotal(0xd9) == 1) {
        items[1] = 0xd9;
    }
    if (items[2] == 0 && getSackItemTotal(0xda) == 1) {
        items[2] = 0xda;
    }
    for (int i = 0; i < 3; i++) {
        if (items[i] != 0) {
            TextAPI::setMACRO0(10, 0x40000000, items[i]);
            return;
        }
    }
}
