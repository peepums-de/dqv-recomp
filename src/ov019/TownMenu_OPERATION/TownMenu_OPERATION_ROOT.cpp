// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenu_OPERATION/TownMenu_OPERATION_ROOT.cpp, changed to DQV's
// DQV: eight fixed commands (full recovery, equipment, party order,
// tactics, sort the bag, sort the members' items, settings, quit and
// save); sorting and the equipment's member list are menus of their own
// (DqvItemSortMenu, DqvEquipMemberMenu); the full recovery and its
// messages through main's functions; the quit question depends on the ship
// and the balloon; no cancel button.
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_ROOT.hpp"
#include "main/menu/ModSettings.hpp"
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_SETTING.hpp"
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_SHIFT_PARTY.hpp"
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_TACTICS.hpp"
#include "ov016/TownMenu_ROOT/TownMenu_ROOT.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "ov019/DqvEquipMemberMenu.hpp"
#include "ov019/DqvItemSortMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/menu/MessageWindow.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/Global.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/profile/SaveLoad.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/GameFlag.hpp"
#include "main/text/TextAPI.hpp"
#include "ov016/MenuTemplate/MenuTemplate_town.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int isPartyMemberType(int member, int);  // DQV: the member's state (2, 3: cannot change places)
extern "C" int isPartyRecoveryForMantan();                 // DQV: DQIV's PartyStatus::isPoisonForMantan
extern "C" int partyRecoveryForMantan(status::UseActionParam* param);    // DQV: DQIV's PartyStatus::destroyPoisonForMantan
extern "C" int isPartyPoisonForMantan();                 // DQV: DQIV's PartyStatus::isRecoveryForMantan
extern "C" int partyDestroyPoisonForMantan(status::UseActionParam* param);    // DQV: DQIV's PartyStatus::recoveryForMantan
extern "C" int getActionWordIndex(int action);       // DQV: DQIV's UseAction::getWordDBIndex

THUMB void TownMenu_OPERATION_ROOT::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    mode_ = 0;
    abort_ = 0;
    saveResult_ = 0;
    isMantan_ = 0;
    saveCount_ = 0;
    seCount_ = 0;
    navigator_.setupBase();
    menuItem_.active_ = TownMenuPlayerControl::getSingleton()->activeTactics_;
}

THUMB void TownMenu_OPERATION_ROOT::menuExecute()
{
    if (g_TownMenuMessage.isOpen()) {
        return;
    }
    setPartyMode(1);
    MenuTemplate_town::TOWN_OPERATION(&menuItem_, menuItem_.active_, 8);
}

THUMB void TownMenu_OPERATION_ROOT::menuDraw()
{
    setPartyMode(1);
    int messageOpen = g_TownMenuMessage.isOpen();
    drawOperationRootScreen(messageOpen);
    if (!messageOpen) {
        menuItem_.drawActive();
    }
}

