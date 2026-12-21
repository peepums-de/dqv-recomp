// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenu_MAGIC/TownMenu_MAGIC_MOVE.cpp, changed to DQV's
// DQV: the places 1-20 whose flag is set are listed; a script may take
// the spell over (data_020ef2f0); else main's usePartyMemberAction casts it and a
// member may comment instead of the usual messages; no cancel button.
#include "ov016/TownMenu_MAGIC/TownMenu_MAGIC_MOVE.hpp"
#include "ov016/TownMenu_ROOT/TownMenu_ROOT.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "ov019/DqvMagicSpellMenu.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov005/fld/DqvFieldPlayerManager.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/DqvUnk020a1618.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020ef330.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/StageStatus.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/UseActionMacro.hpp"
#include "main/text/TextAPI.hpp"
#include "ov016/MenuTemplate/MenuTemplate_town.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" void usePartyMemberAction(status::UseActionParam* param, int actor, int target, int action);    // DQV: casts the spell

THUMB void TownMenu_MAGIC_MOVE::menuSetup()
{
    setPartyMode(2);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    navigator_.setupBase();
    int count = 0;
    isResult_ = 0;
    for (unsigned int i = 1; i < 21; i++) {
        if (data_020d432c.check(i) == 1) {
            moveTown_[count] = i;
            count++;
        }
    }
    navigator_.setup(2, 4, count);
}

THUMB void TownMenu_MAGIC_MOVE::menuExecute()
{
    setPartyMode(2);
    MenuTemplate_town::townMenuSelectMagic(&menuItem_, navigator_.getCountInPage(), menuItem_.active_);
}

THUMB void TownMenu_MAGIC_MOVE::menuDraw()
{
    setPartyMode(2);
    int messageOpen = g_TownMenuMessage.isOpen();
    drawWarpTownSelectScreen(messageOpen, navigator_.getPageNo());
    if (!messageOpen) {
        menuItem_.drawActive();
    }
}

THUMB void TownMenu_MAGIC_MOVE::menuUpdate()
{
    setPartyMode(2);
    if (g_TownMenuMessage.isOpen()) {
        int stat = g_TownMenuMessage.stat_;
        if (stat == MENUBASE_STAT_OK || stat == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            close();
            gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
            if (isResult_ == 1) {
                g_cmnPartyInfo.unkfunc_dqv_020154f4(1);
                data_020d4478.unkfunc_dqv_02032474(moveTown_[navigator_.getIndex(menuItem_.active_)]);
                cmn::PartyTalk::getSingleton()->resetPartyTalk();
                return;
            }
            if (!g_Stage.isRula() && !g_Stage.isRulaDisable()) {
                g_cmnPartyInfo.unkfunc_dqv_020154f4(2);
            }
        }
        return;
    }
    int count = DqvUnk020a1618::getSingleton()->unkfunc_dqv_02015bb0();
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    navigator_.setup(2, 4, count);
    if (result != 0) {
        TownMenuPlayerControl::getSingleton();      // DQV: called, the result unused
        if (result == 3) {
            close();
            data_ov019_02183490.open();
        }
        if (result == 2) {
            moveTown();
        }
        redraw_ = 1;
    }
}

THUMB void TownMenu_MAGIC_MOVE::moveTown()
{
    if (data_020ef2f0.unkfunc_dqv_0203f170(0x81) == 1) {
        data_020ef2f0.unk_2c = 1;
        data_020d4478.unkfunc_dqv_02032474(moveTown_[navigator_.getIndex(menuItem_.active_)]);
        close();
        gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
        if (g_GlobalDQ4.isPartId(4)) {
            TownPlayerManager::getSingleton()->setLock(1);
            return;
        }
        if (g_GlobalDQ4.isPartId(6)) {
            unkfunc_dqv_ov005_02130e54();
            cmn::PlayerManager::setLock(1);
        }
        return;
    }
    setPartyMode(2);
    status::UseActionParam useActionParam;
    int caster = TownMenuPlayerControl::getSingleton()->member_;
    usePartyMemberAction(&useActionParam, caster, caster, 0x81);
    isResult_ = useActionParam.result_;
    data_020ef2f0.unk_40.unk_10 = useActionParam.actorCharacterStatus_->haveStatusInfo_.haveStatus_.playerIndex_;
    status::UseActionMacro::setExecMacro(useActionParam.actorCharacterStatus_, useActionParam.targetCharacterStatus_[0], useActionParam.actionIndex_);
    TextAPI::setMACRO0(1, 0x50000000, useActionParam.actorCharacterStatus_->haveStatusInfo_.haveStatus_.playerIndex_);
    if (data_020ef2f0.unk_20[0] != 0 && isResult_ == 0) {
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
    SoundManager::playSe(0x132, 0);
    g_TownMenuMessage.openMessageForMENU();
    status::UseActionMessage& useActionMessage = useActionParam.message_[0];
    for (int i = 0; useActionMessage.execMessage_[i] != 0; i++) {
        g_TownMenuMessage.addMessage(useActionMessage.execMessage_[i]);
    }
    if (g_Stage.isRulaDisable() == 1) {
        for (int i = 0; useActionMessage.resultMessage_[i] != 0; i++) {
            g_TownMenuMessage.addMessage(useActionMessage.resultMessage_[i]);
        }
    }
}
