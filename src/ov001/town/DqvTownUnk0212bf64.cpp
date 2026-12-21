// Dragon Quest V: not in DQIV. The minecart rails of action 19 (include/ov000/town/TownPlayerAction.hpp):
// the rail points of a map from dq5ds_truck_rail.dat, how a cart goes from point to point,
// the carts kept from map to map (data_020f0b40), the switches (object pairs, data_020f0cd0)
// and the goals (dq5ds_truck_goal.dat); then one of the town's triggers.
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/DqvTownTriggers.hpp"
#include "ov000/town/TownActionCalculate.hpp"
#include "ov000/town/TownActionMoveToTarget.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "main/cmn/DqvTownObjectPair.hpp"
#include "main/cmn/MoveBase.hpp"
#include "main/data/LevelData.hpp"
#include "main/fld/Coll.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/window/MenuControl.hpp"
#include "ov000/town/TownCharacterManager.hpp"


THUMB void DqvTownAction19::unkfunc_dqv_0212af30()
{
    dss::Fix32 length(0x2000);
    frames_ = 0x14;
    if (unk_04.getRecord(index_)->flag_.check(0x100)) {
        dss::Fix32 rate(0x1c00);
        length *= rate;
        frames_ = frames_ * rate.value / 0x1000;
    } else if (unk_04.getRecord(index_)->flag_.check(0x200)) {
        dss::Fix32 rate(0x2000);
        length *= rate;
        frames_ = frames_ * rate.value / 0x1000;
    }
    SoundManager::stopSeWithIndex(0x47a, 0);
    SoundManager::playSe(0x499, 0);
    seRun_ = 0;
    dss::Fix32Vector3 dir;
    TownActionCalculate::getDirByIdx(dirIdx_, dir);
    dss::Fix32Vector3 target = position_ + dir * length;
    TownPlayerManager::getSingleton()->setPartyToFirst(position_);
    TownPlayerManager::getSingleton()->unkVirtual_14();
    gMoveToTarget.setAction(position_, target, TownPlayerAction::walkSpeed, 1, 0, 9);
}

THUMB int DqvTownAction19::unkfunc_dqv_0212b050()
{
    if (data_0209d6cc.mapType_ != 0x28) {
        return 0;
    }
    uid_ = unk_04.unkfunc_dqv_0212b6fc(position_);
    if (uid_ != 0 && uid_ != moveUid_) {
        return 1;
    }
    return 0;
}

THUMB void DqvTownAction19::unkfunc_dqv_0212b090()
{
    dss::Fix32Vector3 pos;
    int count = data_020f0b28;
    for (int i = 0; i < count; i++) {
        if (uid_ == data_020f0b40[i].uid_) {
            pos = data_020f0b40[i].pos_;
        }
    }
    TownPlayerManager::getSingleton()->setRemote(1);
    pos.vy += TownPlayerAction::collR;
    gMoveToTarget.setAction(position_, pos, TownPlayerAction::walkSpeed, 1, 1, 2);
    state_ = 1;
}

THUMB void DqvTownAction19Record::unkfunc_dqv_0212b120()
{
    for (int i = 0; i < 3; i++) {
        links_[i] = 999;
    }
    flag_.clear();
    uid_ = 0;
    exit_ = 0;
    mapNo_ = 0;
    count_ = 0;
    way_ = 999;
    next_ = 999;
}

THUMB void DqvTownAction19Record::unkfunc_dqv_0212b148(short uid, short flag, short exit, short mapNo)
{
    uid_ = uid;
    flag_.flag_ |= flag;
    exit_ = exit;
    mapNo_ = mapNo;
}

THUMB void DqvTownAction19Record::unkfunc_dqv_0212b164(short link)
{
    for (int i = 0; i < count_; i++) {
        if (link == links_[i]) {
            return;
        }
    }
    links_[count_] = link;
    count_++;
}

THUMB void DqvTownAction19Record::unkfunc_dqv_0212b194(int prev)
{
    for (int i = 0; i < 3; i++) {
        if (next_ != links_[i] && prev != links_[i]) {
            way_ = links_[i];
            return;
        }
    }
}

