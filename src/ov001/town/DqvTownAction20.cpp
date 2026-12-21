// Dragon Quest V: not in DQIV. TownPlayerAction's action 20: four map object
// handlers (doors, switches and the like that play when the player stands on
// them); TownActionWalk::update starts the one under the player, the action
// runs it until it is done and then goes on to the action it was given.
#pragma ipa file
#include "main/fld/FLDObject.hpp"
#pragma thumb on
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownStageManager.hpp"

THUMB int DqvTownAction20::setup()
{
    for (int i = 0; i < 5; i++) {
        list_[i] = NULL;
    }
    current_ = 0;
    unk_20.unkfunc_dqv_0212e630(0x59d8, 0x59d8, 0x14, 0x834);
    add(&unk_20);
    unk_b4.unkfunc_dqv_0212e630(0x5208, 0x5243, 0x11, 0x214);
    add(&unk_b4);
    unk_148.unkfunc_dqv_0212e630(0x55f0, 0x560a, 0x15, 0x1c);
    add(&unk_148);
    unk_1e0.unkfunc_dqv_0212e630(0x56b8, 0x56d2, 0x15, 0x419);
    add(&unk_1e0);
    for (int i = 0; i < 5; i++) {
        if (list_[i] != NULL) {
            list_[i]->unkfunc_dqv_0212e314();
        }
    }
    return -1;
}

THUMB void DqvTownAction20::execute()
{
    if (list_[current_] != NULL) {
        list_[current_]->unkVirtual_04();
    }
}

THUMB int DqvTownAction20::update()
{
    if (list_[current_] != NULL && list_[current_]->unkVirtual_08() == 1) {
        return next_;
    }
    return -1;
}

THUMB int DqvTownAction20::unkfunc_dqv_0212e210(int next)
{
    for (int i = 0; i < 5; i++) {
        if (list_[i] != NULL) {
            int ret = list_[i]->unkfunc_dqv_0212e41c();
            if (ret != -1) {
                next_ = next;
                current_ = i;
                return ret;
            }
        }
    }
    return -1;
}

THUMB void DqvTownAction20::add(DqvTownUnk0212e2e4* handler)
{
    for (int i = 0; i < 5; i++) {
        if (list_[i] == NULL) {
            list_[i] = handler;
            return;
        }
    }
}