THUMB void TownMenu_OPERATION_ROOT::menuUpdate()
{
    setPartyMode(1);
    if (seCount_ > 30) {
        SoundManager::playSe(0x1f5, 0);
        seCount_ = 0;
        if (actionIndex_ != 0x7d) {
            isMantan_ = 0;
        }
    }
    if (g_TownMenuMessage.isOpen()) {
        int stat = g_TownMenuMessage.stat_;
        if (s_draw->isFinish()) {
            isMantan_ = 0;
            if (mode_ == 1) {
                status::UseActionParam useActionParam;
                useActionParam.clear();
                if (isPartyPoisonForMantan() == 1 && partyDestroyPoisonForMantan(&useActionParam) == 1) {
                    g_TownMenuMessage.restartMessage();
                    allRecoveryMessage(&useActionParam);
                    isMantan_ = 1;
                    seCount_ = 0;
                    redraw_ = 1;
                    return;
                }
                if (isPartyRecoveryForMantan() == 1) {
                    if (partyRecoveryForMantan(&useActionParam) == 1) {
                        g_TownMenuMessage.restartMessage();
                        allRecoveryMessage(&useActionParam);
                        redraw_ = 1;
                    } else {
                        mode_ = 0;
                    }
                    isMantan_ = 1;
                    seCount_ = 0;
                } else {
                    mode_ = 0;
                }
                setPartyMode(1);
                return;
            }
        }
        if (isMantan_ == 1) {
            seCount_++;
        }
        if (g_TownMenuMessage.isMessageWAITPROG()) {
            if (abort_ == 2) {
                saveResult_ = profile::SaveLoad::savebank(3, profile::SAVETYPE_RESUME);
                g_SpriteFade.state_ = GlobalFade::FADE_NONE;
                g_SpriteFade.count_ = 0;
                g_SpriteFade.frames_ = 60;
                g_SpriteFade.sprite_[0].setColor(0, 0, 0);
                g_SpriteFade.sprite_[1].setColor(0, 0, 0);
                g_GlobalGamePartManager.unkfunc_02058294(&g_SpriteFade);
                SoundManager::stopBgm(60);
                abort_ = 3;
            }
            updateAbortSaveMessage();
            return;
        }
        if (stat == MENUBASE_STAT_OK) {
            if (mode_ == 7) {
                updateAbortSaveMessage();
                return;
            }
            g_TownMenuMessage.close();
            return;
        } else if (stat == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            mode_ = 0;
            menuItem_.ctype_ = menu::MenuItem::CURSORTYPE_ACTIVE;
            menuItem_.drawActive();
            redraw_ = 1;
        }
    } else {
        navigator_.setup(2, 4, 8);
        int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
        if (result == 0) {
            return;
        }
        if (result == 2) {
            if (menuItem_.active_ != 6 && menuItem_.active_ != 7 && data_020d432c.check(0x82) && !data_020d432c.check(0x84)) {
                g_TownMenuMessage.openMessageForMENU();
                g_TownMenuMessage.addMessage(0xc42a8);
                return;
            }
            TownMenuPlayerControl::getSingleton()->setActiveTactics(menuItem_.active_);
            switch (menuItem_.active_) {
            case 0:
                useFullRecovery();
                break;
            case 1:
                close();
                TownMenuPlayerControl::getSingleton()->member_ = 0;
                data_ov019_021831c0.open();
                break;
            case 2:
                openShiftParty();
                break;
            case 3: {
                int partyCount = getPartyMemberCount(0);
                int count = 0;
                for (int i = 0; i < partyCount; i++) {
                    if (isPartyMemberType(i, 2) == 0 && isPartyMemberType(i, 3) == 0) {
                        count++;
                    }
                }
                if (count == 1) {
                    g_TownMenuMessage.openMessageForMENU();
                    g_TownMenuMessage.addMessage(0xc4238);
                } else {
                    close();
                    gTownMenu_OPERATION_TACTICS.open();
                }
                break;
            }
            case 4:
                close();
                data_ov019_021836f8.mode_ = 1;
                data_ov019_021836f8.open();
                break;
            case 5:
                close();
                data_ov019_021836f8.mode_ = 0;
                data_ov019_021836f8.open();
                break;
            case 6:
#ifdef DQ5_MOD
                MOD_OPEN_SETTINGS();  // the app's Settings, the game's own three rows first
#else
                close();
                gTownMenu_OPERATION_SETTING.open();
#endif
                break;
            case 7:
                mode_ = 7;
                g_TownMenuMessage.openMessageForMENU();
                if (!g_cmnPartyInfo.isShipEnable()) {
                    g_TownMenuMessage.addMessage(0xcba13, 0xcba14);
                } else if (!g_cmnPartyInfo.isBalloonEnable()) {
                    g_TownMenuMessage.addMessage(0xcba16, 0xcba17, 0xcba18);
                } else {
                    g_TownMenuMessage.addMessage(0xcba03);
                    g_TownMenuMessage.setYesNo();
                    g_TownMenuMessage.setYesNoSuperCancel(false);
                    abort_ = 2;
                }
                break;
            }
        }
        if (result == 3) {
            close();
            gTownMenu_ROOT.open();
            gTownMenu_ROOT.menuItem_.active_ = TownMenu_ROOT::ROOT_OPERATION;
        }
        redraw_ = 1;
    }
}

