// Dragon Quest V: naming a party member (overlay 19, DQV's own; the name is ours)
#include "ov019/DqvMemberNameMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MaterielMenu_NameEdit.hpp"
#include "main/status/MemberStore.hpp"
#include "main/text/DqvNameCheck.hpp"

extern MaterielMenu_NameEdit data_ov019_02185b98;   // the name entry

THUMB void DqvMemberNameMenu::menuSetup()
{
    if (!data_ov019_02185b98.isOpen()) {
        data_ov019_02185b98.open();
        data_ov019_02185b98.clearName();
        data_ov019_02185b98.keepOnEmptyCancel_ = 1;
    }
    data_ov019_02185b98.inputType_ = MaterielMenu_NameEdit::TYPE_NAME_EDIT;
    member_ = 13;
}

THUMB void DqvMemberNameMenu::menuExecute()
{
}

THUMB void DqvMemberNameMenu::menuDraw()
{
}

THUMB void DqvMemberNameMenu::menuUpdate()
{
    if (g_TownMenuMessage.isOpen()) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
            if (!data_ov019_02185b98.isOpen()) {
                data_ov019_02185b98.open();
            }
        }
        return;
    }
    switch (g_nameEditState) {
    case 3:
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(0xcb5f3);
        break;
    case 4:
        // a name the game refuses
        if (isDefaultName(data_ov019_02185b98.getNameUTF8()) == 1
            || isRepeatedChar(data_ov019_02185b98.getNameUTF8()) == 1
            || isNameUsed(data_ov019_02185b98.getNameUTF8()) == 1) {
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessage(0xcb5f3);
            return;
        }
        if (member_ == 13) {
            g_MemberStore[13].setName(data_ov019_02185b98.getNameUTF8());
        } else {
            g_MemberStore[14].setName(data_ov019_02185b98.getNameUTF8());
        }
        close();
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
        break;
    case 2:
        data_ov019_02185b98.open();
        break;
    case 0:
    case 1:
        break;
    }
}

THUMB void DqvMemberNameMenu::setMember(int member)
{
    member_ = member;
    data_ov019_02185b98.unkfunc_dqv_0202ac30(g_MemberStore[member].name_);
}
