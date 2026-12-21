// Dragon Quest V: not in DQIV (main 0x020422E0-0x02042B88). The surechigai
// envoys (DQIV's EnvoyManager) and the museum: the towns' specialties, the
// points and level they give (Fe, Fu, Be, Pe), the pictures the level shows.
#include "main/global/DqvMuseum.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/status/GameFlag.hpp"

int isGoodsCollected(int item);      // ov019: the goods' "collected" flag

DqvMuseum020f0ed8 data_020f0ed8;

// DQV: the towns: their maps and their objects (map, object), read by initialize
// as a run of halfwords
unsigned short data_02097788[51][2] = {
    {0x276, 0x37AB}, {0x276, 0x37AC}, {0x276, 0x37AD}, {0x276, 0x37AE},
    {0x276, 0x37AF}, {0x276, 0x37B0}, {0x276, 0x37B1}, {0x276, 0x37B2},
    {0x276, 0x37B3}, {0x276, 0x37B4}, {0x276, 0x37B5}, {0x276, 0x37B6},
    {0x279, 0x37E3}, {0x279, 0x37E4}, {0x279, 0x37E5}, {0x279, 0x37E6},
    {0x279, 0x37E7}, {0x279, 0x37E8}, {0x279, 0x37E9}, {0x279, 0x37EA},
    {0x27A, 0x37FE}, {0x27B, 0x380E}, {0x27B, 0x380F}, {0x27B, 0x3810},
    {0x27B, 0x3811}, {0x27B, 0x3812}, {0x27C, 0x381F}, {0x27D, 0x3829},
    {0x27D, 0x382A}, {0x27D, 0x382B}, {0x27D, 0x382C}, {0x27D, 0x382D},
    {0x27D, 0x382E}, {0x27D, 0x382F}, {0x27D, 0x3830}, {0x27D, 0x3831},
    {0x27D, 0x3832}, {0x27D, 0x3833}, {0x27D, 0x3834}, {0x27D, 0x3835},
    {0x27D, 0x3836}, {0x27D, 0x3837}, {0x27D, 0x3838}, {0x27D, 0x3839},
    {0x27D, 0x383A}, {0x27D, 0x383B}, {0x27D, 0x383C}, {0x27D, 0x383D},
    {0x27D, 0x383E}, {0x27D, 0x383F}, {0x27D, 0x3840},
};

THUMB DqvMuseum020f0ed8::DqvMuseum020f0ed8()
{
}

THUMB DqvMuseum020f0ed8::~DqvMuseum020f0ed8()
{
}

// DQV: the towns' maps and objects are read from the table as a run of halfwords
// (two post-increments a town), the specialty is none yet
THUMB void DqvMuseum020f0ed8::initialize()
{
    myEnvoy_.clear();
    for (int i = 0; i < 24; i++) {
        envoy_[i].clear();
    }
    const unsigned short* p = data_02097788[0];
    for (int i = 0; i < 51; i++) {
        unsigned short map = *p++;
        unsigned short uid = *p++;
        town_[i].unk_00 = map;
        town_[i].unk_02 = uid;
        town_[i].unk_04 = 0;
    }
    level_ = 0;
    score_ = 0;
    fe_ = 0;
    fu_ = 0;
    be_ = 0;
    pe_ = 0;
}

THUMB void DqvMuseum020f0ed8::unkfunc_dqv_020423b8(int index)
{
    envoy_[index].clear();
    for (int i = 0; i < 23; i++) {
        if (envoy_[i].enable_ == 0) {
            for (; i < 23; i++) {
                envoy_[i] = envoy_[i + 1];
            }
            envoy_[23].clear();
            break;
        }
    }
    unkfunc_dqv_0204265c();
}

THUMB int DqvMuseum020f0ed8::findEnvoy(int id)
{
    for (int i = 0; i < 24; i++) {
        if (envoy_[i].enable_ == 1 && id == envoy_[i].unk_04) {
            return i;
        }
    }
    return -1;
}

THUMB int DqvMuseum020f0ed8::unkfunc_dqv_020424b4()
{
    int count = 0;
    for (int i = 0; i < 24; i++) {
        if (envoy_[i].enable_ == 1) {
            count++;
        }
    }
    return count;
}

