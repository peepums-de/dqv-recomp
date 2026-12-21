// Dragon Quest V: from DQIV-DECOMP's src/main/menu/MenuDataCommon.cpp, changed to DQV's (in overlay
// 19; only these tables and look-ups, all of them DQV's message ids; the item message, rura,
// status and surechigai look-ups and the high/low strings are gone. getEquipKind follows in the
// next file, 0x02178d6c)
#include "main/menu/MenuDataCommon.hpp"

using namespace menu;

const RootMenuKindTable       rootMenuKindTable_       = { { 0x00000008, 0x00000002, 0x00000003, 0x00000000, 0x00000004, 0x00000001 } };
const RootMenuNameTable       rootMenuNameTable_       = { { 0xe0000064, 0xe0000065, 0xe0000066, 0xe0000067, 0xe0000068, 0xe0000069 } };
const ItemUseCommandTable     ItemUseCommand_          = { { 0xe00000a1, 0xe00000a2, 0xe00000a3, 0xe00000a4, 0xe00000a5, 0xe00000a6 } };

THUMB int menu::MenuDataCommon::getRootMenuKind(int index)
{
    RootMenuKindTable table = rootMenuKindTable_;
    return table.v[index];
}

THUMB int menu::MenuDataCommon::getRootMenuName(int index)
{
    RootMenuNameTable table = rootMenuNameTable_;
    return table.v[index];
}

THUMB int menu::MenuDataCommon::getItemUseCommand(int index)
{
    ItemUseCommandTable commands = ItemUseCommand_;
    return commands.cmd[index];
}

// DQV: a command's message in one of four menus
THUMB int menu::MenuDataCommon::unkfunc_dqv_ov019_02178c50(int menu, int index)
{
    int message = 0;
    switch (menu) {
    case 0:
        if (index == 0) message = 0xe0000212;
        if (index == 1) message = 0xe0000213;
        if (index == 2) message = 0xe0000214;
        break;
    case 1:
        if (index == 0) message = 0xe000028a;
        if (index == 1) message = 0xe000028b;
        if (index == 2) message = 0xe0000214;
        break;
    case 2:
        if (index == 0) message = 0xe00002a8;
        if (index == 1) message = 0xe00002a9;
        if (index == 2) message = 0xe00002aa;
        if (index == 3) message = 0xe00002ab;
        if (index == 4) message = 0xe00002ac;
        if (index == 5) message = 0xe0000214;
        if (index == 6) message = 0xe000028a;
        break;
    case 3:
        if (index == 0) message = 0xe00002ad;
        if (index == 1) message = 0xe00002ae;
        if (index == 2) message = 0xe00002af;
        if (index == 3) message = 0xe0000214;
        break;
    }
    return message;
}

THUMB void menu::MenuDataCommon::getHighAndLowCommand(int* command, int win)
{
    if (win) {
        int base = 0xe00000aa;
        command[0] = base;
        command[1] = base + 1;
        return;
    }
    int base = 0xe000035f;
    command[0] = base;
    command[1] = base + 1;
}

THUMB void menu::MenuDataCommon::getChurchCommand(int* command, bool extra)
{
    if (extra) {
        int base = 0xe0000259;
        command[0] = base;
        command[1] = base + 1;
        command[2] = base + 2;
        command[3] = base + 3;
        command[4] = 0xe0000214;
        return;
    }
    int base = 0xe0000258;
    command[0] = base;
    command[1] = base + 1;
    command[2] = base + 2;
    command[3] = base + 3;
    command[4] = base + 4;
    command[5] = 0xe0000214;
}
