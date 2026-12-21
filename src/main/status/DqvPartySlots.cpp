// Dragon Quest V: the party's places (main 0x02037658-0x02037CD8, DQV's own; the
// file name is ours). Ten players, a flag for each, and the lists of slots
// that make the walking party (4), the wagon (7) and two more places for
// the type-4 members. A member's index counts through those lists in order.
#pragma ipa file
#include "main/status/DqvPartyMoney.hpp"

THUMB DqvPartySlots::DqvPartySlots()
{
}

THUMB DqvPartySlots::~DqvPartySlots()
{
}

THUMB void DqvPartySlots::clear()
{
    for (int i = 0; i < 10; i++) {
        member_[i].clear();
    }
    for (int i = 0; i < 4; i++) {
        unk_3340[i] = -1;
    }
    for (int i = 0; i < 7; i++) {
        unk_3350[i] = -1;
    }
    for (int i = 0; i < 2; i++) {
        unk_336c[i] = -1;
    }
}

THUMB int DqvPartySlots::add(int charaNo, int front)
{
    if (front) {
        for (int i = 0; i < 8; i++) {
            if (!member_[i].check(1)) {
                unkfunc_dqv_020377ac(i, charaNo);
                return 1;
            }
        }
    } else {
        for (int i = 8; i < 10; i++) {
            if (!member_[i].check(1)) {
                unkfunc_dqv_020377ac(i, charaNo);
                return 1;
            }
        }
    }
    return 0;
}

THUMB void DqvPartySlots::remove(int index)
{
    int slot = getSlot(index);
    player_[slot].store();
    member_[slot].clear();
    compact(index);
}

THUMB void DqvPartySlots::store(int index)
{
    player_[getSlot(index)].store();
}

THUMB void DqvPartySlots::unkfunc_dqv_020377ac(int slot, int charaNo)
{
    player_[slot].setup(charaNo);
    member_[slot].flag_ |= 1;
    place(slot);
}

