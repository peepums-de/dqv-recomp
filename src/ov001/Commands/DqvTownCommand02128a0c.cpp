// Dragon Quest V: not in DQIV. Town script functions for the museum and the
// surechigai envoys (DqvMuseum020f0ed8, main's 0x02042xxx): checks of its level
// and counts, of 28 event flags, of data_020f2dd8's Pe, of the party's items of type 0xB,
// the item 0xF8 handed in for 0xF9, and the materiel menu 0x29. Main's command
// switch calls the functions (ScriptCommand.cpp). The whole file is Thumb.
#pragma ipa file
#include "ov000/Commands/TownCommand.hpp"
#pragma thumb on
#include "ov000/Commands/TownScriptCommand.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvMuseum.hpp"
#include "main/global/DqvSaveTargets.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/status/GameFlag.hpp"
#include "main/status/HaveEquipment.hpp"
#include "main/status/MemberStore.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/UseItem.hpp"
#include "main/window/ShopMenuControl.hpp"
#include "ov000/town/TownPartyDraw.hpp"

extern int data_02096a40[10];                   // the members kept (BasePartyStatus.cpp)

// the museum's level (param 0-3: 1-4) or level 5 with a mark (4-6: 2, 1, 0)
THUMB int cmd_dqv_02128a0c(int* param)
{
    int level = data_020f0ed8.unkfunc_dqv_02042640();
    int mark = data_020f0ed8.unkfunc_dqv_02042928();
    int ret = 0;
    switch (param[0]) {
    case 0:
        if (level == 1) {
            ret = 1;
        }
        break;
    case 1:
        if (level == 2) {
            ret = 1;
        }
        break;
    case 2:
        if (level == 3) {
            ret = 1;
        }
        break;
    case 3:
        if (level == 4) {
            ret = 1;
        }
        break;
    case 4:
        if (mark == 2 && level == 5) {
            ret = 1;
        }
        break;
    case 5:
        if (mark == 1 && level == 5) {
            ret = 1;
        }
        break;
    case 6:
        if (mark == 0 && level == 5) {
            ret = 1;
        }
        break;
    }
    return ret;
}

// the envoys' count of five kinds or the sum of some (param 0), compared with
// param 2: at least (param 1 0), at most (1) or equal (2)
THUMB int cmd_dqv_02128a8c(int* param)
{
    int a = data_020f0ed8.unkfunc_dqv_02042a38(0x276);
    int b = data_020f0ed8.unkfunc_dqv_02042a38(0x279);
    int c = data_020f0ed8.unkfunc_dqv_02042a38(0x27a);
    int d = data_020f0ed8.unkfunc_dqv_02042a38(0x27b);
    int e = data_020f0ed8.unkfunc_dqv_02042a38(0x27c);
    int f = data_020f0ed8.unkfunc_dqv_02042a38(0x27d);
    unsigned int count = 0;
    switch (param[0]) {
    case 0:
        count = a + b + c + d + f;
        break;
    case 1:
        count = a + b + c + d;
        break;
    case 2:
        count = a + b + c;
        break;
    case 3:
        count = f;
        break;
    case 4:
        count = d;
        break;
    case 5:
        count = a;
        break;
    case 6:
        count = b;
        break;
    case 7:
        count = c;
        break;
    case 8:
        count = e;
        break;
    }
    if (param[1] == 0 && count >= param[2]) {
        return 1;
    }
    if (param[1] == 1 && count <= param[2]) {
        return 1;
    }
    if (param[1] == 2 && count == param[2]) {
        return 1;
    }
    return 0;
}

// one of three museum states (param 0-2), or none of them (3)
THUMB int cmd_dqv_02128b78(int* param)
{
    int a = data_020f0ed8.unkfunc_dqv_02042a90(0xe3);
    int b = data_020f0ed8.unkfunc_dqv_02042a90(0xea);
    int c = data_020f0ed8.unkfunc_dqv_02042a90(0xeb);
    int ret = 0;
    switch (param[0]) {
    case 0:
        ret = a;
        break;
    case 1:
        ret = b;
        break;
    case 2:
        ret = c;
        break;
    case 3:
        if (a == 0 && b == 0 && c == 0) {
            ret = 1;
        }
        break;
    }
    return ret;
}

