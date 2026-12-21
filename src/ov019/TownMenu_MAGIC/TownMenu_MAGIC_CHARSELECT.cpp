// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenu_MAGIC/TownMenu_MAGIC_CHARSELECT.cpp, changed to DQV's
// DQV: the caster, the spell and the target come from the player control;
// no cancel button; the spell is cast by main's usePartyMemberAction and the
// target's states 3-5 are put back after it; spells 0x7F and 0x80 close
// the menus when they work. Back goes to the spell list (DqvMagicSpellMenu).
#include "ov016/TownMenu_MAGIC/TownMenu_MAGIC_CHARSELECT.hpp"
#include "ov016/TownMenu_ROOT/TownMenu_ROOT.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "ov019/DqvMagicSpellMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/window/MenuControl.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020ef330.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/UseActionMacro.hpp"
#include "main/text/TextAPI.hpp"
#include "ov016/MenuTemplate/MenuTemplate_town.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int isPartyMemberInState(int member, int);  // DQV: the member's state (1: DQIV's isDeath)
extern "C" void setPartyMemberState(int member, int state);   // DQV: gives the member the state back
extern "C" void curePartyMemberState(int member, int state);   // DQV: takes the state from the member
extern "C" int getPartyMemberActionByKind(int member, int index, int); // DQV: the member's spell
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status
extern "C" void usePartyMemberAction(status::UseActionParam* param, int actor, int target, int action);    // DQV: casts the spell
extern "C" int getActionWordIndex(int action);       // DQV: DQIV's UseAction::getWordDBIndex

THUMB void TownMenu_MAGIC_CHARSELECT::menuSetup()
{
    setPartyMode(2);
    charaItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    int caster = TownMenuPlayerControl::getSingleton()->member_;
    int target = TownMenuPlayerControl::getSingleton()->targetMember_;
    int magic = TownMenuPlayerControl::getSingleton()->unk_0a;
    char page = TownMenuPlayerControl::getSingleton()->targetItemPage_;
    charaItem_.active_ = target;
    navigator_.setupBase();
    navigator_.setup(2, 2, getPartyMemberCount(0));
    navigator_.setPageNo(page);
    magicID_ = getPartyMemberActionByKind(caster, magic, 1);
    isResult_ = 0;
    openMessage_ = 0;
    updateHP_ = 0;
    for (int i = 0; i < 4; i++) {
        resultMes_[i] = 0;
    }
}

THUMB void TownMenu_MAGIC_CHARSELECT::menuExecute()
{
    setPartyMode(2);
    MenuTemplate_town::townMenuPageTargetChara(&charaItem_, navigator_.getCountInPage(), charaItem_.active_);
}

THUMB void TownMenu_MAGIC_CHARSELECT::menuDraw()
{
    setPartyMode(2);
    int messageOpen = g_TownMenuMessage.isOpen();
    drawMagicCharaSelectScreen(messageOpen, navigator_.getPageNo());
    if (!messageOpen) {
        charaItem_.drawActive();
    }
}

THUMB void TownMenu_MAGIC_CHARSELECT::menuUpdate()
{
    setPartyMode(2);
    if (g_TownMenuMessage.isOpen()) {
        if (g_TownMenuMessage.isMessageWAITPROG() == 1) {
            int count = 0;
            g_TownMenuMessage.clearMessageWAITPROG();
            g_TownMenuMessage.restartMessage();
            int target = navigator_.getIndex(charaItem_.active_);
            for (; resultMes_[count] != 0; count++) {
                TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(target));
                g_TownMenuMessage.addMessage(resultMes_[count]);
            }
            if (magicID_ == 0x7e) {
                curePartyMemberState(target, 3);
                curePartyMemberState(target, 4);
            }
            if (magicID_ == 0x87) {
                curePartyMemberState(target, 5);
            } else {
                getPartyMemberStatusInfo(target)->setHp(updateHP_);
            }
            if (isResult_ == 1) {
                SoundManager::playSe(0x1f5, 0);
            }
            openMessage_ = 0;
            redraw_ = 1;
            return;
        }
        int stat = g_TownMenuMessage.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            if (unkfunc_dqv_ov019_02178234() == 1) {
                close();
                gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
                cmn::GameManager::getSingleton()->resetParty();
                unkfunc_dqv_02034660();
                return;
            }
            g_TownMenuMessage.close();
            close();
            data_ov019_02183490.open();
        }
        return;
    }
    navigator_.setup(2, 2, getPartyMemberCount(0));
    int result = MenuUpdate_Assist::menuSelect(charaItem_, navigator_);
    if (result != 0) {
        if (result == 3) {
            close();
            data_ov019_02183490.open();
        }
        if (result == 2) {
            useMagic();
        }
        TownMenuPlayerControl::getSingleton()->setTargetChara(charaItem_.active_);
        TownMenuPlayerControl::getSingleton()->setTargetItemPage(navigator_.getPageNo());
        redraw_ = 1;
    }
}