THUMB void DqvTownAction19Record::unkfunc_dqv_0212b1c4()
{
    for (int i = 0; i < 3; i++) {
        if (links_[i] != 999 && next_ != links_[i] && way_ != links_[i]) {
            way_ = links_[i];
            return;
        }
    }
}

// The last loop walks a record pointer: that keeps 0x3DE in a register and puts the
// literal pool where DQV has it
THUMB void DqvTownUnk0212bf64::unkfunc_dqv_0212b204()
{
    for (int i = 0; i < 160; i++) {
        records_[i].unkfunc_dqv_0212b120();
    }
    count_ = 0;
    first_ = -1;
    if (data_0209d6cc.mapType_ != 0x28) {
        return;
    }
    TruckRailData::load();
    int records = TruckRailData::s_table.count_;
    int mapNo = data_0209d6cc.mapNo_;
    int found = 0;
    for (int i = 0; i < records; i++) {
        if (!found) {
            first_++;
        }
        short flag = 0;
        if (mapNo == TruckRailData::get(i)->map_) {
            found = 1;
            int uid = TruckRailData::get(i)->uid_;
            switch (TruckRailData::get(i)->type_) {
            case 1:
                flag |= 1;
                break;
            case 2:
                flag |= 2;
                break;
            case 3:
                flag |= 4;
                break;
            case 4:
                flag |= 8;
                break;
            case 5:
                flag |= 0x80;
                break;
            case 6:
                flag |= 0x100;
                break;
            case 7:
                flag |= 0x200;
                break;
            case 8:
                flag |= 0x400;
                break;
            }
            int link = TruckRailData::get(i)->mapNo_;
            records_[count_].unkfunc_dqv_0212b148(uid, flag, TruckRailData::get(i)->exit_, link);
            count_++;
        }
    }
    for (int i = 0; i < count_; i++) {
        int first = first_;
        int link = TruckRailData::get(first + i)->link_;
        int link2 = TruckRailData::get(first + i)->link2_;
        int next = TruckRailData::get(first + i)->next_;
        if (link == 0) {
            records_[i].unkfunc_dqv_0212b164(records_[i].uid_ + 1);
            records_[i + 1].unkfunc_dqv_0212b164(records_[i].uid_);
        } else if (link != 999) {
            int index = unkfunc_dqv_0212b614(link);
            records_[i].unkfunc_dqv_0212b164(link);
            records_[index].unkfunc_dqv_0212b164(records_[i].uid_);
        } else if (link == 999 && i == 0) {
            records_[i].unkfunc_dqv_0212b164(records_[i].uid_ + 1);
            records_[i + 1].unkfunc_dqv_0212b164(records_[i].uid_);
        }
        if (link2 != 0) {
            int index = unkfunc_dqv_0212b614(link2);
            records_[i].unkfunc_dqv_0212b164(link2);
            records_[index].unkfunc_dqv_0212b164(records_[i].uid_);
        }
        if (next == 0 && link2 != 0) {
            records_[i].next_ = records_[i].uid_ - 1;
        } else if (next != 0) {
            records_[i].next_ = next;
        }
        if (records_[i].links_[0] == 999 && records_[i].links_[1] == 999 && records_[i].links_[2] == 999) {
            records_[i].unkfunc_dqv_0212b164(records_[i].uid_ + 1);
            records_[i + 1].unkfunc_dqv_0212b164(records_[i].uid_);
        }
    }
    TruckRailData::unload();
    unkfunc_dqv_0212bae4();
    for (int i = 0; i < count_; i++) {
        DqvTownAction19Record* record = &records_[i];
        if (record->uid_ == 0x3de) {
            record->unkfunc_dqv_0212b194(0x322);
        }
        if (record->uid_ == 0x3df) {
            record->unkfunc_dqv_0212b194(0x31f);
        }
    }
    if (data_0209d6cc.mapNo_ == 0x149 && data_020f0b2c.unkfunc_dqv_02041d30() == 1) {
        records_[unkfunc_dqv_0212b614(data_020f0b2c.uids_[0])].unkfunc_dqv_0212b1c4();
        records_[unkfunc_dqv_0212b614(data_020f0b2c.uids_[1])].unkfunc_dqv_0212b1c4();
    }
}

THUMB int DqvTownUnk0212bf64::unkfunc_dqv_0212b614(int uid)
{
    for (int i = 0; i < count_; i++) {
        if (uid == records_[i].uid_) {
            return i;
        }
    }
    return 999;
}

