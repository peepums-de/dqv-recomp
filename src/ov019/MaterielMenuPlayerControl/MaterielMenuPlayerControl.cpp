// Dragon Quest V: from DQIV-DECOMP's src/ov016/MaterielMenuPlayerControl/MaterielMenuPlayerControl.cpp, changed to DQV's
// DQV: the class is DqvMaterielMenuState (names not known yet); allClear
// starts with DqvMenuSelection's clear and keeps the page and the church's
// command count.
#include "main/menu/MaterielMenuWindowManager.hpp"

THUMB DqvMaterielMenuState* unkfunc_dqv_ov019_0217c5ac()
{
    static DqvMaterielMenuState playerControl;
    return &playerControl;
}

THUMB void DqvMaterielMenuState::unkfunc_dqv_ov019_0217c5b4()
{
    unkfunc_dqv_ov019_0217d800();
    page_ = 0;
    churchCommandNum_ = 0;
}
