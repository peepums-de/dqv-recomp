// Dragon Quest V: not in DQIV (main 0x02035080-0x02035A38). A tile's
// encounters: the tile's record of dq5ds_encount_data.dat as fifteen
// monster groups, the group picked by their weights and the monsters
// brewed from it (the special groups from dq5ds_encount_special.dat).
#include "main/encount/Encount.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Random.hpp"

static int pickWeighted(unsigned char* weights, unsigned char count);
static int countOf(int kind);

THUMB encount::Encount::Tile::Tile()
{
}

THUMB encount::Encount::Tile::~Tile()
{
}

THUMB void encount::Encount::Tile::unkfunc_dqv_020350a0(int tileId, int a)
{
    clearMonsters();
    if (tileId == -1) {
        tileId = 0;
    }
    tileId_ = tileId;
    readTable(a);
    pickGroup();
    if (a) {
        brewSpecial();
        brewGroup();
        brewMonsters();
    }
}

THUMB void encount::Encount::Tile::unkfunc_dqv_020350e0(int tileId, TIME_ZONE timeZone, int a)
{
    clearMonsters();
    if (tileId == -1) {
        tileId = 0;
    }
    tileId_ = tileId;
    timeZone_ = timeZone;
    readTable(a);
    pickGroup();
    if (a) {
        brewSpecial();
        brewGroup();
        brewMonsters();
    }
}

THUMB void encount::Encount::Tile::clearMonsters()
{
    for (int i = 0; i < 4; i++) {
        monsterIndex_[i] = 0;
        monsterCount_[i] = 0;
        slotGroup_[i] = 0;
    }
}

// DQV: an index drawn by the weights
THUMB static int pickWeighted(unsigned char* weights, unsigned char count)
{
    unsigned char table[0x100];
    int n = 0;
    for (unsigned char i = 0; i < count; i++) {
        for (unsigned char j = 0; j < weights[i]; j++) {
            table[n] = i;
            n++;
        }
    }
    return table[dssrand::rand(n)];
}

THUMB void encount::Encount::Tile::readTable(int counts)
{
    EncountTableRecord* record = EncountTableData::get(tileId_);
    level_ = record->level_;
    rate_ = (signed char)((record->flags0f_ & 0x70) >> 4);
    unk_08 = (signed char)((record->flags0e_ & 4) >> 2);
    eventType_ = (signed char)(record->flags0e_ & 1);
    eventEncount_ = (signed char)((record->flags0e_ & 8) >> 3);
    music_ = record->music_;
    unkfunc_dqv_02035430();
    groups_[0].weight_ = (signed char)(record->weight_[0] & 7);
    groups_[0].monster_ = record->monster_[0];
    groups_[0].count_ = (signed char)((record->unk_15 & 0x78) >> 3);
    groups_[1].weight_ = (signed char)((record->weight_[0] & 0x38) >> 3);
    groups_[1].monster_ = record->monster_[1];
    groups_[1].count_ = (signed char)(record->count_[0] & 0xf);
    groups_[2].weight_ = (signed char)(record->weight_[1] & 7);
    groups_[2].monster_ = record->monster_[2];
    groups_[2].count_ = (signed char)((record->count_[0] & 0xf0) >> 4);
    groups_[3].weight_ = (signed char)((record->weight_[1] & 0x38) >> 3);
    groups_[3].monster_ = record->monster_[3];
    groups_[3].count_ = (signed char)(record->count_[1] & 0xf);
    groups_[4].weight_ = (signed char)(record->weight_[2] & 7);
    groups_[4].monster_ = record->monster_[4];
    groups_[4].count_ = (signed char)((record->count_[1] & 0xf0) >> 4);
    groups_[5].weight_ = (signed char)((record->weight_[2] & 0x38) >> 3);
    groups_[5].monster_ = record->monster_[5];
    groups_[5].count_ = (signed char)(record->count_[2] & 0xf);
    groups_[6].weight_ = (signed char)(record->weight_[3] & 7);
    groups_[6].monster_ = record->monster_[6];
    groups_[6].count_ = (signed char)((record->count_[2] & 0xf0) >> 4);
    groups_[7].weight_ = (signed char)((record->weight_[3] & 0x38) >> 3);
    groups_[7].monster_ = record->monster_[7];
    groups_[7].count_ = (signed char)(record->count_[3] & 0xf);
    groups_[8].weight_ = (signed char)(record->weight_[4] & 7);
    groups_[8].monster_ = record->monster_[8];
    groups_[8].count_ = (signed char)((record->count_[3] & 0xf0) >> 4);
    groups_[9].weight_ = (signed char)((record->weight_[4] & 0x38) >> 3);
    groups_[9].monster_ = record->monster_[9];
    groups_[9].count_ = (signed char)(record->count_[4] & 0xf);
    groups_[14].weight_ = (signed char)(record->unk_15 & 7);
    groups_[14].monster_ = record->special;
    groups_[14].count_ = (signed char)((record->flags0e_ & 2) >> 1);
    if (counts) {
        groups_[0].count_ = countOf(groups_[0].count_);
        groups_[1].count_ = countOf(groups_[1].count_);
        groups_[2].count_ = countOf(groups_[2].count_);
        groups_[3].count_ = countOf(groups_[3].count_);
        groups_[4].count_ = countOf(groups_[4].count_);
        groups_[5].count_ = countOf(groups_[5].count_);
        groups_[6].count_ = countOf(groups_[6].count_);
        groups_[7].count_ = countOf(groups_[7].count_);
        groups_[8].count_ = countOf(groups_[8].count_);
        groups_[9].count_ = countOf(groups_[9].count_);
    }
}

