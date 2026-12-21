// Dragon Quest V: from DQIV-DECOMP's src/main/menu/MenuInstances.cpp, changed to DQV's
// (the town menu's place holds DqvMessageQueueMenu, DQV's message queue)
#pragma ipa file
#include "main/menu/CommonMenu_APITEST.hpp"
#include "main/menu/CommonMenu_YESNO.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/DqvMessageQueueMenu.hpp"

#pragma thumb on

CommonMenu_APITEST g_CommonMenuApiTest;
CommonMenu_YESNO g_CommonMenuYesNo;
TownMenu_MESSAGE g_TownMenuMessage;
DqvMessageQueueMenu data_020a2c3c;
