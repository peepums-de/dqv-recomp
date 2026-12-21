// Dragon Quest V: not in DQIV (name not known). A 3x3 sliding block puzzle
// (include/ov000/town/DqvTownUnk02152b9c.hpp): the player steps on the push surface
// (type 0x12) next to a block, walks onto it, and the block slides into the hole with
// the party. The blocks' places are kept in DqvStageFlags.
#include "ov000/town/DqvTownUnk02152b9c.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownFurnitureControl.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/sound/SoundManager.hpp"

static const unsigned char s_order[3][3] = {
    { 1, 4, 7 },
    { 2, 5, 0 },
    { 3, 6, 8 },
};

THUMB DqvTownUnk0214da98::DqvTownUnk0214da98()
{
    enable_ = 0;
}

THUMB DqvTownUnk0214da98::~DqvTownUnk0214da98()
{
}

THUMB void DqvTownUnk0214da98::reset()
{
    for (int x = 0; x < 3; x++) {
        for (int z = 0; z < 3; z++) {
            data_020d4478.unkfunc_dqv_02032410(s_order[x][z], x, z);
        }
    }
    setup();
}

THUMB void DqvTownUnk0214da98::setup()
{
    frame_ = 0x5a;
    state_ = 0;
    moveId_ = -1;
    enable_ = 1;
    dir_ = 0;
    block_ = -1;
    for (int x = 0; x < 3; x++) {
        for (int z = 0; z < 3; z++) {
            placeBlock(data_020d4478.unkfunc_dqv_02032400(x, z), x, z);
        }
    }
}

// the block's offsets held in dx and dz: with (x - i) written twice, move's address
// was taken after the row's offset (docs/DECOMP.md, found by the permuter)
THUMB void DqvTownUnk0214da98::placeBlock(int block, int x, int z)
{
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (block == s_order[i][j]) {
                dss::Fix32Vector3 pos = TownStageManager::getSingleton()->getMapUidPos(block + 500);
                dss::Fix32Vector3 move(0, 0, 0);
                int dx = x - i;
                int dz = z - j;
                pos.vx.value += dx * 0x8000;
                pos.vz.value += dz * 0x8000;
                move.vx.value += dx * 0x8000;
                move.vz.value += dz * 0x8000;
                TownStageManager::getSingleton()->collAddPolyPosByMapUid(block + 510, move);
                TownStageManager::getSingleton()->addMapUidPosFX32(block + 500, move);
            }
        }
    }
}

THUMB void DqvTownUnk0214da98::terminate()
{
}

THUMB void DqvTownUnk0214da98::execute()
{
    if (!enable_) {
        return;
    }
    switch (state_) {
    case 1: {
        dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
        dss::Fix32Vector3 target = TownStageManager::getSingleton()->getHitSurfacePosByType(0x12);
        TownPlayerManager::getSingleton()->setSimpleMove(pos, target, 5);
        state_ = 2;
        break;
    }
    case 2:
        if (TownPlayerManager::getSingleton()->isFinish()) {
            TownPlayerManager::getSingleton()->unkVirtual_1c();
            state_ = 3;
        }
        break;
    case 3:
        if (!TownPlayerManager::getSingleton()->unkVirtual_20()) {
            moveBlock();
            state_ = 4;
        }
        break;
    case 4:
        if (TownFurnitureControlManager::getSingleton()->isEnd(moveId_)) {
            TownFurnitureControlManager::getSingleton()->cleanup(moveId_);
            dss::Fix32Vector3& pos = TownPlayerManager::getSingleton()->getPosition();
            TownPlayerManager::getSingleton()->setPartyToFirst(pos);
            TownPlayerManager::getSingleton()->setLock(0);
            SoundManager::stopSe0(se_, 0);
            SoundManager::playSe(0x456, 0);
            state_ = 5;
        }
        break;
    case 5:
        if (TownStageManager::getSingleton()->getHitSurfaceIdByType(0x12) < 0) {
            state_ = 0;
        }
        break;
    }
}

THUMB int DqvTownUnk0214da98::checkPush()
{
    if (state_ == 5) {
        return 0;
    }
    int surface = TownStageManager::getSingleton()->getHitSurfaceIdByType(0x12);
    if (surface < 0) {
        return 0;
    }
    block_ = (unsigned short)surface;
    int x;
    int z;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (block_ == data_020d4478.unkfunc_dqv_02032400(i, j)) {
                x = i;
                z = j;
                break;
            }
        }
    }
    int block = data_020d4478.unkfunc_dqv_02032400(x, z);
    int hole;
    if (x - 1 >= 0 && (hole = data_020d4478.unkfunc_dqv_02032400(x - 1, z)) == 0) {
        data_020d4478.unkfunc_dqv_02032410(block, x - 1, z);
        data_020d4478.unkfunc_dqv_02032410(hole, x, z);
        state_ = 1;
        dir_ = 1;
        return 1;
    }
    if (x + 1 < 3 && (hole = data_020d4478.unkfunc_dqv_02032400(x + 1, z)) == 0) {
        data_020d4478.unkfunc_dqv_02032410(block, x + 1, z);
        data_020d4478.unkfunc_dqv_02032410(hole, x, z);
        state_ = 1;
        dir_ = 2;
        return 1;
    }
    if (z - 1 >= 0 && (hole = data_020d4478.unkfunc_dqv_02032400(x, z - 1)) == 0) {
        data_020d4478.unkfunc_dqv_02032410(block, x, z - 1);
        data_020d4478.unkfunc_dqv_02032410(hole, x, z);
        state_ = 1;
        dir_ = 3;
        return 1;
    }
    if (z + 1 < 3 && (hole = data_020d4478.unkfunc_dqv_02032400(x, z + 1)) == 0) {
        data_020d4478.unkfunc_dqv_02032410(block, x, z + 1);
        data_020d4478.unkfunc_dqv_02032410(hole, x, z);
        state_ = 1;
        dir_ = 4;
        return 1;
    }
    dir_ = 0;
    return 0;
}

THUMB void DqvTownUnk0214da98::moveBlock()
{
    if (dir_ == 0) {
        return;
    }
    dss::Fix32Vector3 goal = TownStageManager::getSingleton()->getMapUidPos(block_ + 500);
    dss::Fix32Vector3 move(0, 0, 0);
    dss::Fix32Vector3 player = TownPlayerManager::getSingleton()->getPosition();
    switch (dir_) {
    case 1:
        goal.vx.value -= 0x8000;
        move.vx.value -= 0x8000;
        player.vx.value -= 0x8000;
        break;
    case 2:
        goal.vx.value += 0x8000;
        move.vx.value += 0x8000;
        player.vx.value += 0x8000;
        break;
    case 3:
        goal.vz.value -= 0x8000;
        move.vz.value -= 0x8000;
        player.vz.value -= 0x8000;
        break;
    case 4:
        goal.vz.value += 0x8000;
        move.vz.value += 0x8000;
        player.vz.value += 0x8000;
        break;
    }
    TownStageManager::getSingleton()->collAddPolyPosByMapUid(block_ + 510, move);
    moveId_ = TownFurnitureControlManager::getSingleton()->setFurnitureMove(block_ + 500, frame_, goal);
    TownFurnitureControlManager::getSingleton()->setGarbageCorrect(moveId_, false);
    TownPlayerManager::getSingleton()->party_.unkfunc_dqv_0203637c(player, frame_);
    SoundManager::stopSe0(se_, 0);
    se_ = SoundManager::playSe(0x471, 0);
}

THUMB int DqvTownUnk0214da98::isActive()
{
    if (state_ == 0 || state_ == 5) {
        return 0;
    }
    return 1;
}
