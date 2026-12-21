// Dragon Quest V: the caster's spells in the town menu (overlay 19, DQV's
// own split of DQIV's TownMenu_MAGIC_ROOT; the name is ours). DQV: a
// script may take a spell over (data_020ef2f0), main's usePartyMemberAction casts
// it, Behomara (0x7D) plays its sound once per member healed, and a member
// may comment on a spell that failed instead of the usual messages.
#include "ov019/DqvMagicSpellMenu.hpp"
#include "ov016/TownMenu_MAGIC/TownMenu_MAGIC_CHARSELECT.hpp"
#include "ov016/TownMenu_MAGIC/TownMenu_MAGIC_MOVE.hpp"
#include "ov016/TownMenu_MAGIC/TownMenu_MAGIC_ROOT.hpp"
#include "ov016/TownMenu_ROOT/TownMenu_ROOT.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov005/fld/DqvFieldPlayerManager.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/DqvUnk020a1618.hpp"
#include "main/cmn/NonBattleActionManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020ef330.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/StageStatus.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/UseActionMacro.hpp"
#include "main/text/TextAPI.hpp"
#include "ov016/MenuTemplate/MenuTemplate_town.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int getPartyMemberActionCount(int member, int);  // DQV: how many spells the member knows (1: in town)
extern "C" int getPartyMemberActionByKind(int member, int index, int); // DQV: the member's spell
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status
extern "C" int usePartyMemberAction(status::UseActionParam* param, int actor, int target, int action);    // DQV: casts the spell, gives the target count

inline void DqvMagicSpellMenu::startScriptAction()
{
    data_020ef2f0.unk_2c = 1;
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
}

THUMB void DqvMagicSpellMenu::menuSetup()
{
    setPartyMode(2);
    magicItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    magicItem_.active_ = TownMenuPlayerControl::getSingleton()->unk_0a;
    magicNavigator_.setupBase();
    isResult_ = 0;
    magicID_ = 0;
    targetCount_ = 0;
    soundCount_ = 0;
}

THUMB void DqvMagicSpellMenu::menuExecute()
{
    setPartyMode(2);
    MenuTemplate_town::townMenuSelectMagic(&magicItem_, getPartyMemberActionCount(TownMenuPlayerControl::getSingleton()->member_, 1), magicItem_.active_);
}

THUMB void DqvMagicSpellMenu::menuDraw()
{
    setPartyMode(2);
    int messageOpen = g_TownMenuMessage.isOpen();
    drawMagicRootScreen(messageOpen);
    if (!messageOpen) {
        magicItem_.drawActive();
    }
}

THUMB void DqvMagicSpellMenu::menuUpdate()
{
    setPartyMode(2);
    if (magicID_ == 0x7d && targetCount_ > 0 && isResult_ == 1) {
        if (soundCount_ > 25) {
            SoundManager::playSe(0x1f5, 0);
            soundCount_ = 0;
            targetCount_--;
        } else {
            soundCount_++;
        }
    }
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK || g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            if (isResult_ == 1 && applyFieldMagicEffect() == 1) {
                close();
                gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
            }
        }
        return;
    }
    int caster = TownMenuPlayerControl::getSingleton()->member_;
    magicNavigator_.setup(2, 4, getPartyMemberActionCount(caster, 1));
    int result = MenuUpdate_Assist::menuSelect(magicItem_, magicNavigator_);
    if (result == 0) {
        return;
    }
    if (result == 3) {
        TownMenuPlayerControl::getSingleton()->unk_0a = 0;
        close();
        gTownMenu_MAGIC_ROOT.open();
        return;
    }
    int index = magicNavigator_.getIndex(magicItem_.active_);
    magicID_ = getPartyMemberActionByKind(caster, index, 1);
    TownMenuPlayerControl::getSingleton()->setActiveMagic(index);
    if (result == 2) {
        judgeMagic();
    }
    redraw_ = 1;
}

THUMB void DqvMagicSpellMenu::judgeMagic()
{
    int caster = TownMenuPlayerControl::getSingleton()->member_;
    int useMp = status::UseAction::getUseMp(magicID_);
    if (useMp > getPartyMemberStatusInfo(caster)->getMp()) {
        if (data_020ef2f0.unkfunc_dqv_0203f170(magicID_) == 1) {
            if (magicID_ == 0x81) {
                openWarpTownSelect();
                return;
            }
            startScriptAction();
            return;
        }
        TextAPI::setMACRO0(1, 0x50000000, getPartyMemberIndex(caster));
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xc3b73);
        return;
    }
    if (magicID_ == 0x81) {
        openWarpTownSelect();
        return;
    }
    if (data_020ef2f0.unkfunc_dqv_0203f170(magicID_) == 1) {
        startScriptAction();
        return;
    }
    if (status::UseAction::getUseType(magicID_) == status::UseItem::Friend) {
        if (status::UseAction::getUseArea(magicID_) == status::UseItem::One) {
            close();
            gTownMenu_MAGIC_CHARSELECT.open();
            return;
        }
        useMagicNoTarget();
        return;
    }
    useMagicNoTarget();
}