THUMB void encount::Encount::Tile::setup(int tileId)
{
    tileId_ = tileId;
    EncountTableRecord* record = EncountTableData::get(tileId_);
    level_ = record->level_;
    rate_ = (signed char)((record->flags0f_ & 0x70) >> 4);
    unk_08 = (signed char)((record->flags0e_ & 4) >> 2);
    eventType_ = (signed char)(record->flags0e_ & 1);
    eventEncount_ = (signed char)((record->flags0e_ & 8) >> 3);
    music_ = record->music_;
}

THUMB void encount::Encount::Tile::unkfunc_dqv_02035430()
{
    EncountTableRecord* record = EncountTableData::get(tileId_);
    switch ((signed char)((record->flags0e_ & 0x30) >> 4)) {
    case 0:
        if (dssrand::rand(32) == 0) {
            unk_10 = 1;
        } else if (dssrand::rand(32) == 0) {
            unk_10 = 2;
        } else {
            unk_10 = 0;
        }
        break;
    case 1:
        if (dssrand::rand(32) == 0) {
            unk_10 = 1;
        } else if (dssrand::rand(4) == 7) {
            unk_10 = 2;
        } else {
            unk_10 = 0;
        }
        break;
    case 2:
        if (dssrand::rand(4) == 0) {
            unk_10 = 1;
        } else if (dssrand::rand(32) == 0) {
            unk_10 = 2;
        } else {
            unk_10 = 0;
        }
        break;
    case 3:
        if (dssrand::rand(4) == 0) {
            unk_10 = 1;
        } else if (dssrand::rand(4) == 0) {
            unk_10 = 2;
        } else {
            unk_10 = 0;
        }
        break;
    case 6:
        unk_10 = 0;
        break;
    }
}

THUMB void encount::Encount::Tile::pickGroup()
{
    unsigned char weights[11] = {0};
    for (int i = 0; i < 11; i++) {
        weights[i] = 0;
    }
    for (int i = 0; i < 10; i++) {
        weights[i] = groups_[i].weight_;
    }
    weights[10] = groups_[14].weight_;
    group_ = pickWeighted(weights, 11);
}

THUMB void encount::Encount::Tile::brewSpecial()
{
    if (group_ != 10) {
        return;
    }
    if (groups_[14].count_ != 0 && (unsigned int)(timeZone_ - 3) <= 1) {
        groups_[14].monster_ = groups_[14].count_;
    }
    special_.setup(groups_[14].monster_);
    monsterIndex_[0] = special_.monster_[0];
    monsterCount_[0] = special_.count_[0];
    monsterIndex_[1] = special_.monster_[1];
    monsterCount_[1] = special_.count_[1];
    monsterIndex_[2] = special_.monster_[2];
    monsterCount_[2] = special_.count_[2];
    monsterIndex_[3] = special_.monster_[3];
    monsterCount_[3] = special_.count_[3];
}

THUMB void encount::Encount::Tile::brewGroup()
{
    if (group_ >= 5 && group_ <= 9) {
        monsterIndex_[0] = groups_[group_].monster_;
        monsterCount_[0] = groups_[group_].count_;
        monsterIndex_[1] = 0;
        monsterCount_[1] = 0;
        monsterIndex_[2] = 0;
        monsterCount_[2] = 0;
        monsterIndex_[3] = 0;
        monsterCount_[3] = 0;
    }
}

