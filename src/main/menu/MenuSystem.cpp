// Dragon Quest V: from DQIV-DECOMP's src/main/menu/MenuSystem.cpp, changed to DQV's (Thumb)
#include "main/menu/MenuSystem.hpp"
#include "main/menu/MenuIconData.hpp"
#include "main/menu/MenuManager.hpp"

THUMB void loadMenuSystemFiles()
{
    loadMenuIconFiles();
}

THUMB void initMenuSystem()
{
    initMenuMsgSystem();
    MenuManager::setup();
}

THUMB void startMenuSystem()
{
    setupMenuDisplays();
    initMenuBg();
}

THUMB void endMenuSystem()
{
}

THUMB void updateMenuSystem()
{
    updateMenuDisplays();
    updateMenuBg();
}

THUMB void executeMenuSystem()
{
    MenuManager::execute();
    executeMenuDisplays();
    executeMenuBg();
}

THUMB void drawMenuSystem()
{
    drawMenuDisplays();
    transferMenuBg();
}