THUMB void DqvMagicSpellMenu::openWarpTownSelect()
{
    if (DqvUnk020a1618::getSingleton()->unkfunc_dqv_02015bb0() == 0) {
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xc427c);
        return;
    }
    close();
    gTownMenu_MAGIC_MOVE.open();
}

THUMB void DqvMagicSpellMenu::useMagicNoTarget()
{
    status::UseActionParam useActionParam;
    int caster = TownMenuPlayerControl::getSingleton()->member_;
    int target = caster;
    if (magicID_ == 0x7d) {
        soundCount_ = 10;
        target = -1;
    }
    targetCount_ = usePartyMemberAction(&useActionParam, caster, target, magicID_);
    isResult_ = useActionParam.result_;
    TextAPI::setMACRO0(1, 0x50000000, getPartyMemberIndex(caster));
    status::UseActionMacro::setExecMacro(useActionParam.actorCharacterStatus_, useActionParam.targetCharacterStatus_[0], useActionParam.actionIndex_);
    if (data_020ef2f0.unk_20[0] != 0 && (magicID_ == 0x82 || magicID_ == 0x86) && isResult_ == 0) {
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
    if (magicID_ == 0x8b) {
        SoundManager::playSe(0x23c, 0);
    } else {
        SoundManager::playSe(0x132, 0);
    }
    data_020ef2f0.unk_40.unk_10 = useActionParam.actorCharacterStatus_->haveStatusInfo_.haveStatus_.playerIndex_;
    g_TownMenuMessage.openMessageForMENU();
    status::UseActionMessage& useActionMessage = useActionParam.message_[0];
    int execMessage = useActionMessage.execMessage_[0];
    if (magicID_ == 0x7d) {
        if (isResult_ == 1) {
            g_TownMenuMessage.addMessageNOWAIT(execMessage);
        } else {
            g_TownMenuMessage.addMessageNOWAIT(useActionMessage.resultMessage_[0]);
        }
    } else if (isResult_ == 0 && useActionMessage.resultMessage_[0] == 0xc40d3) {
        g_TownMenuMessage.addMessage(useActionMessage.resultMessage_[0]);
    } else {
        g_TownMenuMessage.addMessage(execMessage);
    }
    if (magicID_ == 0x82 && isResult_ == 1) {
        return;
    }
    for (int i = 0; i < targetCount_; i++) {
        status::UseActionMacro::setResultMacro(useActionParam.actorCharacterStatus_, useActionParam.targetCharacterStatus_[i], useActionParam.actionIndex_);
        if (magicID_ == 0x8a && g_GlobalDQ4.isPartId(6) == 1) {
            g_TownMenuMessage.addMessage(0xc424c);
            break;
        }
        for (int messageCount = 0; useActionMessage.resultMessage_[messageCount] != 0; messageCount++) {
            int message = useActionMessage.resultMessage_[messageCount];
            if (magicID_ == 0x7d) {
                if (isResult_ == 0) {
                    message++;
                }
                g_TownMenuMessage.addMessageNOWAIT(message);
            } else if (isResult_ == 0 && message == 0xc40d3) {
                g_TownMenuMessage.addMessage(message + 1);
            } else {
                g_TownMenuMessage.addMessage(message);
            }
        }
    }
}

THUMB int DqvMagicSpellMenu::applyFieldMagicEffect()
{
    int ret = 1;
    switch (magicID_) {
    case 0x82:
        g_cmnPartyInfo.unkfunc_dqv_020154f4(4);
        cmn::NonBattleActionManager::getSingleton()->setAction(cmn::ACTION_RIREMITO);
        cmn::PartyTalk::getSingleton()->resetPartyTalk();
        break;
    case 0x86:
        g_cmnPartyInfo.unkfunc_dqv_020154f4(5);
        cmn::NonBattleActionManager::getSingleton()->setAction(cmn::ACTION_RANARUTA);
        cmn::PartyTalk::getSingleton()->resetPartyTalk();
        break;
    case 0x85:
        status::StageStatus::setToramana(1);
        break;
    case 0x81:
    case 0x83:
    case 0x84:
    case 0x89:
    case 0x8a:
    case 0x8b:
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}