THUMB void encount::Encount::Tile::brewMonsters()
{
    if (group_ <= 4) {
        int max = pickCount();
        int group = group_;
        for (;;) {
            if (!addMonster(group, max + 1)) {
                break;
            }
            group = pickSmallGroup();
        }
    }
}

THUMB int encount::Encount::Tile::pickCount()
{
    EncountTableRecord* record = EncountTableData::get(tileId_);
    unsigned char weights[3];
    weights[0] = (record->flags0e_ & 0xc0) >> 6;
    weights[1] = record->flags0f_ & 3;
    weights[2] = (record->flags0f_ & 0xc) >> 2;
    return pickWeighted(weights, 3) + 1;
}

THUMB int encount::Encount::Tile::pickSmallGroup()
{
    unsigned char weights[5] = {0};
    for (int i = 0; i < 5; i++) {
        weights[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        weights[i] = groups_[i].weight_;
    }
    return pickWeighted(weights, 5);
}

THUMB int encount::Encount::Tile::addMonster(int group, int max)
{
    for (int i = 0; i < 4; i++) {
        if (i < max) {
            if (monsterCount_[i] == 0) {
                monsterIndex_[i] = groups_[group].monster_;
                monsterCount_[i]++;
                slotGroup_[i] = group;
                return 1;
            } else if (monsterCount_[i] != 0 && group == slotGroup_[i]
                       && monsterCount_[i] < (unsigned short)groups_[group].count_) {
                monsterCount_[i]++;
                return 1;
            }
        }
    }
    return 0;
}

THUMB int encount::Encount::Tile::unkfunc_dqv_020357bc(int level)
{
    unsigned int count = EncountTableData::s_table.count_;
    int list[128] = {0};
    for (int i = 0; i < 128; i++) {
        list[i] = 0;
    }
    int n = 0;
    int max = dss::clamp(level - dssrand::rand(3) - 4, 7, 45);
    for (unsigned int i = 0; i < count; i++) {
        int lv = EncountTableData::get(i)->level_;
        if (lv >= 7 && lv <= max) {
            list[n] = i;
            n++;
        }
    }
    return list[dssrand::rand(n)];
}

THUMB int encount::Encount::Tile::unkfunc_dqv_02035854(int lo, int hi)
{
    unsigned int count = EncountTableData::s_table.count_;
    int list[128] = {0};
    for (int i = 0; i < 128; i++) {
        list[i] = 0;
    }
    int n = 0;
    int* entry = list;
    do {
        for (unsigned int i = 0; i < count; i++) {
            if ((signed char)((EncountTableData::get(i)->flags0e_ & 8) >> 3) != 1) {
                int lv = EncountTableData::get(i)->level_;
                if (lv >= lo && lv <= hi) {
                    *entry++ = i;
                    n++;
                }
            }
        }
        lo--;
        hi--;
    } while (n == 0);
    return list[dssrand::rand(n)];
}

THUMB encount::Encount::Special::Special()
{
}

THUMB encount::Encount::Special::~Special()
{
}

THUMB void encount::Encount::Special::setup(int index)
{
    EncountSpecialRecord* record = EncountSpecialData::get(index);
    monster_[0] = record->monster;
    count_[0] = countOf((signed char)(record->count_[0] & 7));
    count_[0] = (signed char)(record->count_[0] & 7);
    monster_[1] = record->monster2_[0];
    count_[1] = countOf((signed char)((record->count_[0] & 0x38) >> 3));
    count_[1] = (signed char)((record->count_[0] & 0x38) >> 3);
    monster_[2] = record->monster2_[1];
    count_[2] = countOf((signed char)(record->count_[1] & 7));
    count_[2] = (signed char)(record->count_[1] & 7);
    monster_[3] = record->monster2_[2];
    count_[3] = countOf((signed char)((record->count_[1] & 0x38) >> 3));
    count_[3] = (signed char)((record->count_[1] & 0x38) >> 3);
}

// DQV: a group's count from its kind (4-7: a random one)
THUMB static int countOf(int kind)
{
    switch (kind) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    case 4:
        return dssrand::rand(2) + 1;
    case 5:
        return dssrand::rand(2) + 2;
    case 6:
        return dssrand::rand(3) + 2;
    case 7:
        return dssrand::rand(4) + 4;
    case 8:
        return 8;
    }
    return 0;
}
