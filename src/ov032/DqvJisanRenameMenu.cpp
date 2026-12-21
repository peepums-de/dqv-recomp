// Dragon Quest V: the monster keeper renames a party member (overlay 32, DQV's own; the names are ours)
#include "ov032/DqvJisanMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MaterielMenu_NameEdit.hpp"
#include "main/text/TextAPI.hpp"
#include "main/text/DqvNameCheck.hpp"
#include "main/status/MemberStore.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"
#include "ov000/town/TownStageManager.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" MemberStore* getPartyMemberStore(int member);  // DQV: the member's saved record
extern "C" const char* getSackName();         // DQV: the hero's name
extern "C" void setSackName(const char* name);    // DQV: sets the hero's name
extern MaterielMenu_NameEdit data_ov019_02185b98;   // the name entry
void drawNameEntryMemberIcon(int member, int y);     // draws the member


THUMB void DqvJisanRenameMenu::menuSetup()
{
    setPartyMode(4);
    data_020ef2f0.unk_10 = 1;
    mode_ = 0;
    int member = unkfunc_dqv_ov019_0217c5ac()->member_;
    chara_ = 0;
    if (member != -1) {
        chara_ = getPartyMemberIndex(member);
    }
    if (data_020ef2f0.unk_14 != 0) {
        data_020ef2f0.unk_18 = 0;
        data_020ef2f0.unk_14 = 0;
        if (data_020ef2f0.unk_40.unk_10 == -1) {
            chara_ = 0;
        } else {
            chara_ = getPartyMemberIndex(data_020ef2f0.unk_40.unk_10);
        }
        setCharaMacro();
        TextAPI::setMACRO0(0x7f, 0xd0000000, 0);
        showMessage(0x43, 0x44, 0x46, 1);
        mode_ = 2;
        if (data_020ef2f0.unk_40.unk_10 == -1) {
            setSackName(data_ov019_02185b98.getNameUTF8());
            getSack()->unk_448 = 1;
        } else {
            getPartyMemberStore(data_020ef2f0.unk_40.unk_10)->setName(data_ov019_02185b98.getNameUTF8());
            getPartyMemberStore(data_020ef2f0.unk_40.unk_10)->unk_110 = 1;
        }
        data_020ef2f0.unk_40.unk_10 = 0;
        return;
    }
    data_ov019_02185b98.open();
    data_ov019_02185b98.clearName();
    if (member == -1) {
        data_ov019_02185b98.unkfunc_dqv_0202ac30(getSackName());
        return;
    }
    data_ov019_02185b98.unkfunc_dqv_0202ac30(getPartyMemberStore(member)->name_);
}

THUMB void DqvJisanRenameMenu::menuDraw()
{
    if (g_TownMenuMessage.isOpen() != 1) {
        setPartyMode(4);
        drawNameEntryMemberIcon(unkfunc_dqv_ov019_0217c5ac()->member_, 0);
    }
}

THUMB void DqvJisanRenameMenu::menuUpdate()
{
    setPartyMode(4);
    if (g_TownMenuMessage.isOpen() == 1) {
        if (g_TownMenuMessage.stat_ == MENUBASE_STAT_OK) {
            g_TownMenuMessage.close();
            selectYes();
        } else if (g_TownMenuMessage.stat_ == MENUBASE_STAT_CANCEL) {
            g_TownMenuMessage.close();
            selectNo();
        }
        return;
    }
    switch (g_nameEditState) {
    case 0:
    case 1:
        break;
    case 3:
        TextAPI::setUserString(0, (char*)data_ov019_02185b98.getNameUTF8());
        TextAPI::setMACRO0(0x7f, 0xd0000000, 0);
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(getMessage(0x39), getMessage(0x45));
        g_TownMenuMessage.setYesNo();
        mode_ = 1;
        break;
    case 4: {
        TextAPI::setUserString(0, (char*)data_ov019_02185b98.getNameUTF8());
        setCharaMacro();
        TextAPI::setMACRO0(0x7f, 0xd0000000, 0);
        int member = unkfunc_dqv_ov019_0217c5ac()->member_;
        char name[25];
        for (int i = 0; i < 25; i++) {
            name[i] = 0;
        }
        if (member == -1) {
            dss::strcpy_s(name, sizeof(name), getSackName());
        } else {
            dss::strcpy_s(name, sizeof(name), getPartyMemberStore(member)->name_);
        }
        if (dss::strcmp(name, data_ov019_02185b98.getNameUTF8()) == 0) {
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(getMessage(0x38), getMessage(0x46));
            g_TownMenuMessage.setYesNo();
            mode_ = 2;
            return;
        }
        if (isDefaultName(data_ov019_02185b98.getNameUTF8()) == 1) {
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(getMessage(0x39), getMessage(0x45));
            g_TownMenuMessage.setYesNo();
            mode_ = 1;
            return;
        }
        if (isNameUsed(data_ov019_02185b98.getNameUTF8()) == 1) {
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(getMessage(0x3a), getMessage(0x45));
            g_TownMenuMessage.setYesNo();
            mode_ = 1;
            return;
        }
        if (isRepeatedChar(data_ov019_02185b98.getNameUTF8()) == 1) {
            g_TownMenuMessage.openMessageForTALK();
            g_TownMenuMessage.addMessage(getMessage(0x3c));
            g_TownMenuMessage.setYesNo();
            mode_ = 4;
            return;
        }
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(getMessage(0x3f));
        g_TownMenuMessage.setYesNo();
        mode_ = 6;
        break;
    }
    case 2:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(getMessage(0x38), getMessage(0x46));
        g_TownMenuMessage.setYesNo();
        mode_ = 2;
        break;
    }
}