// whether any of the kinds of cmd_dqv_02128a8c is there for param 1 (param 0 as
// there), compared with param 2 (0: some, 1: none)
THUMB int cmd_dqv_02128bd8(int* param)
{
    int a = data_020f0ed8.unkfunc_dqv_02042a64(0x276, param[1]);
    int b = data_020f0ed8.unkfunc_dqv_02042a64(0x279, param[1]);
    int c = data_020f0ed8.unkfunc_dqv_02042a64(0x27a, param[1]);
    int d = data_020f0ed8.unkfunc_dqv_02042a64(0x27b, param[1]);
    int e = data_020f0ed8.unkfunc_dqv_02042a64(0x27c, param[1]);
    int f = data_020f0ed8.unkfunc_dqv_02042a64(0x27d, param[1]);
    int found = 0;
    switch (param[0]) {
    case 0:
        if (a + b + c + d + f > 0) {
            found = 1;
        }
        break;
    case 1:
        if (a + b + c + d > 0) {
            found = 1;
        }
        break;
    case 2:
        if (a + b + c > 0) {
            found = 1;
        }
        break;
    case 3:
        if (f > 0) {
            found = 1;
        }
        break;
    case 4:
        if (d > 0) {
            found = 1;
        }
        break;
    case 5:
        if (a > 0) {
            found = 1;
        }
        break;
    case 6:
        if (b > 0) {
            found = 1;
        }
        break;
    case 7:
        if (c > 0) {
            found = 1;
        }
        break;
    case 8:
        if (e > 0) {
            found = 1;
        }
        break;
    }
    if (param[2] == !found) {
        return 1;
    }
    return 0;
}

// data_020f2dd8's Pe compared with param 1: at least (param 0 0), less (1),
// between it and param 2 (2)
THUMB int cmd_dqv_02128ce4(int* param)
{
    unsigned int pe = status::HaveEquipment::getAbsoluteValue(data_020f2dd8.pe_);
    if (param[0] == 0 && pe >= param[1]) {
        return 1;
    }
    if (param[0] == 1 && pe < param[1]) {
        return 1;
    }
    if (param[0] == 2 && pe >= param[1] && pe <= param[2]) {
        return 1;
    }
    return 0;
}

THUMB int cmd_dqv_02128d2c(int* param)
{
    data_0209d6cc.unkfunc_dqv_02009d1c();
    return 1;
}

// all of 28 event flags set
THUMB int cmd_dqv_02128d3c(int* param)
{
    if (data_020d432c.check(0x52) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x65) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x87) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x94) == 0) {
        return 0;
    }
    if (data_020d432c.check(0xc2) == 0) {
        return 0;
    }
    if (data_020d432c.check(0xc9) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x2d6) == 0) {
        return 0;
    }
    if (data_020d432c.check(0xd0) == 0) {
        return 0;
    }
    if (data_020d432c.check(0xd2) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x12c) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x2c4) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x131) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x2d7) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x134) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x100) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x108) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x2d5) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x116) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x15f) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x173) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x170) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x16e) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x188) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x233) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x19c) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x1e5) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x1ec) == 0) {
        return 0;
    }
    if (data_020d432c.check(0x228) != 0) {
        return 1;
    }
    return 0;
}

// the party's items of type 0xB (the members' and the sack's) compared with
// param 1: at least (param 0 0), less (1), between it and param 2 (2)
THUMB int cmd_dqv_02128f44(int* param)
{
    status::g_Party.setAllPlayerMode();
    unsigned int count = 0;
    int members = status::g_Party.getCount();
    for (int i = 0; i < members; i++) {
        status::HaveItem* items = &status::g_Party.getPlayerStatus(i)->getHaveStatusInfo().haveItem_;
        int n = items->getCount();
        for (int j = 0; j < n; j++) {
            if (status::UseItem::unkfunc_dqv_02022960(items->getItem(j)) == ITEM_DEBUG) {
                count++;
            }
        }
    }
    status::HaveItemSack* sack = &status::g_Party.haveItemSack_;
    int n = sack->getCount();
    for (int j = 0; j < n; j++) {
        if (status::UseItem::unkfunc_dqv_02022960(sack->getItem(j)) == ITEM_DEBUG) {
            count++;
        }
    }
    if (param[0] == 0 && count >= param[1]) {
        return 1;
    }
    if (param[0] == 1 && count < param[1]) {
        return 1;
    }
    if (param[0] == 2 && count >= param[1] && count <= param[2]) {
        return 1;
    }
    return 0;
}

