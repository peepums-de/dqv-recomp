// Dragon Quest V: not in DQIV (main 0x02032550-0x02032718). data_020d4718:
// story flags (the bank, the monster keeper, the mini medals and the like),
// a mode with the hero's icon and the shop table that go with it, and two
// short arrays a script command fills.
#include "main/global/DqvGlobal.hpp"
#include "main/status/HaveStatus.hpp"

DqvMenuBg data_020d4718;

THUMB DqvMenuBg::DqvMenuBg()
{
    unk_04 = 0;
    flag_.clear();
}

THUMB DqvMenuBg::~DqvMenuBg()
{
}

THUMB void DqvMenuBg::initialize()
{
    unkfunc_dqv_020326dc(0);
    for (int i = 0; i < 3; i++) {
        unk_1a[i] = -1;
    }
    for (int i = 0; i < 9; i++) {
        unk_08[i] = 0;
    }
}

THUMB void DqvMenuBg::setUseBank(int flag)
{
    if (flag) {
        flag_.flag_ |= 2;
    } else {
        flag_.flag_ &= ~2;
    }
}

THUMB int DqvMenuBg::isUseBank()
{
    return flag_.check(2);
}

THUMB void DqvMenuBg::unkfunc_dqv_020325b4(int flag)
{
    if (flag) {
        flag_.flag_ |= 4;
    } else {
        flag_.flag_ &= ~4;
    }
}

THUMB int DqvMenuBg::unkfunc_dqv_020325cc()
{
    return flag_.check(4);
}

THUMB void DqvMenuBg::unkfunc_dqv_020325dc(int flag)
{
    if (flag) {
        flag_.flag_ |= 8;
    } else {
        flag_.flag_ &= ~8;
    }
}

THUMB int DqvMenuBg::unkfunc_dqv_020325f4()
{
    return flag_.check(8);
}

THUMB void DqvMenuBg::setMedalExplained(int flag)
{
    if (flag) {
        flag_.flag_ |= 0x10;
    } else {
        flag_.flag_ &= ~0x10;
    }
}

THUMB int DqvMenuBg::isMedalExplained()
{
    return flag_.check(0x10);
}

THUMB void DqvMenuBg::unkfunc_dqv_0203262c(int index, int flag)
{
    switch (index) {
    case 0:
        if (flag) {
            flag_.flag_ |= 0x20;
        } else {
            flag_.flag_ &= ~0x20;
        }
        break;
    case 1:
        if (flag) {
            flag_.flag_ |= 0x40;
            flag_.flag_ &= ~0x20;
        } else {
            flag_.flag_ &= ~0x40;
        }
        break;
    case 3:
        if (flag) {
            flag_.flag_ |= 0x80;
        } else {
            flag_.flag_ &= ~0x80;
        }
        break;
    case 4:
        break;
    }
}

THUMB int DqvMenuBg::unkfunc_dqv_0203268c(int index)
{
    switch (index) {
    case 0:
        return flag_.check(0x20);
    case 1:
        return flag_.check(0x40);
    case 3:
        return flag_.check(0x80);
    case 4:
        break;
    }
    return 1;
}

THUMB void DqvMenuBg::unkfunc_dqv_020326dc(int a)
{
    unk_04 = a;
    if (unk_04 == 1) {
        status::HaveStatus::unk_flag_ = 0;
        data_020d445c = 0;
    }
    if (unk_04 == 2) {
        status::HaveStatus::unk_flag_ = 1;
        data_020d445c = 1;
    }
    if (unk_04 == 3) {
        status::HaveStatus::unk_flag_ = 1;
        data_020d445c = 2;
    }
}
