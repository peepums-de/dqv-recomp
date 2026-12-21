// Dragon Quest V: from DQIV-DECOMP's src/main/window/InputControl.cpp, changed to DQV's
#include "main/window/InputControl.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "ov000/town/TownPlayerManager.hpp"

int window::InputControl::prev_ = window::PHASE_NORMAL;
int window::InputControl::next_ = window::PHASE_NORMAL;

THUMB window::InputControl::InputControl()
{
}

THUMB window::InputControl::~InputControl()
{
}

THUMB void window::InputControl::playerLock(bool flag)
{
    if (g_GlobalDQ4.isPartId(4)) {
        TownPlayerManager::getSingleton()->setLock(flag);
    }
    if (g_GlobalDQ4.isPartId(6)) {
        unkfunc_dqv_ov005_02130e54()->setLock(flag);
    }
}

THUMB bool window::InputControl::isPlayerLock()
{
    if (g_GlobalDQ4.isPartId(4)) {
        return TownPlayerManager::getSingleton()->isLock();
    }
    if (g_GlobalDQ4.isPartId(6)) {
        return unkfunc_dqv_ov005_02130e54()->isLock();
    }
    return true;
}

THUMB void window::InputControl::setupIcon()
{
}