THUMB void DqvPartySlots::place(int slot)
{
    if (isType4(slot)) {
        for (int i = 0; i < 2; i++) {
            if (unk_336c[i] == -1) {
                unk_336c[i] = slot;
                return;
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        if (unk_3340[i] == -1) {
            unk_3340[i] = slot;
            return;
        }
    }
    for (int i = 0; i < 7; i++) {
        if (unk_3350[i] == -1) {
            unk_3350[i] = slot;
            return;
        }
    }
}

THUMB void DqvPartySlots::compact(int index)
{
    int n = 0;
    int count = getCount3340();
    for (int i = 0; i < count; i++) {
        if (n == index) {
            unk_3340[i] = -1;
        }
        n++;
    }
    for (int i = 0; i < 3; i++) {
        if (unk_3340[i] == -1) {
            dss::swap(&unk_3340[i], &unk_3340[i + 1]);
        }
    }
    count = getCount3350();
    for (int i = 0; i < count; i++) {
        if (n == index) {
            unk_3350[i] = -1;
        }
        n++;
    }
    for (int i = 0; i < 6; i++) {
        if (unk_3350[i] == -1) {
            dss::swap(&unk_3350[i], &unk_3350[i + 1]);
        }
    }
    count = getCount336c();
    for (int i = 0; i < count; i++) {
        if (n == index) {
            unk_336c[i] = -1;
        }
        n++;
    }
    for (int i = 0; i < 1; i++) {
        if (unk_336c[i] == -1) {
            dss::swap(&unk_336c[i], &unk_336c[i + 1]);
        }
    }
}

THUMB int DqvPartySlots::getSlot(int index)
{
    int slots[13] = { -1 };
    for (int i = 0; i < 13; i++) {
        slots[i] = -1;
    }
    int n = 0;
    int count1 = getCount3340();
    for (int i = 0; i < count1; i++) {
        slots[n] = unk_3340[i];
        n++;
    }
    int count2 = getCount3350();
    for (int i = 0; i < count2; i++) {
        slots[n] = unk_3350[i];
        n++;
    }
    int count3 = getCount336c();
    for (int i = 0; i < count3; i++) {
        slots[n] = unk_336c[i];
        n++;
    }
    return slots[index];
}

THUMB int DqvPartySlots::unkfunc_dqv_02037a14(int index)
{
    return unk_3340[index];
}

THUMB int DqvPartySlots::unkfunc_dqv_02037a20(int index)
{
    return unk_3350[index];
}

THUMB int DqvPartySlots::unkfunc_dqv_02037a30(int index)
{
    return unk_336c[index];
}

THUMB void DqvPartySlots::setOrder(int a, int b, int c, int d)
{
    int front[4] = { -1, -1, -1, -1 };
    if (a != -1) {
        front[0] = getSlot(a);
    }
    if (b != -1) {
        front[1] = getSlot(b);
    }
    if (c != -1) {
        front[2] = getSlot(c);
    }
    if (d != -1) {
        front[3] = getSlot(d);
    }
    int rest[7];
    for (int i = 0; i < 7; i++) {
        rest[i] = -1;
    }
    int n = 0;
    int count = getPartyCount();
    for (int i = 0; i < count; i++) {
        int slot = getSlot(i);
        if (front[0] != slot && front[1] != slot && front[2] != slot && front[3] != slot) {
            rest[n++] = slot;
        }
    }
    for (int i = 0; i < 4; i++) {
        unk_3340[i] = front[i];
    }
    for (int i = 0; i < 7; i++) {
        unk_3350[i] = rest[i];
    }
}

THUMB int DqvPartySlots::getCount()
{
    int count = getCount3340();
    count += getCount3350();
    return count + getCount336c();
}

THUMB int DqvPartySlots::getPartyCount()
{
    return getCount3340() + getCount3350();
}

THUMB int DqvPartySlots::getCount3340()
{
    int count = 0;
    for (int i = 0; i < 4; i++) {
        if (unk_3340[i] != -1) {
            count++;
        }
    }
    return count;
}

THUMB int DqvPartySlots::getCount3350()
{
    int count = 0;
    for (int i = 0; i < 7; i++) {
        if (unk_3350[i] != -1) {
            count++;
        }
    }
    return count;
}

THUMB int DqvPartySlots::getCount336c()
{
    int count = 0;
    for (int i = 0; i < 2; i++) {
        if (unk_336c[i] != -1) {
            count++;
        }
    }
    return count;
}

THUMB int DqvPartySlots::isIn3340(int slot)
{
    for (int i = 0; i < 4; i++) {
        if (unk_3340[i] != -1 && slot == unk_3340[i]) {
            return 1;
        }
    }
    return 0;
}

THUMB int DqvPartySlots::isIn3350(int slot)
{
    for (int i = 0; i < 7; i++) {
        if (unk_3350[i] != -1 && slot == unk_3350[i]) {
            return 1;
        }
    }
    return 0;
}

THUMB int DqvPartySlots::isIn336c(int slot)
{
    for (int i = 0; i < 2; i++) {
        if (unk_336c[i] != -1 && slot == unk_336c[i]) {
            return 1;
        }
    }
    return 0;
}

THUMB int DqvPartySlots::isGrowType(int slot)
{
    status::PlayerStatus* player = getPlayer(slot);
    if (player->haveStatusInfo_.haveStatus_.isGrowType()) {
        return 1;
    }
    return 0;
}

THUMB int DqvPartySlots::isType3(int slot)
{
    if (getPlayer(slot)->haveStatusInfo_.haveStatus_.type_ == 3) {
        return 1;
    }
    return 0;
}

THUMB int DqvPartySlots::isType4(int slot)
{
    if (getPlayer(slot)->haveStatusInfo_.haveStatus_.type_ == 4) {
        return 1;
    }
    return 0;
}

THUMB status::PlayerStatus* DqvPartySlots::getPlayer(int index)
{
    return &player_[index];
}

THUMB void DqvPartySlots::unkfunc_dqv_02037cac(int index, int v)
{
    unk_3340[index] = v;
}

THUMB void DqvPartySlots::unkfunc_dqv_02037cb8(int index, int v)
{
    unk_3350[index] = v;
}

THUMB void DqvPartySlots::unkfunc_dqv_02037cc8(int index, int v)
{
    unk_336c[index] = v;
}
