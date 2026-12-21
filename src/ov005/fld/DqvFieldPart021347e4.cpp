// Dragon Quest V: not in DQIV. The world map's part 1 (Thumb, ov005): the trigger
// list, filled with the world map's 18 triggers by priority (the encounter
// first, the menu request 4 last but one) and run each frame. Starting, it
// lets parts 1 and 10 run and holds 3-7 and 9 (the triggers' events start them).
#pragma ipa file
#include "ov005/fld/FieldParts.hpp"
#include "main/data/DataObject.hpp"

THUMB DqvFieldPart021347e4::DqvFieldPart021347e4()
{
}

THUMB DqvFieldPart021347e4::~DqvFieldPart021347e4()
{
}

THUMB void DqvFieldPart021347e4::initialize()
{
    list_.clear();
    list_.set(&screenEffect_, 1);
    list_.set(&encount_, 13);
    list_.set(&partChange_, 0);
    list_.set(&message_, 2);
    list_.set(&move_, 7);
    list_.set(&part9_, 9);
    list_.set(&screenChange_, 6);
    list_.set(&buttonX_, 14);
    list_.set(&menuRequest_, 4);
    list_.set(&buttonB_, 16);
    list_.set(&unk_12c, 17);
    list_.set(&unk_130, 5);
    list_.set(&buttonA_, 15);
    list_.set(&status_, 12);
    list_.set(&buttonY_, 10);
    list_.set(&unk_150, 11);
    list_.set(&menuRequest4_, 3);
    list_.set(&partChange2_, 8);
    list_.current_ = 17;
    DqvPartManager::getSingleton()->setExecEnable(1, 1);
    DqvPartManager::getSingleton()->setExecEnable(5, 0);
    DqvPartManager::getSingleton()->setExecEnable(4, 0);
    DqvPartManager::getSingleton()->setExecEnable(3, 0);
    DqvPartManager::getSingleton()->setExecEnable(6, 0);
    DqvPartManager::getSingleton()->setExecEnable(7, 0);
    DqvPartManager::getSingleton()->setExecEnable(9, 0);
    DqvPartManager::getSingleton()->setExecEnable(10, 1);
}

THUMB void DqvFieldPart021347e4::terminate()
{
}

THUMB void DqvFieldPart021347e4::execute()
{
    list_.execute();
}

THUMB void DqvFieldPart021347e4::draw()
{
}

// DQV: not used by any code (its static initializer is ARM)
ARM
DataObject data_ov005_0216d958;
