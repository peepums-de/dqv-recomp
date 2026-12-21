// Dragon Quest V: naming the hero (overlay 19, DQV's own; the name is ours)
#include "ov019/DqvHeroNameMenu.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenu_NameEdit.hpp"
#include "main/status/MemberStore.hpp"
#include "main/text/DqvNameCheck.hpp"
#include "ov016/MaterielMenu_LOAD/MaterielMenu_LOAD.hpp"

extern MaterielMenu_NameEdit data_ov019_02185b98;   // the name entry

THUMB void DqvHeroNameMenu::menuSetup()
{
    if (!data_ov019_02185b98.isOpen()) {
        data_ov019_02185b98.open();
        data_ov019_02185b98.clearName();
    }
    data_ov019_02185b98.inputType_ = MaterielMenu_NameEdit::TYPE_NAME_EDIT;
}

THUMB void DqvHeroNameMenu::menuExecute()
{
}

THUMB void DqvHeroNameMenu::menuDraw()
{
}

THUMB void DqvHeroNameMenu::menuUpdate()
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
            || isRepeatedChar(data_ov019_02185b98.getNameUTF8()) == 1) {
            g_TownMenuMessage.openMessageForMENU();
            g_TownMenuMessage.addMessage(0xcb5f3);
            return;
        }
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessageNOWAIT(0xcb5f7);
        g_TownMenuMessage.addMessageWAITKEY();
        g_MemberStore[1].setName(data_ov019_02185b98.getNameUTF8());
        gMaterielMenu_LOAD.open();
        gMaterielMenu_LOAD.changeStatus(MaterielMenu_LOAD::LOAD_WRITECHECK);
        close();
        break;
    case 2:
        gMaterielMenu_LOAD.open();
        gMaterielMenu_LOAD.changeStatus(MaterielMenu_LOAD::LOAD_MODESELECT);
        close();
        break;
    case 0:
    case 1:
        break;
    }
}
