#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

// DQV: kept by the save (ProfileCollect/ProfileDeliver); the town reads
// unk_28 and unk_7c (TownPlayerManager)
struct DqvUnk020d45f8 {
    unsigned char unk_00[0x10];
    VecFx32 unk_10;                             // 0x10
    VecFx32 unk_1c;                             // 0x1C
    VecFx32 unk_28;                             // 0x28
    VecFx32 unk_34;                             // 0x34
    VecFx32 unk_40;                             // 0x40
    int unk_4c[2];
    int unk_54;                                 // 0x54
    int unk_58;                                 // 0x58
    int unk_5c;                                 // 0x5C
    int unk_60[3];
    int unk_6c;                                 // 0x6C
    int unk_70;                                 // 0x70
    int unk_74;                                 // 0x74
    int unk_78;                                 // 0x78
    int unk_7c;                                 // 0x7C
};
extern DqvUnk020d45f8 data_020d45f8;
