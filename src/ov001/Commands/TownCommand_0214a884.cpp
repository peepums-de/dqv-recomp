// Dragon Quest V: from DQIV-DECOMP's src/ov000/Commands/TownCommand.cpp (cmd_is_speaked, the speak commands, __cmd_menu_shop, __cmd_menu_event_imuru), changed to DQV's
// One of DQV's small town script command files: talking (DQIV's speak
// functions are commands here, with variants that wait for the message
// window or close it by themselves) and the materiel menus. The menus are
// opened through window::ShopMenuControl (data_020d9af0: menuType_, then
// state_ 7; state_ 8 when the menu has closed).
// The whole file is Thumb (the commands' inline virtuals too; TownCommand.hpp
// comes first, as its FLDObject.hpp has an ARM asm inline).
#pragma ipa file
#include "ov000/Commands/TownCommand.hpp"
#pragma thumb on
#include "ov000/Commands/TownScriptCommand.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownWindowSystem.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/cmn/PartyTalk.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/GameFlag.hpp"
#include "main/window/ShopMenuControl.hpp"
#include "ov032/DqvJisanMenu.hpp"

THUMB int cmd_is_speaked(int* param)
{
    int index = getPlacementCtrlId();
    getPlacementIndex(index);
    int voice = TownCharacterManager::getSingleton()->getCharaIndex(index);
    if (TownCharacterManager::getSingleton()->isTalked(index) != 0) {
        cmn::g_talkSound.setVoice(voice);
        cmn::PartyTalk::getSingleton()->resetPartyTalk();
        return 1;
    }
    return 0;
}

THUMB void __cmd_speak_to_player_self_closing::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    counter_ = 0;
    frame_ = param[1];
    int index = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setPlayerDirection(index);
    if (getObjectCount() > index) {
        if (g_GlobalDQ4.isPartId(4)) {
            cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(index));
        }
    } else {
        cmn::g_talkSound.setVoice(0);
        index = -1;
    }
    cmn::g_talkSound.setMessageSound(1, index);
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(param[0]);
    cmn::PartyTalk::getSingleton()->setPreMessageNo(param[0]);
    cmn::GameManager::getSingleton()->playerManager_->setLock(1);
}

THUMB void __cmd_speak_to_player_self_closing::execute()
{
    counter_++;
}

THUMB int __cmd_speak_to_player_self_closing::isEnd()
{
    if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK || g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL ||
        counter_ >= frame_) {
        g_TownMenuMessage.stat_ = menu::MenuBase::MENUBASE_STAT_OK;
        g_TownMenuMessage.close();
        cmn::GameManager::getSingleton()->playerManager_->setLock(0);
        return true;
    }
    return false;
}

__cmd_speak_to_player_self_closing g_cmd_speak_to_player_self_closing;

THUMB void __cmd_speak_to_player::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    int index = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setPlayerDirection(index);
    cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(index));
    cmn::g_talkSound.setMessageSound(param[1], index);
    if (TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec()) {
        for (unsigned int i = 0; i < (unsigned int)param[1]; i++) {
            TownWindowSystem::getSingleton()->addCommonMessage(param[0] + i);
        }
    } else {
        TownWindowSystem::getSingleton()->unkfunc_dqv_02148d18(param[0], param[1]);
    }
    cmn::PartyTalk::getSingleton()->setPreMessageNo(param[0] + param[1] - 1);
}

THUMB int __cmd_speak_to_player::isEnd()
{
    return true;
}

__cmd_speak_to_player g_cmd_speak_to_player;

THUMB void __cmd_speak_to_player2::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    int index = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setPlayerDirection(index);
    cmn::g_talkSound.setVoice(TownCharacterManager::getSingleton()->getCharaIndex(index));
    int message[8];
    message[0] = param[0];
    message[1] = param[1];
    message[2] = param[2];
    message[3] = param[3];
    message[4] = param[4];
    message[5] = param[5];
    message[6] = param[6];
    message[7] = param[7];
    int count = 0;
    for (int i = 0; i < 8; i++) {
        if (message[i] == 0) {
            break;
        }
        count++;
    }
    cmn::g_talkSound.setMessageSound(count, index);
    if (param[0] != 0) {
        if (!TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec()) {
            TownWindowSystem::getSingleton()->unkfunc_dqv_02148d28();
        }
        TownWindowSystem::getSingleton()->addCommonMessage(param[0]);
    }
    for (int i = 1; i < 8; i++) {
        if (message[i] != 0) {
            TownWindowSystem::getSingleton()->addCommonMessage(message[i]);
        }
    }
    cmn::PartyTalk::getSingleton()->setPreMessageNo(message[count - 1]);
}