THUMB int DqvMuseum020f0ed8::unkfunc_dqv_020424d0()
{
    for (int i = 0; i < 24; i++) {
        if (envoy_[i].enable_ == 0) {
            return i;
        }
    }
    return -1;
}

THUMB void DqvMuseum020f0ed8::unkfunc_dqv_020424f0()
{
    savedEnvoy_ = myEnvoy_;
}

THUMB void DqvMuseum020f0ed8::unkfunc_dqv_02042568()
{
    myEnvoy_ = savedEnvoy_;
}

THUMB void DqvMuseum020f0ed8::unkfunc_dqv_020425e0()
{
    savedEnvoy_.clear();
}

THUMB int DqvMuseum020f0ed8::unkfunc_dqv_020425f0(int mapUid)
{
    for (int i = 0; i < 51; i++) {
        if (mapUid == town_[i].unk_02) {
            return i;
        }
    }
    return -1;
}

THUMB int DqvMuseum020f0ed8::findSpecialty(int item)
{
    for (int i = 0; i < 26; i++) {
        if (item == town_[i].unk_04) {
            return i;
        }
    }
    return -1;
}

THUMB int DqvMuseum020f0ed8::unkfunc_dqv_02042640()
{
    if (level_ == 0) {
        unkfunc_dqv_020426d4();
    }
    return level_;
}

// DQV walks the envoys by a pointer and multiplies the town index (an unsigned
// 27 + i keeps mwcc from reducing it to a second pointer); i before e: r4, r5
THUMB void DqvMuseum020f0ed8::unkfunc_dqv_0204265c()
{
    SurechigaiData::load();
    town_[26].unk_04 = SurechigaiData::get(myEnvoy_.unk_0c)->unk_00;
    int i = 0;
    DqvEnvoy* e = envoy_;
    for (; i < 24; i++, e++) {
        town_[(unsigned int)(27 + i)].unk_04 = SurechigaiData::get(e->unk_0c)->unk_00;
    }
    SurechigaiData::unload();
}

THUMB void DqvMuseum020f0ed8::unkfunc_dqv_020426d4()
{
    unkfunc_dqv_0204265c();
    unkfunc_dqv_020426e4();
}

THUMB void DqvMuseum020f0ed8::unkfunc_dqv_020426e4()
{
    MeisanhinData::load();
    DqvUnk020f2490::Entry* town = town_;
    for (int i = 0; i < 51; i++) {
        dss::memcpy(&town->record_, getSpecialty(town_[i].unk_04), sizeof(MeisanhinRecord));
        town++;
    }
    unkfunc_dqv_02042774();
    MeisanhinData::unload();
}

THUMB MeisanhinRecord* DqvMuseum020f0ed8::getSpecialty(int item)
{
    MeisanhinRecord* records = MeisanhinData::get(0);
    unsigned int count = MeisanhinData::s_table.count_;
    for (unsigned int i = 1; i < count; i++) {
        MeisanhinRecord* record = &records[i];
        if (item == record->item_) {
            return record;
        }
    }
    return records;
}

THUMB void DqvMuseum020f0ed8::unkfunc_dqv_02042774()
{
    signed char counts[0x108];
    level_ = 0;
    score_ = 0;
    fe_ = 0;
    fu_ = 0;
    be_ = 0;
    pe_ = 0;
    DqvUnk020f2490::Entry* town = town_;
    for (int k = 0; k < 0x108; k++) {
        counts[k] = 0;
    }
    for (int i = 0; i < 51; i++, town++) {
        int place;
        MeisanhinRecord* record = &town->record_;
        switch (town->unk_00) {
        case 0x276:
            place = 1;
            break;
        case 0x279:
            place = 2;
            break;
        case 0x27A:
            place = 3;
            break;
        default:
            place = -1;
            break;
        }
        if (town->unk_04 == 0) {
            place = -1;
        }
        if (place != -1) {
            signed char* count = &counts[town->unk_04];
            if (*count == 0) {
                score_ += (signed char)(record->flags24_ & 0xf);
            } else {
                score_ += (signed char)((record->flags_ & 0x70) >> 4);
            }
            score_ += record->score_;
            int pe = (signed char)((record->flags_ & 0xc) >> 2) - place;
            if (pe > 0) {
                pe = 0;
            }
            pe_ += pe;
            be_ += record->be_;
            fu_ += record->fu_;
            fe_ += record->fe_;
            (*count)++;
        }
    }
    score_ += pe_;
    if (score_ >= 400) {
        level_ = 5;
    }
    if (score_ >= 350 && score_ <= 399) {
        level_ = 4;
    }
    if (score_ >= 220 && score_ <= 349) {
        level_ = 3;
    }
    if (score_ >= 80 && score_ <= 219) {
        level_ = 2;
    }
    if (score_ <= 79) {
        level_ = 1;
    }
    unkfunc_dqv_02042adc();
}