THUMB int DqvTownUnk0212bf64::unkfunc_dqv_0212b640(int index, int prev)
{
    for (int i = 0; i < 3; i++) {
        short link = records_[index].links_[i];
        if (link == 999) {
            continue;
        }
        if (prev == 999) {
            return unkfunc_dqv_0212b614(records_[index].links_[i]);
        }
        if (link == records_[prev].uid_ || link == records_[index].way_) {
            continue;
        }
        if (records_[index].next_ == records_[prev].uid_) {
            if (link == records_[index].way_) {
                continue;
            }
            return unkfunc_dqv_0212b614(records_[index].links_[i]);
        }
        if (records_[index].next_ != 999) {
            return unkfunc_dqv_0212b614(records_[index].next_);
        }
        return unkfunc_dqv_0212b614(records_[index].links_[i]);
    }
    return 999;
}

THUMB int DqvTownUnk0212bf64::unkfunc_dqv_0212b6fc(dss::Fix32Vector3& pos)
{
    static const dss::Fix32 s_radius(0x28f);
    int mapNo = data_0209d6cc.mapNo_;
    for (int i = 0; i < data_020f0b28; i++) {
        if (mapNo == data_020f0b40[i].mapNo_ && (data_020f0b40[i].pos_ - pos).lengthsq() < s_radius
            && unk_08 != data_020f0b40[i].uid_) {
            return data_020f0b40[i].uid_;
        }
    }
    return 0;
}

THUMB void DqvTownUnk0212bf64::unkfunc_dqv_0212b798(int index, dss::Fix32Vector3& pos, dss::Fix32Vector3& out)
{
    int poly = TownStageManager::getSingleton()->collGetPolyBySurface(records_[index].uid_ + 0x130000);
    COLL_POLY info;
    TownStageManager::getSingleton()->stage_.collGetPoly(poly, &info);
    dss::Fix32 far(0L);
    int second = 0;
    int first = 0;
    dss::Fix32Vector3 vertex;
    if (records_[index].next_ == 999 && records_[index].links_[1] != 999) {
        for (int i = 0; i < 4; i++) {
            vertex.vx.value = info.vertex[i].x;
            vertex.vy.value = info.vertex[i].y;
            vertex.vz.value = info.vertex[i].z;
            dss::Fix32 length = (vertex - pos).lengthsq();
            if (far < length) {
                far = length;
                second = first;
                first = i;
            }
        }
        out.vx.value = info.vertex[second].x + info.vertex[first].x;
        out.vy.value = info.vertex[second].y + info.vertex[first].y;
        out.vz.value = info.vertex[second].z + info.vertex[first].z;
        out.vx /= 2;
        out.vy /= 2;
        out.vz /= 2;
        return;
    }
    out.set(0, 0, 0);
    for (int i = 0; i < 4; i++) {
        out.vx.value += info.vertex[i].x;
        out.vy.value += info.vertex[i].y;
        out.vz.value += info.vertex[i].z;
    }
    out.vx /= 4;
    out.vy /= 4;
    out.vz /= 4;
}

THUMB DqvTownRailCart* DqvTownUnk0212bf64::unkfunc_dqv_0212b8d8(int uid)
{
    for (int i = 0; i < data_020f0b28; i++) {
        if (uid == data_020f0b40[i].uid_) {
            return &data_020f0b40[i];
        }
    }
    return data_020f0b40;
}

THUMB int DqvTownUnk0212bf64::unkfunc_dqv_0212b910(dss::Fix32Vector3& pos)
{
    dss::Fix32 near(999L);
    dss::Fix32 length;
    int index = -1;
    dss::Fix32Vector3 point;
    for (int i = 0; i < count_; i++) {
        int poly = TownStageManager::getSingleton()->collGetPolyBySurface(records_[i].uid_ + 0x130000);
        if (poly != -1) {
            TownStageManager::getSingleton()->stage_.collGetPolygonPos(poly, &point);
            length = (point - pos).lengthsq();
            if (length < near) {
                near = length;
                index = i;
            }
        }
    }
    return index;
}

