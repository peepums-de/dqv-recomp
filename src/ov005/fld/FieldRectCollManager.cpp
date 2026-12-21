// Dragon Quest V: from DQIV-DECOMP's src/ov001/fld/FieldRectCollManager.cpp, changed to DQV's
// (Thumb, in the world map overlay ov005): DQV's stage sets no rectangle
// collisions, so only setup and getSingleton are linked
#pragma ipa file
#include "ov001/fld/FieldRectCollManager.hpp"
#include "main/cmn/CommonCalculate.hpp"

THUMB void FieldRectCollManager::setup()
{
    rectCollCount_ = 0;
    for (int i = 0; i < RECT_COLL_NUM; i++) {
        rectColl_[i].type = RECT_NONE;
    }
}

#if 0  // not in DQV: never used, its linker removed it
THUMB void FieldRectCollManager::setRectColl(dss::Fix32Vector3& pos1, dss::Fix32Vector3& pos2, int type)
{
    for (int i = 0; i < rectCollCount_; i++) {
        if (rectColl_[i].type == RECT_NONE) {
            rectColl_[i].pos1 = pos1;
            rectColl_[i].pos2 = pos2;
            rectColl_[i].type = type;
            break;
        }
    }
    rectColl_[rectCollCount_].pos1 = pos1;
    rectColl_[rectCollCount_].pos2 = pos2;
    rectColl_[rectCollCount_].type = type;
    rectCollCount_++;
}

THUMB int FieldRectCollManager::checkFieldColl(dss::Fix32Vector3& pos)
{
    for (int i = 0; i < rectCollCount_; i++) {
        if (rectColl_[i].type == RECT_NONE || rectColl_[i].type == RECT_BALLON) {
            continue;
        }
        if (cmn::CommonCalculate::simpleAreaInCheck(rectColl_[i].pos1, rectColl_[i].pos2, pos)) {
            return rectColl_[i].type;
        }
    }
    return RECT_NONE;
}

THUMB bool FieldRectCollManager::checkTypeColl(dss::Fix32Vector3& pos, int type)
{
    for (int i = 0; i < rectCollCount_; i++) {
        if (type == rectColl_[i].type) {
            if (cmn::CommonCalculate::simpleAreaInCheck(rectColl_[i].pos1, rectColl_[i].pos2, pos)) {
                return true;
            }
        }
    }
    return false;
}
#endif

THUMB FieldRectCollManager* FieldRectCollManager::getSingleton()
{
    static FieldRectCollManager fieldRectCollManager;
    return &fieldRectCollManager;
}
