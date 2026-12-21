// Dragon Quest V: not in DQIV (main 0x02041D14-0x02042098). The minecart
// rails kept from map to map: the switches (object pairs, data_020f0cd0),
// the rails' own switch (data_020f0b2c) and the carts (data_020f0b40),
// rebuilt from the town's switch and goal tables after a place is loaded.
#include "main/cmn/DqvTownObjectPair.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownStageManager.hpp"

// DQV: data_020d4678's unk_00[1] (the switches thrown), through its own address
extern unsigned int data_020d467c;

int data_020f0b24;                              // the object pairs in use
int data_020f0b28;                              // the carts in use
DqvTownRailSwitch data_020f0b2c;
DqvTownRailCart data_020f0b40[20];
DqvTownObjectPair data_020f0cd0[25];

static int flipState(int state);

THUMB void DqvTownRailSwitch::unkfunc_dqv_02041d14()
{
    uids_[0] = 0x3DE;
    uids_[1] = 0x3DF;
    uid_ = 0x3DE;
    state_ = 1;
    unk_00 = 0x1F5;
}

THUMB int DqvTownRailSwitch::unkfunc_dqv_02041d30()
{
    if (data_0209d6cc.mapNo_ != 0x149) {
        return 0;
    }
    if (state_ == 3) {
        TownStageManager::getSingleton()->eventAnim(0, 0);
        TownStageManager::getSingleton()->eventAnim(3, 0);
        return 1;
    }
    return 0;
}

THUMB int DqvTownRailSwitch::isUid(int uid)
{
    if (uid == uid_) {
        return 1;
    }
    return 0;
}

THUMB void DqvTownRailSwitch::change(int flag)
{
    for (int i = 0; i < 2; i++) {
        if (uid_ != uids_[i]) {
            uid_ = uids_[i];
            if (state_ == 1) {
                if (data_0209d6cc.mapNo_ == 0x149) {
                    if (flag == 1) {
                        TownStageManager::getSingleton()->eventAnim(0, 0);
                        TownStageManager::getSingleton()->eventAnim(2, 0);
                    } else {
                        TownStageManager::getSingleton()->eventAnim(0, 0);
                        TownStageManager::getSingleton()->eventAnim(3, 0);
                    }
                }
                state_ = 3;
                return;
            }
            if (data_0209d6cc.mapNo_ == 0x149 && flag == 1) {
                TownStageManager::getSingleton()->eventAnim(0, 0);
                TownStageManager::getSingleton()->eventAnim(4, 0);
            }
            state_ = 1;
            return;
        }
    }
}

// DQV: the switches and the carts from the town's tables (DqvStageFlags::unkfunc_dqv_02032544)
THUMB void unkfunc_dqv_02041e24()
{
    TownTruckSwitchData::load();
    data_020f0b24 = 0;
    int switches = TownTruckSwitchData::s_table.count_;
    for (int i = 0; i < switches; i++) {
        int uidB;
        int uidA;
        int bit = 1 << i;
        if (data_020d467c & bit) {
            int stateA = (signed char)(TownTruckSwitchData::get(i)->state_ & 7);
            int stateB = (signed char)((TownTruckSwitchData::get(i)->state_ & 0x38) >> 3);
            if (data_020d4678.unk_00[0] & bit) {
                stateA = flipState(stateA);
                stateB = flipState(stateB);
            }
            uidB = TownTruckSwitchData::get(i)->uidB_;
            uidA = TownTruckSwitchData::get(i)->uid_;
            data_020f0cd0[data_020f0b24].setup(TownTruckSwitchData::get(i)->point_, uidA, stateA, uidB, stateB);
            data_020f0b24++;
        }
    }
    data_020f0b2c.unkfunc_dqv_02041d14();
    if (data_020d4678.unk_00[0] & 0x40000000) {
        data_020f0b2c.change(0);
    }
    TownTruckSwitchData::unload();
    TruckGoalData::load();
    data_020f0b28 = 0;
    int goals = TruckGoalData::s_table.count_;
    for (int i = 0; i < goals; i++) {
        unsigned int flags;
        int bit;
        if (i < 20) {
            flags = data_020d4678.unk_00[2];
            bit = i;
        } else {
            flags = data_020d4678.unk_00[3];
            bit = i - 20;
        }
        if (flags & (1 << bit)) {
            data_020f0b40[data_020f0b28].mapNo_ = TruckGoalData::get(i)->mapNo_;
            data_020f0b40[data_020f0b28].rotY_ = TruckGoalData::get(i)->rotY_;
            data_020f0b40[data_020f0b28].uid_ = TruckGoalData::get(i)->uid_;
            dss::Fix32Vector3 pos;
            pos.vx.value = TruckGoalData::get(i)->x_;
            pos.vy.value = TruckGoalData::get(i)->y_;
            pos.vz.value = TruckGoalData::get(i)->z_;
            data_020f0b40[data_020f0b28].pos_ = pos;
            data_020f0b28++;
        }
    }
    TruckGoalData::unload();
}

// DQV: a switch's other state
THUMB static int flipState(int state)
{
    if (state == 3) {
        return 1;
    }
    return 3;
}