THUMB void DqvTownUnk0212bf64::unkfunc_dqv_0212b9b8(int uid, int mapNo)
{
    for (int i = 0; i < data_020f0b28; i++) {
        if (uid == data_020f0b40[i].uid_) {
            int obj = TownStageManager::getSingleton()->getObjectIDfromMapUid(uid);
            if (mapNo == data_020f0b40[i].mapNo_) {
                TownStageManager::getSingleton()->collEraseObject(obj);
                TownStageManager::getSingleton()->setMapUidPosFX32(uid, data_020f0b40[i].pos_);
                dss::Fix32Vector3 rot(0, 0, 0);
                rot.vy.value = data_020f0b40[i].rotY_;
                TownStageManager::getSingleton()->setMapUidRot(uid, rot);
            } else {
                TownStageManager::getSingleton()->setObjectDraw(obj, 0, 0);
                TownStageManager::getSingleton()->collEraseObject(obj);
            }
            return;
        }
    }
    data_020f0b40[data_020f0b28].uid_ = uid;
    data_020f0b40[data_020f0b28].setMapNo(mapNo);
    dss::Fix32Vector3 pos = TownStageManager::getSingleton()->getMapUidPos(uid);
    dss::Fix32Vector3 rot = TownStageManager::getSingleton()->getMapUidRot(uid);
    data_020f0b40[data_020f0b28].setPos(pos);
    data_020f0b40[data_020f0b28].setRotY(rot.vy.value);
    TownStageManager::getSingleton()->collEraseObject(TownStageManager::getSingleton()->getObjectIDfromMapUid(uid));
    data_020f0b28++;
}

THUMB void DqvTownUnk0212bf64::unkfunc_dqv_0212bae4()
{
    int mapNo = data_0209d6cc.mapNo_;
    switch (mapNo) {
    case 0x143:
        unkfunc_dqv_0212b9b8(0x1d6, mapNo);
        break;
    case 0x144:
        unkfunc_dqv_0212b9b8(0x1d7, mapNo);
        unkfunc_dqv_0212b9b8(0x1d8, mapNo);
        unkfunc_dqv_0212b9b8(0x1d9, mapNo);
        break;
    case 0x145:
        unkfunc_dqv_0212b9b8(0x1da, mapNo);
        unkfunc_dqv_0212b9b8(0x1db, mapNo);
        unkfunc_dqv_0212b9b8(0x1dc, mapNo);
        unkfunc_dqv_0212b9b8(0x1dd, mapNo);
        break;
    case 0x146:
        unkfunc_dqv_0212b9b8(0x1dd, mapNo);
        unkfunc_dqv_0212b9b8(0x1de, mapNo);
        break;
    case 0x14a:
        unkfunc_dqv_0212b9b8(0x1e6, mapNo);
        break;
    case 0x147:
        unkfunc_dqv_0212b9b8(0x1df, mapNo);
        unkfunc_dqv_0212b9b8(0x1e0, mapNo);
        break;
    case 0x148:
        break;
    case 0x149:
        unkfunc_dqv_0212b9b8(0x1e1, mapNo);
        unkfunc_dqv_0212b9b8(0x1e2, mapNo);
        unkfunc_dqv_0212b9b8(0x1e3, mapNo);
        unkfunc_dqv_0212b9b8(0x1e4, mapNo);
        unkfunc_dqv_0212b9b8(0x1e5, mapNo);
        break;
    }
}

// DQV: a rail cart moves on; its switch pair (uidA/stateA, uidB/stateB) is
// kept or set up (prev is an int: a short parameter sign-extends)
THUMB void DqvTownUnk0212bf64::unkfunc_dqv_0212bbf0(int uid, int prev, int objA, int stateA, int objB, int stateB)
{
    for (int i = 0; i < data_020f0b24; i++) {
        if (objA == data_020f0cd0[i].uidA_) {
            if (stateA != data_020f0cd0[i].stateA_) {
                int index = unkfunc_dqv_0212b614(data_020f0cd0[i].unk_00);
                records_[index].unkfunc_dqv_0212b194(prev);
                records_[index].unkfunc_dqv_0212b1c4();
            } else {
                records_[unkfunc_dqv_0212b614(uid)].unkfunc_dqv_0212b194(prev);
            }
            TownStageManager::getSingleton()->setObjectDraw(objA, data_020f0cd0[i].stateA_, 1);
            TownStageManager::getSingleton()->setObjectDraw(data_020f0cd0[i].uidB_, data_020f0cd0[i].stateB_, 1);
            return;
        }
    }
    data_020f0cd0[data_020f0b24].setup(uid, objA, stateA, objB, stateB);
    records_[unkfunc_dqv_0212b614(uid)].unkfunc_dqv_0212b194(prev);
    data_020f0b24++;
}