// whether any of eight envoy towns has the kind 0x27B (param 0: 0 yes, 1 no)
THUMB int cmd_dqv_02129018(int* param)
{
    int counts[8];
    counts[0] = data_020f0ed8.unkfunc_dqv_02042a64(0x27b, 0xdd);
    counts[1] = data_020f0ed8.unkfunc_dqv_02042a64(0x27b, 0xe0);
    counts[2] = data_020f0ed8.unkfunc_dqv_02042a64(0x27b, 0xe2);
    counts[3] = data_020f0ed8.unkfunc_dqv_02042a64(0x27b, 0xec);
    counts[4] = data_020f0ed8.unkfunc_dqv_02042a64(0x27b, 0xf1);
    counts[5] = data_020f0ed8.unkfunc_dqv_02042a64(0x27b, 0xf3);
    counts[6] = data_020f0ed8.unkfunc_dqv_02042a64(0x27b, 0xf9);
    counts[7] = data_020f0ed8.unkfunc_dqv_02042a64(0x27b, 0xfa);
    int found = 0;
    for (int i = 0; i < 8; i++) {
        if (counts[i] == 1) {
            found = 1;
        }
    }
    if (found == 1 && param[0] == 0) {
        return 1;
    }
    if (found == 0 && param[0] == 1) {
        return 1;
    }
    return 0;
}

// the item 0xF8 handed in for 0xF9: an envoy town's specialty, else the first
// one a member, a member left behind or the sack carries (1 when swapped)
THUMB int cmd_dqv_021290c4(int* param)
{
    int town = data_020f0ed8.findSpecialty(0xf8);
    if (town != -1) {
        data_020f2490.entry_[town].unkfunc_dqv_02042098(0xf9);
    } else {
        status::g_Party.setAllPlayerMode();
        int members = status::g_Party.getCount();
        for (int i = 0; i < members; i++) {
            int j;
            status::HaveItem* items = &status::g_Party.getPlayerStatus(i)->getHaveStatusInfo().haveItem_;
            int n = items->getCount();
            for (j = 0; j < n; j++) {
                if (items->getItem(j) == 0xf8) {
                    items->del(j);
                    items->add(0xf9);
                    return 1;
                }
            }
        }
        if (data_020d473c == 1) {
            int i = 0;
            while (data_02096a40[i] != -1) {
                int j;
                status::HaveItem* items = &g_MemberStore[data_02096a40[i]].haveItem_;
                int n = items->getCount();
                for (j = 0; j < n; j++) {
                    if (items->getItem(j) == 0xf8) {
                        items->del(j);
                        items->add(0xf9);
                        return 1;
                    }
                }
                if (++i >= 10) {
                    break;
                }
            }
        }
        status::HaveItemSack* sack = &status::g_Party.haveItemSack_;
        int n = sack->getCount();
        for (int j = 0; j < n; j++) {
            if (sack->getItem(j) == 0xf8) {
                sack->execThrow(j);
                sack->add(0xf9);
                return 1;
            }
        }
    }
    return 0;
}

THUMB int cmd_dqv_0212921c(int* param)
{
    data_020f0ed8.unkfunc_dqv_020426d4();
    return 1;
}

THUMB void __cmd_dqv_0212922c::initialize(char* scriptParam)
{
    data_020d9af0.menuType_ = 0x29;
    data_020d9af0.state_ = 7;
    MaterielMenu_WINDOW_MANAGER::getSingleton()->titleFlag_ = 1;
}

THUMB int __cmd_dqv_0212922c::isEnd()
{
    if (data_020d9af0.state_ == 8) {
        MaterielMenu_WINDOW_MANAGER::getSingleton()->titleFlag_ = 0;
        return true;
    }
    return false;
}

__cmd_dqv_0212922c g_cmd_dqv_0212922c;
