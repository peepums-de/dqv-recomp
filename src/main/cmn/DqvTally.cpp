// Dragon Quest V: the slime race's betting slip (0x020F2F24, see the header); DQV's, not in DQIV
#include "main/cmn/DqvTally.hpp"

DqvTally data_020f2f24;

THUMB void DqvTally::clear()
{
    unk_4c = 0;
    unk_50 = 0;
    won_ = 0xff;
    sixth_ = 0xff;
    mode_ = 0;
    total_ = 0;
    unk_40 = 0;
    unk_44 = 0x98;
    for (int i = 0; i < 15; i++) {
        entry_[i].unk_00 = 0;
        entry_[i].count_ = 0;
    }
}

THUMB void DqvTally::resetMode6()
{
    int keep = unk_50;
    clear();
    mode_ = 6;
    unk_40 = 0;
    unk_50 = keep;
}

THUMB void DqvTally::resetMode5()
{
    clear();
    mode_ = 5;
    unk_40 = 0;
}

THUMB void DqvTally::resetMode6Flag()
{
    int keep = unk_50;
    clear();
    mode_ = 6;
    unk_40 = 1;
    unk_50 = keep;
}

THUMB int DqvTally::add(int i)
{
    if (total_ < 50) {
        entry_[i].count_++;
        total_++;
        return 1;
    }
    return 0;
}

THUMB int DqvTally::remove(int i)
{
    if (entry_[i].count_ != 0) {
        entry_[i].count_--;
        total_--;
        return 1;
    }
    return 0;
}