THUMB void DqvTownUnk0212bf64::unkfunc_dqv_0212bcd4(int obj)
{
    for (int i = 0; i < data_020f0b24; i++) {
        if (obj == data_020f0cd0[i].uidA_) {
            data_020f0cd0[i].toggle();
            records_[unkfunc_dqv_0212b614(data_020f0cd0[i].unk_00)].unkfunc_dqv_0212b1c4();
        }
    }
}

// DQV reaches the town state's four switch and goal words through their own
// addresses: pointers to them (a literal each)
THUMB void DqvTownUnk0212bf64::unkfunc_dqv_0212bd20()
{
    int* switchBits = &data_020d4678.unk_00[1];
    int* switchOn = &data_020d4678.unk_00[0];
    *switchBits = 0;
    *switchOn = 0;
    TownTruckSwitchData::load();
    int switches = TownTruckSwitchData::s_table.count_;
    for (int i = 0; i < data_020f0b24; i++) {
        for (int j = 0; j < switches; j++) {
            if (data_020f0cd0[i].uidA_ == TownTruckSwitchData::get(j)->uid_) {
                int bit = 1 << j;
                *switchBits |= bit;
                if (data_020f0cd0[i].stateA_ != (char)(TownTruckSwitchData::get(j)->state_ & 7)) {
                    *switchOn |= bit;
                }
            }
        }
    }
    TownTruckSwitchData::unload();
    if (data_020f0b2c.state_ == 3) {
        *switchOn |= 0x40000000;
    }
    int i;
    TruckGoalData::load();
    int goals = TruckGoalData::s_table.count_;
    int* goalBits0 = &data_020d4678.unk_00[2];
    int* goalBits1 = &data_020d4678.unk_00[3];
    *goalBits0 = 0;
    *goalBits1 = 0;
    dss::Fix32 range(0x800);
    for (i = 0; i < data_020f0b28; i++) {
        for (int j = 0; j < goals; j++) {
            if (data_020f0b40[i].uid_ == TruckGoalData::get(j)->uid_ && data_020f0b40[i].mapNo_ == TruckGoalData::get(j)->mapNo_) {
                dss::Fix32Vector3 goal;
                dss::Fix32Vector3 diff;
                goal.vx.value = TruckGoalData::get(j)->x_;
                goal.vy.value = TruckGoalData::get(j)->y_;
                goal.vz.value = TruckGoalData::get(j)->z_;
                diff = data_020f0b40[i].pos_ - goal;
                if (absInt(diff.vx.value) < range.value && absInt(diff.vy.value) < range.value && absInt(diff.vz.value) < range.value) {
                    if (j < 20) {
                        *goalBits0 |= 1 << j;
                    } else {
                        *goalBits1 |= 1 << (j - 20);
                    }
                    break;
                }
            }
        }
    }
    TruckGoalData::unload();
}

THUMB void DqvTownUnk0212bf64::unkfunc_dqv_0212bf64()
{
    if ((unsigned int)(data_020d46f8[2] - 1) > 1 || data_0209d6cc.mapType_ != 0x28) {
        data_020f0b28 = 0;
        data_020f0b24 = 0;
        data_020f0b2c.unkfunc_dqv_02041d14();
    }
}

THUMB int DqvTownTrigger0212bfa0::check()
{
    if (data_020ef2f0.unk_18 == 4) {
        data_020ef2f0.unk_18 = 0;
        window::g_MenuControl.unkfunc_dqv_02018f60();
        return 1;
    }
    return 0;
}

THUMB void DqvTownTrigger0212bfa0::start()
{
    unkfunc_dqv_020449f4();
}

THUMB int DqvTownTrigger0212bfa0::isEnd()
{
    if (window::g_MenuControl.state_ == 7) {
        return 1;
    }
    return 0;
}
