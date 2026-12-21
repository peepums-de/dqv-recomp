// Dragon Quest V: from DQIV-DECOMP's src/ov000/town/TownWindowSystem.cpp, changed to DQV's
// DQV has no command window here: the messages go through MenuAPI and
// window::g_MessageControl and opening one sets town_message_. The image
// map is run by a part TownSystem keeps (DqvTownUnk02148e10) with the map
// control in main (data_020dc02c); the shop list's map is elsewhere.
#pragma ipa file
#include "ov000/town/TownWindowSystem.hpp"
#include "ov000/town/TownImageMap.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/window/MapControl.hpp"
#include "main/window/MessageControl.hpp"

static TownImageMap imageMap;

THUMB TownWindowSystem::TownWindowSystem()
{
    unk_00 = 0;
}

THUMB TownWindowSystem* TownWindowSystem::getSingleton()
{
    static TownWindowSystem m_singleton;
    return &m_singleton;
}

THUMB void TownWindowSystem::initialize()
{
    town_message_ = 0;
}

THUMB void TownWindowSystem::terminate()
{
}

THUMB void TownWindowSystem::unkfunc_dqv_02148d18(int index, int count)
{
    town_message_ = 1;
    MenuAPI::openMessage(index, count);
}

THUMB void TownWindowSystem::unkfunc_dqv_02148d28()
{
    window::g_MessageControl.openCommonMessage();
    town_message_ = 1;
}

THUMB void TownWindowSystem::openMessage(int index, int count)
{
    town_message_ = 1;
    MenuAPI::openMenu(&g_TownMenuMessage);
    MenuAPI::openMessageWindowMenu();
    for (int i = 0; i < count; i++) {
        addCommonMessage(index + i);
    }
}

THUMB void TownWindowSystem::unkfunc_dqv_02148d6c(int index, int count)
{
    town_message_ = 1;
    MenuAPI::openMessage(index, count);
}

THUMB void TownWindowSystem::openCommonMessage()
{
    MenuAPI::openMenu(&g_TownMenuMessage);
    MenuAPI::openMessageWindowMenu();
    town_message_ = 1;
}

THUMB void TownWindowSystem::unkfunc_dqv_02148d94()
{
    window::g_MessageControl.openCommonMessage();
    town_message_ = 1;
}

THUMB void TownWindowSystem::addCommonMessage(int index)
{
    window::g_MessageControl.addCommonMessage(index);
}

THUMB void TownWindowSystem::serialCommonMessage(int index)
{
    window::g_MessageControl.addMessageSerial(index);
    town_message_ = 1;
}

THUMB void TownWindowSystem::waitCommonMessage()
{
    window::g_MessageControl.waitCommonMessage();
}

THUMB void TownWindowSystem::clearCommonMessage()
{
    window::g_MessageControl.clearCommonMessage();
}

THUMB int TownWindowSystem::unkfunc_dqv_02148dec()
{
    return town_message_;
}

THUMB bool TownWindowSystem::isOpen()
{
    return window::g_MessageControl.state_ != window::MessageControl::CLOSED;
}

THUMB void TownWindowSystem::unkfunc_dqv_02148e04(int flag)
{
    town_message_ = flag;
}

THUMB bool TownWindowSystem::isWait()
{
    return MenuAPI::isWaitMessage();
}

THUMB DqvTownUnk02148e10::DqvTownUnk02148e10()
{
}

THUMB DqvTownUnk02148e10::~DqvTownUnk02148e10()
{
}

THUMB void DqvTownUnk02148e10::initialize()
{
    data_020dc02c.registImageMap(&imageMap);
    imageMap.initialize();
    imageMap.calcTargetPos();
}

THUMB void DqvTownUnk02148e10::terminate()
{
    imageMap.exitFloor();
    imageMap.cleanup();
}

THUMB void DqvTownUnk02148e10::execute()
{
    imageMap.execute();
    data_020dc02c.execute();
}

THUMB void DqvTownUnk02148e10::draw()
{
    imageMap.draw();
}