THUMB int DqvMuseum020f0ed8::unkfunc_dqv_02042928()
{
    if (fe_ >= fu_ && fe_ >= be_) {
        return 0;
    }
    if (fu_ >= fe_ && fu_ >= be_) {
        return 1;
    }
    return 2;
}

THUMB int DqvMuseum020f0ed8::unkfunc_dqv_0204295c(int a, int value)
{
    int index = unkfunc_dqv_020425f0(a);
    if (index == -1) {
        return -1;
    }
    DqvUnk020f2490::Entry* town = &town_[index];
    int old = town->unk_04;
    town->unkfunc_dqv_02042098(value);
    return old;
}

THUMB void DqvMuseum020f0ed8::unkfunc_dqv_02042990(DqvEnvoyData* data, int value)
{
    unk_1f60 = value;
    if (data == 0) {
        return;
    }
    dss::memcpy(&received_, data, sizeof(DqvEnvoyData));
    int index = findEnvoy(received_.unk_04);
    if (index == -1) {
        index = unkfunc_dqv_020424d0();
        if (index == -1) {
            return;
        }
    }
    DqvEnvoy* envoy = &envoy_[index];
    envoy->enable_ = 1;
    envoy->unk_04 = received_.unk_04;
    envoy->unk_08 = received_.unk_08;
    envoy->unk_0c = received_.unk_0c;
    envoy->unk_0d = received_.unk_0d;
    envoy->setName((const char*)received_.name_);
    envoy->setTitle((const char*)received_.heroName_);
    envoy->setText((const char*)received_.comment_);
    unk_14b8[received_.unk_0c - 1] = 1;
}

THUMB int DqvMuseum020f0ed8::unkfunc_dqv_02042a38(int a)
{
    int count = 0;
    DqvUnk020f2490::Entry* town = town_;
    for (int i = 0; i < 51; i++, town++) {
        if (a == town->unk_00 && town->unk_04 != 0) {
            count++;
        }
    }
    return count;
}

THUMB int DqvMuseum020f0ed8::unkfunc_dqv_02042a64(int a, int b)
{
    int count = 0;
    DqvUnk020f2490::Entry* town = town_;
    for (int i = 0; i < 51; i++, town++) {
        if (a == town->unk_00 && b == town->unk_04) {
            count++;
        }
    }
    return count;
}

THUMB int DqvMuseum020f0ed8::unkfunc_dqv_02042a90(int a)
{
    if (unkfunc_dqv_02042a64(0x276, a) != 12) {
        return 0;
    }
    if (unkfunc_dqv_02042a64(0x279, a) != 8) {
        return 0;
    }
    if (unkfunc_dqv_02042a64(0x27A, a) == 1) {
        return 1;
    }
    return 0;
}

THUMB void DqvMuseum020f0ed8::unkfunc_dqv_02042adc()
{
    SurechigaiData::load();
    for (int i = 1; i < 64; i++) {
        if (unk_14b8[i - 1] == 1) {
            continue;
        }
        SurechigaiRecord* record = SurechigaiData::get(i);
        if ((signed char)((record->flags_ & 0x1c) >> 2) > level_) {
            continue;
        }
        switch ((signed char)(record->flags_ & 3)) {
        case 0:
            unk_14b8[i - 1] = 1;
            break;
        case 1:
        case 2:
            if (data_020d432c.check(isGoodsCollected(record->item_)) == 1) {
                unk_14b8[i - 1] = 1;
            }
            break;
        case 3:
            break;
        }
    }
    SurechigaiData::unload();
}
