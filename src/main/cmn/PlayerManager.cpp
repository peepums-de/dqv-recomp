// Dragon Quest V: from DQIV-DECOMP's src/main/cmn/PlayerManager.cpp, changed to DQV's
// (Thumb). DQV's manager holds the script move and the town's list of map
// objects that can be searched; the command statics, initLock, getLockCount
// and the command functions are gone.
#include "main/cmn/PlayerManager.hpp"

int cmn::PlayerManager::locked_;

THUMB cmn::PlayerManager::PlayerManager() : flagMapLink_(0), charaColl_(1)
{
    scriptMove_.unkfunc_dqv_02029eac();
    unk_a0 = 0;
}

THUMB cmn::PlayerManager::~PlayerManager()
{
}

THUMB void cmn::PlayerManager::setLock(int flag)
{
    if (flag != 0) {
        ++locked_;
        return;
    }
    --locked_;
}

THUMB bool cmn::PlayerManager::isLock()
{
    return locked_ != 0;
}

// DQV: adds a map object to the searchable list (once; to the first free slot)
THUMB void cmn::PlayerManager::unkfunc_dqv_0201420c(int uid)
{
    int free = -1;
    int i;

    for (i = 0; i < 16; i++) {
        if (uid == unk_60[i]) {
            return;
        }
        if (unk_60[i] == 0 && free == -1) {
            free = i;
        }
    }
    if (free != -1) {
        unk_60[free] = uid;
    }
}

// DQV: takes a map object off the searchable list
THUMB void cmn::PlayerManager::unkfunc_dqv_02014244(int uid)
{
    int i;

    for (i = 0; i < 16; i++) {
        if (uid == unk_60[i]) {
            unk_60[i] = 0;
            return;
        }
    }
}

THUMB void cmn::PlayerManager::unkVirtual_18()
{
}