THUMB void DqvJisanRenameMenu::selectYes()
{
    switch (mode_) {
    case 0:
        break;
    case 1: {
        int member = unkfunc_dqv_ov019_0217c5ac()->member_;
        data_ov019_02185b98.open();
        data_ov019_02185b98.clearName();
        if (member == -1) {
            data_ov019_02185b98.unkfunc_dqv_0202ac30(getSackName());
            return;
        }
        data_ov019_02185b98.unkfunc_dqv_0202ac30(getPartyMemberStore(member)->name_);
        break;
    }
    case 2:
        close();
        data_ov019_0218628c.open();
        break;
    case 3:
    case 4:
    case 5:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(getMessage(0x41));
        g_TownMenuMessage.setYesNo();
        mode_ = 7;
        break;
    case 6: {
        setCharaMacro();
        TextAPI::setMACRO0(0x7f, 0xd0000000, 0);
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(getMessage(0x40), getMessage(0x46));
        g_TownMenuMessage.setYesNo();
        mode_ = 2;
        int member = unkfunc_dqv_ov019_0217c5ac()->member_;
        if (member == -1) {
            setSackName(data_ov019_02185b98.getNameUTF8());
            return;
        }
        getPartyMemberStore(member)->setName(data_ov019_02185b98.getNameUTF8());
        break;
    }
    case 7:
        setCharaMacro();
        TextAPI::setMACRO0(0x7f, 0xd0000000, 0);
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(getMessage(0x42));
        mode_ = 8;
        break;
    case 8:
        close();
        data_020ef2f0.unk_18 = 7;
        data_020ef2f0.unk_14 = 3;
        data_020ef2f0.unk_3c = 1;
        data_020ef2f0.unk_40.unk_10 = unkfunc_dqv_ov019_0217c5ac()->member_;
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        unkfunc_dqv_02128074()->unkfunc_dqv_021280b0();
        break;
    case 9:
        break;
    }
}

THUMB void DqvJisanRenameMenu::selectNo()
{
    switch (mode_) {
    case 0:
        break;
    case 1:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(getMessage(0x46));
        g_TownMenuMessage.setYesNo();
        mode_ = 2;
        break;
    case 2:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessageNOWAIT(getMessage(0x48));
        g_TownMenuMessage.addMessageWAITKEY();
        close();
        data_ov019_021850c4.command_ = 4;
        data_ov019_021850c4.open();
        break;
    case 3:
    case 6:
    case 7:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(getMessage(0x45));
        g_TownMenuMessage.setYesNo();
        mode_ = 1;
        break;
    case 4:
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(getMessage(0x3d));
        g_TownMenuMessage.setYesNo();
        mode_ = 5;
        break;
    case 5:
        setCharaMacro();
        g_TownMenuMessage.openMessageForTALK();
        g_TownMenuMessage.addMessage(getMessage(0x3e));
        mode_ = 1;
        break;
    case 8:
    case 9:
        break;
    }
}

THUMB void DqvJisanRenameMenu::setCharaMacro()
{
    if (chara_ == 0) {
        TextAPI::setMACRO0(0x12, 0x50000000, 0x24e);
        return;
    }
    TextAPI::setMACRO0(0x12, 0x50000000, chara_);
}

THUMB int DqvJisanRenameMenu::getMessage(int index)
{
    return JisanMessageData::get(index)->message_;
}

THUMB void DqvJisanRenameMenu::showMessage(int message1, int message2, int message3, int yesNo)
{
    g_TownMenuMessage.openMessageForTALK();
    g_TownMenuMessage.addMessage(getMessage(message1));
    if (message2 != 0) {
        g_TownMenuMessage.addMessage(getMessage(message2));
    }
    if (message3 != 0) {
        g_TownMenuMessage.addMessage(getMessage(message3));
    }
    if (yesNo == 1) {
        g_TownMenuMessage.setYesNo();
    }
}

ARM void DqvJisanRenameMenu::menuExecute()
{
}
