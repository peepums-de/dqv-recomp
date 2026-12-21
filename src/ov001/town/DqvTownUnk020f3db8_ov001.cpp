// Dragon Quest V: not in DQIV. The town code of the two map objects at main
// 0x020F3DB8 (constructed in src/main/town/DqvTownUnk020f3db8.cpp): an object
// slid over a grid (cells unk_18 apart, counted from unk_04 by unk_10 in x
// and unk_14 in z), moved one cell at a time over unk_34 frames with its
// collision. Script commands in the command file at 0x02148F9C drive it.
#pragma ipa file
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/TownActionCalculate.hpp"

static const dss::Fix32 moveRate(0x66);

THUMB void DqvTownUnk020f3db8::unkfunc_dqv_0214eaa8()
{
    unk_00 = 0;
    unk_18 = 0L;
}

THUMB void DqvTownUnk020f3db8::unkfunc_dqv_0214eab8(int uid, int flag, dss::Fix32 size)
{
    unk_38 = 0;
    unk_34 = 0;
    if (unk_00 == uid) {
        unk_28 = unk_04;
        unk_28.vx += unk_18 * unk_10;
        unk_28.vz += unk_18 * unk_14;
        dss::Fix32Vector3 move = unk_28 - unk_04;
        TownStageManager::getSingleton()->collAddPolyPosByMapUid(unk_00, move);
        TownStageManager::getSingleton()->setMapUidPosFX32(unk_00, unk_28);
        return;
    }
    unk_10 = 0;
    unk_14 = 0;
    unk_00 = uid;
    unk_18 = size;
    if (flag == 0) {
        unk_04.set(0, 0, 0);
        return;
    }
    unk_04 = TownStageManager::getSingleton()->getMapUidPos(uid);
}

THUMB void DqvTownUnk020f3db8::unkfunc_dqv_0214eb70()
{
    if (unk_34 == 0) {
        return;
    }
    dss::Fix32Vector3 pos;
    int frame = unk_34;
    int count = unk_38;
    if (count <= frame) {
        pos = (unk_1c * (frame - count) + unk_28 * count) / frame;
    } else {
        pos = unk_28;
        dss::Fix32Vector3 move = unk_28 - unk_1c;
        TownStageManager::getSingleton()->collAddPolyPosByMapUid(unk_00, move);
        unk_34 = 0;
    }
    TownStageManager::getSingleton()->setMapUidPosFX32(unk_00, pos);
    unk_38++;
}

THUMB void DqvTownUnk020f3db8::unkfunc_dqv_0214ec04(int dir, dss::Fix32 speed)
{
    int polyNo = 0;
    dss::Fix32Vector3 pos = unk_04;
    pos.vx += unk_18 * unk_10;
    pos.vz += unk_18 * unk_14;
    pos.vy.value += 0x199;
    dss::Fix32Vector3 vec = TownActionCalculate::getParamVec(dir);
    dss::Fix32Vector3 target = pos;
    target += vec * unk_18;
    if (TownStageManager::getSingleton()->checkCrossNumEraseSurface(pos, target, 0xc0000, 0, polyNo) > 1) {
        return;
    }
    unk_1c = unk_04;
    unk_1c.vx += unk_18 * unk_10;
    unk_1c.vz += unk_18 * unk_14;
    speed *= moveRate;
    unk_34 = (unk_18 / speed).value / 0x1000;
    unk_38 = 0;
    switch (dir) {
    case 0:
        unk_14++;
        break;
    case 1:
        unk_10++;
        break;
    case 2:
        unk_14--;
        break;
    case 3:
        unk_10--;
        break;
    }
    unk_28 = unk_04;
    unk_28.vx += unk_18 * unk_10;
    unk_28.vz += unk_18 * unk_14;
}
