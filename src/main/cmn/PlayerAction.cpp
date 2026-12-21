// Dragon Quest V: from DQIV-DECOMP's src/main/cmn/PlayerAction.cpp, changed to DQV's
// (Thumb)
#include "main/cmn/PlayerAction.hpp"

THUMB cmn::PlayerAction::PlayerAction()
{
}

THUMB cmn::PlayerAction::~PlayerAction()
{
}

THUMB void cmn::PlayerAction::unkfunc_02030f80()
{
}

THUMB void cmn::PlayerAction::unkfunc_02030f84()
{
}

THUMB void cmn::PlayerAction::inputPad(int padDir)
{
    padInput_ = 1;
    dirInput_ = padDir << 13;
}

THUMB void cmn::PlayerAction::inputClear()
{
    padInput_ = 0;
}
