// Dragon Quest V: not in DQIV. Four of the town's materiel menu commands
// (window::ShopMenuControl's menus 0x13, 0x12, 0x14 and 0x2A: menuType_, then
// state_ 7; state_ 8 when the menu has closed) and two script functions for
// the surechigai envoy (the object's picture into the museum, its name into
// the text). The whole file is Thumb, as TownCommand_0214a884.cpp.
#pragma ipa file
#include "ov000/Commands/TownCommand.hpp"
#pragma thumb on
#include "ov000/Commands/TownScriptCommand.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvMuseum.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/status/GameFlag.hpp"
#include "main/text/TextAPI.hpp"
#include "main/window/ShopMenuControl.hpp"

static void setMuseumFlag(int table, int index, int on);

THUMB void __cmd_dqv_021287d0::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    table0_ = param[0];
    index0_ = param[1];
    table1_ = param[2];
    index1_ = param[3];
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setPlayerDirection(ctrl);
    data_020d9af0.menuType_ = 0x13;
    data_020d9af0.state_ = 7;
    g_cmnPartyInfo.unk_c0[0] = ctrl;
}

THUMB int __cmd_dqv_021287d0::isEnd()
{
    if (data_020d9af0.state_ == 8) {
        if (MaterielMenu_WINDOW_MANAGER::getSingleton()->type_ == 1) {
            setMuseumFlag(table0_, index0_, 1);
        } else {
            setMuseumFlag(table0_, index0_, 0);
        }
        if (MaterielMenu_WINDOW_MANAGER::getSingleton()->chapter_ == 1) {
            setMuseumFlag(table1_, index1_, 1);
        } else {
            setMuseumFlag(table1_, index1_, 0);
        }
        MaterielMenu_WINDOW_MANAGER::getSingleton()->type_ = 0;
        MaterielMenu_WINDOW_MANAGER::getSingleton()->chapter_ = 0;
        return true;
    }
    return false;
}

__cmd_dqv_021287d0 g_cmd_dqv_021287d0;

THUMB void __cmd_dqv_02128870::initialize(char* scriptParam)
{
    int ctrl = getPlacementCtrlId();
    TownCharacterManager::getSingleton()->setPlayerDirection(ctrl);
    data_020d9af0.menuType_ = 0x12;
    data_020d9af0.state_ = 7;
    g_cmnPartyInfo.unk_c0[0] = ctrl;
}

THUMB int __cmd_dqv_02128870::isEnd()
{
    return data_020d9af0.state_ == 8;
}

__cmd_dqv_02128870 g_cmd_dqv_02128870;

THUMB void __cmd_dqv_021288b0::initialize(char* scriptParam)
{
    int ctrl = getPlacementCtrlId();
    data_020d9af0.menuType_ = 0x14;
    data_020d9af0.state_ = 7;
    MaterielMenu_WINDOW_MANAGER::getSingleton()->titleFlag_ = 1;
    g_cmnPartyInfo.unk_c0[0] = ctrl;
}

THUMB int __cmd_dqv_021288b0::isEnd()
{
    if (data_020d9af0.state_ == 8) {
        MaterielMenu_WINDOW_MANAGER::getSingleton()->titleFlag_ = 0;
        return true;
    }
    return false;
}

__cmd_dqv_021288b0 g_cmd_dqv_021288b0;

// the flag tables of __cmd_menu_event_imuru
static THUMB void setMuseumFlag(int table, int index, int on)
{
    switch (table) {
    case 0:
        if (on) {
            data_020d432c.set(index);
        } else {
            data_020d432c.remove(index);
        }
        break;
    case 1:
        if (on) {
            data_020d42ac.set(index);
        } else {
            data_020d42ac.remove(index);
        }
        break;
    case 2:
        if (on) {
            data_020d43ac.set(index);
        } else {
            data_020d43ac.remove(index);
        }
        break;
    }
}

THUMB void __cmd_dqv_02128950::initialize(char* scriptParam)
{
    data_020d9af0.menuType_ = 0x2a;
    data_020d9af0.state_ = 7;
}

THUMB int __cmd_dqv_02128950::isEnd()
{
    if (data_020d9af0.state_ == 8) {
        MaterielMenu_WINDOW_MANAGER::getSingleton()->titleFlag_ = 0;
        return true;
    }
    return false;
}

__cmd_dqv_02128950 g_cmd_dqv_02128950;

// the envoy's object's picture into the museum
THUMB int cmd_dqv_02128980(int* param)
{
    SurechigaiData::load();
    data_020f0ed8.unkfunc_dqv_0204295c(0x381f, SurechigaiData::getModel(data_020f0ed8.myEnvoy_.unk_0c));
    SurechigaiData::unload();
    return 1;
}

// the envoy's name as the text's user string 0
THUMB int cmd_dqv_021289cc(int* param)
{
    TextAPI::setUserString(0, (char*)data_020f0ed8.myEnvoy_.name_);
    TextAPI::setMACRO0(0x8f, 0xd0000000, 0);
    return 1;
}
