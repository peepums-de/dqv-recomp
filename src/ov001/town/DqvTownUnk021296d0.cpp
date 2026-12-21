// Dragon Quest V: not in DQIV. The specialty marks (include/ov000/town/DqvTownUnk021296d0.hpp):
// on map type 0x5D every town's specialty that was given rises over its map object.
#include "ov000/town/DqvTownUnk021296d0.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/riseup/TownRiseup.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvSaveTargets.hpp"

THUMB DqvTownUnk021296d0::DqvTownUnk021296d0()
{
}

THUMB DqvTownUnk021296d0::~DqvTownUnk021296d0()
{
}

THUMB DqvTownUnk021296d0* DqvTownUnk021296d0::getSingleton()
{
    static DqvTownUnk021296d0 m_singleton;
    return &m_singleton;
}

THUMB void DqvTownUnk021296d0::initialize()
{
    if (data_0209d6cc.mapType_ != 0x5d) {
        return;
    }
    for (int i = 0; i < 32; i++) {
        mark_[i].uid_ = 0;
        mark_[i].handle_ = 0;
    }
    Mark* mark = mark_;
    for (int i = 0; i < 51; i++) {
        DqvUnk020f2490::Entry* entry = data_020f2490.getEntry(i);
        if (data_0209d6cc.mapNo_ == entry->unk_00 && entry->unk_04 != 0) {
            dss::Fix32Vector3 pos = TownStageManager::getSingleton()->getMapUidPos(entry->unk_02);
            pos.vy.value += 0x800;
            mark->handle_ = TownRiseupManager::getSingleton()->setupIcon(entry->unk_04, pos);
            TownRiseupManager::getSingleton()->setStartWait(mark->handle_, 1);
            mark->uid_ = entry->unk_02;
            mark++;
        }
    }
}

THUMB void DqvTownUnk021296d0::terminate()
{
}

THUMB void DqvTownUnk021296d0::execute()
{
}

THUMB void DqvTownUnk021296d0::draw()
{
}

THUMB int DqvTownUnk021296d0::getMarkIndex(int uid)
{
    int index = -1;
    for (int i = 0; i < 32; i++) {
        if (uid == mark_[i].uid_) {
            index = i;
            break;
        }
    }
    return index;
}

THUMB void DqvTownUnk021296d0::showMark(int uid, int icon)
{
    int index = getMarkIndex(0);
    dss::Fix32Vector3 pos = TownStageManager::getSingleton()->getMapUidPos(uid);
    pos.vy.value += 0x800;
    mark_[index].handle_ = TownRiseupManager::getSingleton()->setupIcon(icon, pos);
    TownRiseupManager::getSingleton()->setStartWait(mark_[index].handle_, 1);
    mark_[index].uid_ = uid;
}

THUMB void DqvTownUnk021296d0::hideMark(int uid)
{
    int index = getMarkIndex(uid);
    TownRiseupManager::getSingleton()->setEndWait(mark_[index].handle_, 1);
    mark_[index].uid_ = 0;
}
