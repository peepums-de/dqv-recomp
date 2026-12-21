// Dragon Quest V: from DQIV-DECOMP's src/main/part/GameEndPart.cpp, changed to DQV's (Thumb; DqvGlobal fade, its part number, one message)
#include "main/part/GameEndPart.hpp"
#include "main/global/Global.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"

GameEndPart g_GameEndPart;

THUMB GameEndPart::GameEndPart()
{
    type_ = 1;
}

THUMB void GameEndPart::initialize()
{
    data_0209d6cc.fadeIn(30);  // DQIV: g_Global.fadeIn
}

THUMB void GameEndPart::terminate()
{
}

THUMB void GameEndPart::onExecutePart()
{
    if (type_ == 0) {
        return;
    }
    if (!g_TownMenuMessage.isOpen()) {
        g_TownMenuMessage.openMessageForMENU();
        g_TownMenuMessage.addMessage(message_);
    }
    if (nextPart_ == -1) {
        return;
    }
    if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
        g_GlobalDQ4.setNextPartId(nextPart_);
        type_ = 0;
    }
}

THUMB void GameEndPart::onDrawPart()
{
}

THUMB void GameEndPart::onWindowPart()
{
}

THUMB void GameEndPart::onDebugPart()
{
}

THUMB void GameEndPart::setType(int type)
{
    setTypeAndNextPart(type, -1);
}

THUMB void GameEndPart::setTypeAndNextPart(int type, int nextPart)
{
    type_ = type;
    nextPart_ = nextPart;
    switch (type_) {
    case 0:
        message_ = 0;
        break;
    case 1:
        message_ = 0xcb60b;
        break;
    case 2:
        message_ = 0xcb5fa;
        break;
    case 3:
        message_ = 0xcb608;
        break;
    case 4:
        message_ = 0xcb9e5;
        break;
    case 5:
        message_ = 0xcb60e;
        break;
    default:
        message_ = 0;
        break;
    }
}

THUMB void GameEndPart::start(int type)
{
    setType(type);
    g_GlobalDQ4.setNextPartId(0x13);  // DQV: the game end part is 0x13 (DQIV: GAME_END_PART, 4)
}

THUMB void GameEndPart::startWithNextPart(int type, int nextPart)
{
    setTypeAndNextPart(type, nextPart);
    g_GlobalDQ4.setNextPartId(0x13);  // DQV: the game end part is 0x13 (DQIV: GAME_END_PART, 4)
}