THUMB void TownMenu_MAGIC_CHARSELECT::useMagic()
{
    setPartyMode(2);
    status::UseActionParam useActionParam;
    int caster = TownMenuPlayerControl::getSingleton()->member_;
    int target = navigator_.getIndex(charaItem_.active_);
    int state3 = isPartyMemberInState(target, 3);
    int state4 = isPartyMemberInState(target, 4);
    int state5 = isPartyMemberInState(target, 5);
    g_TownMenuMessage.openMessageForMENU();
    TextAPI::setMACRO0(1, 0x50000000, getPartyMemberIndex(caster));
    if (magicID_ == 0x7a || magicID_ == 0x7b || magicID_ == 0x7c || magicID_ == 0x7e || magicID_ == 0x87) {
        if (isPartyMemberInState(target, 1) == 1) {
            TextAPI::setMACRO0(0x11, 0x70000000, getActionWordIndex(magicID_));
            TextAPI::setMACRO0(0x12, 0x50000000, getPartyMemberIndex(target));
            g_TownMenuMessage.addMessage(0xc40d3, 0xc40d4);
            SoundManager::playSe(0x132, 0);
            return;
        }
    }
    updateHP_ = getPartyMemberStatusInfo(target)->getHp();
    usePartyMemberAction(&useActionParam, caster, target, magicID_);
    isResult_ = useActionParam.result_;
    short nowHP = getPartyMemberStatusInfo(target)->getHp();
    getPartyMemberStatusInfo(target)->setHp(updateHP_);
    updateHP_ = nowHP;
    if (state3 == 1) {
        setPartyMemberState(target, 3);
    }
    if (state4 == 1) {
        setPartyMemberState(target, 4);
    }
    if (state5 == 1) {
        setPartyMemberState(target, 5);
    }
    status::UseActionMacro::setExecMacro(useActionParam.actorCharacterStatus_, useActionParam.targetCharacterStatus_[0], useActionParam.actionIndex_);
    status::UseActionMacro::setResultMacro(useActionParam.actorCharacterStatus_, useActionParam.targetCharacterStatus_[0], useActionParam.actionIndex_);
    status::UseActionMessage& useActionMessage = useActionParam.message_[0];
    if (isResult_ == 0 && useActionMessage.resultMessage_[0] == 0xc40d3) {
        g_TownMenuMessage.addMessage(useActionMessage.resultMessage_[0]);
        g_TownMenuMessage.addMessage(useActionMessage.resultMessage_[0] + 1);
    } else {
        g_TownMenuMessage.addMessage(useActionMessage.execMessage_[0]);
        g_TownMenuMessage.addMessageWAITKEY();
    }
    openMessage_ = 1;
    if (isResult_ != 0 || useActionMessage.resultMessage_[0] != 0xc40d3) {
        for (int count = 0; useActionMessage.resultMessage_[count] != 0; count++) {
            resultMes_[count] = useActionMessage.resultMessage_[count];
        }
    }
    if (unkfunc_dqv_ov019_02178234() == 1) {
        window::MenuControl::menu_ = 1;
        data_020ef2f0.unk_18 = 4;
        TownMenuPlayerControl::getSingleton()->initializeLock_ = 1;
    }
    data_020ef2f0.unk_40.unk_10 = useActionParam.actorCharacterStatus_->haveStatusInfo_.haveStatus_.playerIndex_;
    SoundManager::playSe(0x132, 0);
}

THUMB int TownMenu_MAGIC_CHARSELECT::unkfunc_dqv_ov019_02178234()
{
    if (magicID_ == 0x7f || magicID_ == 0x80) {
        return isResult_;
    }
    return 0;
}