THUMB int __cmd_speak_to_player2::isEnd()
{
    return true;
}

__cmd_speak_to_player2 g_cmd_speak_to_player2;

THUMB int unkfunc_dqv_0214aad8()
{
    data_020d4678.unk_58 = 1;
    return 1;
}

THUMB void __cmd_dqv_0214aae4::initialize(char* scriptParam)
{
    g_cmd_speak_to_player.initialize(scriptParam);
}

THUMB int __cmd_dqv_0214aae4::isEnd()
{
    if (!TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec() && !TownWindowSystem::getSingleton()->isOpen()) {
        return true;
    }
    return false;
}

__cmd_dqv_0214aae4 g_cmd_dqv_0214aae4;

THUMB void __cmd_dqv_0214ab18::initialize(char* scriptParam)
{
    g_cmd_speak_to_player2.initialize(scriptParam);
}

THUMB int __cmd_dqv_0214ab18::isEnd()
{
    if (!TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec() && !TownWindowSystem::getSingleton()->isOpen()) {
        return true;
    }
    return false;
}

__cmd_dqv_0214ab18 g_cmd_dqv_0214ab18;

THUMB void __cmd_menu_shop::initialize(char* scriptParam)
{
    PARAM_MENU_SHOP* param = (PARAM_MENU_SHOP*)scriptParam;
    shop_ = param->shop - 1;
    int ctrl = -1;
    if (g_GlobalDQ4.isPartId(4)) {
        ctrl = getPlacementCtrlId();
        TownCharacterManager::getSingleton()->setPlayerDirection(ctrl);
    }
    data_020d9af0.menuType_ = shop_;
    data_020d9af0.state_ = 7;
    MaterielMenu_WINDOW_MANAGER::getSingleton()->extraInnType_ = 0;
    g_cmnPartyInfo.unk_c0[0] = ctrl;
}

THUMB int __cmd_menu_shop::isEnd()
{
    return data_020d9af0.state_ == 8;
}

__cmd_menu_shop g_cmd_menu_shop;

THUMB void __cmd_menu_event_imuru::initialize(char* scriptParam)
{
    PARAM_MENU_EVENT_IMURU* param = (PARAM_MENU_EVENT_IMURU*)scriptParam;
    int ctrl = getPlacementCtrlId();
    type_ = param->type;
    index_ = param->index;
    TownCharacterManager::getSingleton()->setPlayerDirection(ctrl);
    data_020d9af0.menuType_ = 0x1e;
    data_020d9af0.state_ = 7;
    MaterielMenu_WINDOW_MANAGER::getSingleton()->extraInnType_ = 1;
    g_cmnPartyInfo.unk_c0[0] = ctrl;
}

THUMB int __cmd_menu_event_imuru::isEnd()
{
    if (data_020d9af0.state_ == 8) {
        int end = data_020ef2f0.unk_30;
        switch (type_) {
        case 0:
            if (end) {
                data_020d432c.set(index_);
            } else {
                data_020d432c.remove(index_);
            }
            break;
        case 1:
            if (end) {
                data_020d42ac.set(index_);
            } else {
                data_020d42ac.remove(index_);
            }
            break;
        case 2:
            if (end) {
                data_020d43ac.set(index_);
            } else {
                data_020d43ac.remove(index_);
            }
            break;
        }
        return true;
    }
    return false;
}

__cmd_menu_event_imuru g_cmd_menu_event_imuru;

THUMB void __cmd_dqv_0214ac74::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    int type;
    if (param[0] == 0) {
        type = 1;
    } else {
        type = 2;
    }
    MaterielMenu_WINDOW_MANAGER::getSingleton()->surechigaiStart_ = type;
    data_020d9af0.menuType_ = 0x23;
    data_020d9af0.state_ = 7;
    g_cmnPartyInfo.unk_c0[0] = getPlacementCtrlId();
}

THUMB int __cmd_dqv_0214ac74::isEnd()
{
    return data_020d9af0.state_ == 8;
}

__cmd_dqv_0214ac74 g_cmd_dqv_0214ac74;

THUMB void __cmd_dqv_0214acb8::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    data_020ef2f0.unk_40.unk_1d = param[0];
    MaterielMenu_WINDOW_MANAGER::getSingleton()->titleFlag_ = 1;
    data_020d9af0.menuType_ = 0x2b;
    data_020d9af0.state_ = 7;
}

THUMB int __cmd_dqv_0214acb8::isEnd()
{
    return data_020d9af0.state_ == 8;
}

__cmd_dqv_0214acb8 g_cmd_dqv_0214acb8;