THUMB void TownMenu_OPERATION_ROOT::useFullRecovery()
{
    setPartyMode(2);
    int noRecovery = 1;
    status::UseActionParam useActionParam;
    useActionParam.clear();
    g_TownMenuMessage.openMessageForMENU();
    if (isPartyPoisonForMantan()) {
        if (partyDestroyPoisonForMantan(&useActionParam)) {
            allRecoveryMessage(&useActionParam);
            noRecovery = 0;
        }
        mode_ = 1;
        isMantan_ = 1;
    }
    if (isPartyRecoveryForMantan() && noRecovery) {
        if (partyRecoveryForMantan(&useActionParam)) {
            allRecoveryMessage(&useActionParam);
            noRecovery = 0;
        }
        mode_ = 1;
        isMantan_ = 1;
    }
    if (noRecovery) {
        isMantan_ = 0;
        g_TownMenuMessage.addMessage(0xc424c);
    }
    setPartyMode(1);
}

THUMB void TownMenu_OPERATION_ROOT::openShiftParty()
{
    setPartyMode(6);
    if (getPartyMemberCount(0) == 1) {
        menuItem_.result_ = 0;
        menuItem_.lastresult_ = 0;
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xc423a);
        setPartyMode(1);
        return;
    }
    close();
    gTownMenu_OPERATION_SHIFT_PARTY.open();
}

THUMB void TownMenu_OPERATION_ROOT::allRecoveryMessage(status::UseActionParam* useActionParam)
{
    setPartyMode(2);
    int message[4] = { 0 };
    int messageCount;
    int targetCount;
    status::UseActionMessage* useActionMessage;
    for (int i = 0; i < 4; i++) {
        message[i] = 0;
    }
    useActionMessage = &useActionParam->message_[0];
    targetCount = useActionParam->targetCount_;
    TextAPI::setMACRO0(1, 0x50000000, useActionParam->actorCharacterStatus_->haveStatusInfo_.haveStatus_.playerIndex_);
    TextAPI::setMACRO0(0x11, 0x70000000, getActionWordIndex(useActionParam->actionIndex_));
    messageCount = 0;
    message[messageCount] = useActionMessage->execMessage_[messageCount];
    while (message[messageCount] != 0) {
        g_TownMenuMessage.addMessageNOWAIT(message[messageCount]);
        messageCount++;
        message[messageCount] = useActionMessage->execMessage_[messageCount];
        SoundManager::playSe(0x132, 0);
    }
    for (int i = 0; i < targetCount; i++) {
        TextAPI::setMACRO0(0x12, 0x50000000, useActionParam->targetCharacterStatus_[i]->haveStatusInfo_.haveStatus_.playerIndex_);
        messageCount = 0;
        message[messageCount] = useActionMessage->resultMessage_[messageCount];
        while (message[messageCount] != 0) {
            if (!isPartyRecoveryForMantan()) {
                if (i != targetCount) {
                    g_TownMenuMessage.addMessageNOWAIT(message[messageCount]);
                } else {
                    g_TownMenuMessage.addMessage(message[messageCount]);
                }
            } else {
                g_TownMenuMessage.addMessageNOWAIT(message[messageCount]);
            }
            messageCount++;
            message[messageCount] = useActionMessage->resultMessage_[messageCount];
        }
    }
    actionIndex_ = useActionParam->actionIndex_;
}

THUMB void TownMenu_OPERATION_ROOT::updateAbortSaveMessage()
{
    switch (abort_) {
    case 0:
        g_TownMenuMessage.close();
        break;
    case 1:
        break;
    case 2:
        g_TownMenuMessage.close();
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessageNOWAIT(0xcba06);
        g_TownMenuMessage.addMessageWAITKEY();
        break;
    case 3:
        g_TownMenuMessage.close();
        g_TownMenuMessage.openMessageForMENU();
        if (saveResult_ == 0) {
            g_TownMenuMessage.addMessage(0xcba0d);
            abort_ = 1;
        } else {
            g_TownMenuMessage.addMessage(0xcba09, 0xcba0a);
            abort_ = 1;
        }
        break;
    }
}
