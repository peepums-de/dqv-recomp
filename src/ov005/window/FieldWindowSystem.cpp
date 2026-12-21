// Dragon Quest V: from DQIV-DECOMP's src/ov001/window/FieldWindowSystem.cpp, changed to DQV's
// (Thumb, in the world map overlay ov005): no command window and no image map
// of its own (FieldSystem keeps the FieldImageMap); the messages go through
// window::g_MessageControl, and opening one sets message_enable_
#include "ov001/window/FieldWindowSystem.hpp"
#include "main/window/MessageControl.hpp"

THUMB FieldWindowSystem::FieldWindowSystem()
{
}

THUMB FieldWindowSystem* FieldWindowSystem::getSingleton()
{
    static FieldWindowSystem m_singleton;
    return &m_singleton;
}

THUMB void FieldWindowSystem::initialize()
{
    message_enable_ = 0;
}

THUMB void FieldWindowSystem::terminate()
{
}

THUMB void FieldWindowSystem::execute()
{
}

THUMB void FieldWindowSystem::draw()
{
}

THUMB void FieldWindowSystem::openMessage(int index, int count)
{
    message_enable_ = 1;
    window::g_MessageControl.openMessage(index, count);
}

THUMB void FieldWindowSystem::addCommonMessage(int index)
{
    window::g_MessageControl.addCommonMessage(index);
}

THUMB void FieldWindowSystem::openCommonMessage()
{
    message_enable_ = 1;
    window::g_MessageControl.openCommonMessage();
}
