// Dragon Quest V: not in DQIV. The base of DQV's action 20's map object
// handlers: a range of map uids (or the hits of a surface type, the uid by
// the surface's index), what starting one does (flags_: erase or reset its
// collision, animate it, keep it done in data_020d432c's flags 0x384-0x3C0,
// mark the surface, fall) and which were done (flag_, by uid % 100).
#pragma ipa file
#include "main/fld/FLDObject.hpp"
#pragma thumb on
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "main/global/DqvGlobal.hpp"

THUMB DqvTownUnk0212e2e4::DqvTownUnk0212e2e4() : flags_(0)
{
    unk_08 = 0;
    unk_0c = 0;
    unk_10 = 0;
    flags_ = 0;
    flag_.clear();
}

THUMB void DqvTownUnk0212e2e4::unkfunc_dqv_0212e314()
{
    if (checkFlag(0x400) == true) {
        for (int uid = unk_08; uid <= unk_0c; uid++) {
            TownStageManager::getSingleton()->setObjectDraw(uid, 0, 1);
            int obj = TownStageManager::getSingleton()->getObjectIDfromMapUid(uid);
            TownStageManager::getSingleton()->collResetObject(obj);
        }
    }
    if (checkFlag(8) == true) {
        for (int i = 0x384; i < 0x3c0; i++) {
            if (data_020d432c.check(i) == true) {
                int index = i - 0x384;
                int first = unk_08;
                unkVirtual_00(first + index);
                int obj = TownStageManager::getSingleton()->getObjectIDfromMapUid(first + index);
                if (checkFlag(0x400) == true) {
                    TownStageManager::getSingleton()->setObjectDraw(first + index, 1, 1);
                }
                if ((flags_ & 1) && obj != -1) {
                    TownStageManager::getSingleton()->collEraseObject(obj);
                }
                if (flags_ & 2) {
                    TownStageManager::getSingleton()->collResetObject(obj);
                }
            }
        }
    }
}

THUMB void DqvTownUnk0212e2e4::unkVirtual_00(int uid)
{
}

THUMB int DqvTownUnk0212e2e4::unkfunc_dqv_0212e41c()
{
    if (checkFlag(0x10) == true) {
        int surface = TownStageManager::getSingleton()->getHitSurfaceIdByType(unk_10);
        if (surface != -1) {
            return unkfunc_dqv_0212e4b0(unk_08 + (surface & 0xfff), surface);
        }
    } else {
        int uid;
        int poly = TownStageManager::getSingleton()->coll_.m_id;
        uid = 0;
        COLL_POLY info;
        if (TownStageManager::getSingleton()->stage_.collGetPoly(poly, &info) == 1) {
            uid = info.uid;
        }
        if (uid == 0) {
            uid = TownStageManager::getSingleton()->coll_.unk_dqv_15c;
        }
        if (unk_08 <= uid && uid <= unk_0c) {
            return unkfunc_dqv_0212e4b0(uid, -1);
        }
    }
    return -1;
}

THUMB int DqvTownUnk0212e2e4::unkfunc_dqv_0212e4b0(int uid, int surface)
{
    if (checkFlag(0x80) == true && checkFlag(0x100) == true) {
        return -1;
    }
    if (checkFlag(0x200) == true && flag_.check(uid % 100) == true) {
        return -1;
    }
    if (checkFlag(8) == true) {
        int index = uid % 100 + 0x384;
        if (index >= 0x384 && index <= 0x3c0) {
            if (data_020d432c.check(index) == false) {
                data_020d432c.set(index);
            } else {
                return -1;
            }
        }
    }
    int obj = TownStageManager::getSingleton()->getObjectIDfromMapUid(uid);
    if ((flags_ & 1) && obj != -1) {
        TownStageManager::getSingleton()->collEraseObject(obj);
    }
    if (flags_ & 2) {
        TownStageManager::getSingleton()->collResetObject(obj);
    }
    if (checkFlag(0x20) == true) {
        TownStageManager::getSingleton()->unkfunc_dqv_02141f10(surface);
    }
    if (checkFlag(4) == true) {
        unkVirtual_0c(uid);
    }
    flags_ |= 0x100;
    flag_.set(uid % 100);
    if (checkFlag(0x40) == true) {
        return 20;
    }
    if (checkFlag(0x800) == true) {
        TownPlayerManager::getSingleton()->player_.fallAction_.setCollFall();
        return 3;
    }
    return -1;
}

THUMB void DqvTownUnk0212e2e4::unkfunc_dqv_0212e630(int first, int last, int surfaceType, int flags)
{
    unk_08 = first;
    unk_0c = last;
    unk_10 = surfaceType;
    flags_ |= flags;
}
