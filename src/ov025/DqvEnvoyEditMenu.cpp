// Dragon Quest V: the tag mode envoy's name and greeting (overlay 25, DQV's own; the names are ours)
#include "ov025/DqvSurechigaiMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MaterielMenu_NameEdit.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/text/TextAPI.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvMuseum.hpp"
#include "main/data/LevelData.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
void unkfunc_dqv_ov019_0217c4e4(int open, int kind, int envoy);    // draws the envoy
extern MaterielMenu_NameEdit data_ov019_02185b98;   // the name entry

THUMB void DqvEnvoyEditMenu::menuSetup()
{
    setPartyMode(1);
    data_020ef2f0.unk_10 = 0;
    fromMenu_ = MaterielMenu_WINDOW_MANAGER::getSingleton()->titleFlag_;
    envoy_ = SurechigaiData::get(data_020f0ed8.myEnvoy_.unk_0c)->unk_00;
    for (int i = 0; i < 0x88; i++) {
        text_[i] = 0;
    }
    talking_ = 0;
    mode_ = 0;
    data_ov019_02185b98.open();
    data_ov019_02185b98.clearName();
    if (kind_ == 0) {
        data_ov019_02185b98.setTownNameMode();
        data_ov019_02185b98.unkfunc_dqv_0202ac30((const char*)data_020f0ed8.myEnvoy_.name_);
        return;
    }
    data_ov019_02185b98.setMessageMode();
    data_ov019_02185b98.unkfunc_dqv_0202ac30((const char*)data_020f0ed8.myEnvoy_.comment_);
    dss::strcpy_s(text_, sizeof(text_), (const char*)data_020f0ed8.myEnvoy_.comment_);
}

THUMB void DqvEnvoyEditMenu::menuDraw()
{
    setPartyMode(1);
    if (talking_ == 0) {
        unkfunc_dqv_ov019_0217c4e4(g_TownMenuMessage.isOpen(), kind_, envoy_);
    }
}

THUMB void DqvEnvoyEditMenu::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            selectYes();
        } else if (g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            selectNo();
        }
        talking_ = 0;
        return;
    }
    switch (g_nameEditState) {
    case 0:
    case 1:
        break;
    case 3:
        talking_ = 1;
        if (fromMenu_ == 1) {
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessage(0xcc5b4);
            return;
        }
        cmn::g_talkSound.setOrderMessage(cmn::TalkSoundManager::MESSAGESOUND_NONE);
        cmn::g_talkSound.setMessageSound(1, -1);
        g_TownMenuMessage.openMessageForTALK();
        if (kind_ == 0) {
            g_TownMenuMessage.addMessage(0xcc5ab);
        } else {
            g_TownMenuMessage.addMessage(0xcc5b4);
        }
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(g_cmnPartyInfo.unk_c0[0]));
        break;
    case 4:
        if (kind_ == 0) {
            data_020f0ed8.myEnvoy_.setName(data_ov019_02185b98.getNameUTF8());
            close();
            data_ov019_02185900.open();
            if (fromMenu_ == 0 && MaterielMenu_WINDOW_MANAGER::getSingleton()->menuType_ != 0x12) {
                data_ov019_02185900.byTalk_ = 1;
            }
        } else if (kind_ == 1) {
            data_020f0ed8.myEnvoy_.setText(data_ov019_02185b98.getNameUTF8());
            TextAPI::setUserString(0, (char*)data_020f0ed8.myEnvoy_.name_);
            TextAPI::setMACRO0(0x8f, 0xd0000000, 0);
            if (fromMenu_ == 1) {
                g_TownMenuMessage.openMessageForMENU();
                g_TownMenuMessage.addMessage(0xcc5cd);
            } else {
                g_TownMenuMessage.openMessageForTALK();
                g_TownMenuMessage.addMessage(0xcc5b6);
            }
            g_TownMenuMessage.setYesNo();
            mode_ = 6;
        }
        break;
    case 2:
        if (fromMenu_ == 1) {
            g_TownMenuMessage.openMessageForMENU();
            TextAPI::setUserString(0, (char*)data_020f0ed8.myEnvoy_.name_);
            TextAPI::setMACRO0(0x8f, 0xd0000000, 0);
            g_TownMenuMessage.addMessage(0xcc5d0);
            kind_ = 2;
            mode_ = 9;
        } else {
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(0xcc5b1);
            kind_ = 0;
            mode_ = 2;
        }
        break;
    }
}

THUMB void DqvEnvoyEditMenu::selectYes()
{
    switch (mode_) {
    case 0:
        data_ov019_02185b98.open();
        data_ov019_02185b98.clearName();
        if (kind_ == 0) {
            data_ov019_02185b98.setTownNameMode();
            data_ov019_02185b98.unkfunc_dqv_0202ac30((const char*)data_020f0ed8.myEnvoy_.name_);
            return;
        }
        data_ov019_02185b98.setMessageMode();
        data_020f0ed8.myEnvoy_.setText(text_);
        data_ov019_02185b98.unkfunc_dqv_0202ac30((const char*)data_020f0ed8.myEnvoy_.comment_);
        break;
    case 2:
        data_020f0ed8.unkfunc_dqv_02042568();
        close();
        data_ov019_021854d4.open();
        if (fromMenu_ == 0 && MaterielMenu_WINDOW_MANAGER::getSingleton()->menuType_ != 0x12) {
            data_ov019_021854d4.byTalk_ = 1;
        }
        break;
    case 6:
        if (fromMenu_ == 1) {
            TextAPI::setUserString(0, (char*)data_020f0ed8.myEnvoy_.name_);
            TextAPI::setMACRO0(0x8f, 0xd0000000, 0);
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessage(0xcc5ce);
        } else {
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(0xcc5b7);
            data_020f0ed8.myEnvoy_.enable_ = 1;
        }
        kind_ = 2;
        mode_ = 9;
        break;
    case 9: {
        int done = fromMenu_ == 0 ? 1 : 0;
        MaterielMenu_WINDOW_MANAGER::getSingleton()->chapter_ = done;
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    }
    }
}

THUMB void DqvEnvoyEditMenu::selectNo()
{
    if (mode_ == 6) {
        if (fromMenu_ == 1) {
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessage(0xcc5c8);
        } else {
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(0xcc5ba);
        }
        mode_ = 0;
    }
}

ARM void DqvEnvoyEditMenu::menuExecute()
{
}
