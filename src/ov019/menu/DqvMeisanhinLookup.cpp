// Dragon Quest V: not in DQIV. Overlay 19's look-ups in front of the materiel drawing: the tag mode's
// root menu (MenuDataCommon's getSuretigaiRootMenu, its table here), the specialty goods' records and
// flags, and a message by index (names ours)
#pragma ipa file
#include "main/menu/MenuDataCommon.hpp"
#include "main/status/GameFlag.hpp"
#include "main/global/DqvGlobal.hpp"
#include "ov016/UnkMaterielMenuDraw/MaterielMenuDraw.hpp"

using namespace menu;

const SuretigaiRootMenuTable suretigaiRootMenuTable_ = { { 0xe00003b6, 0xe00003b7, 0xe00003b8, 0xe00003b9, 0xe0000214 } };

THUMB int menu::MenuDataCommon::getSuretigaiRootMenu(int index)
{
    SuretigaiRootMenuTable table = suretigaiRootMenuTable_;
    return table.v[index];
}

// DQV: the goods' record (index 0-27), counting the ones the story adds
THUMB int getGoodsRecord(int index)
{
    signed char table[28] = { 3, 6, 9, 2, 12, 13, 7, 10, 28, 14, 11, 18, 17, 19, 20, 29,
                              21, 22, 32, 30, 23, 1, 5, 26, 24, 27, 31, 34 };
    signed char record = table[index];
    if (index == 0 && data_020d432c.check(0x2c5) == 1) {
        record++;
    }
    if (index == 6 && data_020d432c.check(0x2c6) == 1) {
        record++;
    }
    if (index == 9) {
        if (data_020d432c.check(0xec) == 1) {
            record++;
        }
        if (data_020d432c.check(0x259) == 1) {
            record += 2;
        }
    }
    if (index == 0x12 && data_020d432c.check(0x237) == 1) {
        record++;
    }
    if (index == 0x18 && data_020d432c.check(0x2c7) == 1) {
        record++;
    }
    return record;
}

// DQV: the goods' "collected" flag (by item)
THUMB int isGoodsCollected(int item)
{
    int flag = 0;
    if (item == 0xd6) {
        flag = 0x16e;
    }
    if (item == 0xd7) {
        flag = 0x94;
    }
    if (item == 0xdb) {
        flag = 0x52;
    }
    if (item == 0xdc) {
        flag = 0x2c5;
    }
    if (item == 0xdd) {
        flag = 0x188;
    }
    if (item == 0xde) {
        flag = 0x2c3;
    }
    if (item == 0xdf) {
        flag = 0x2d6;
    }
    if (item == 0xe0) {
        flag = 0x2c6;
    }
    if (item == 0xe1) {
        flag = 0x87;
    }
    if (item == 0xe2) {
        flag = 0xd0;
    }
    if (item == 0xe3) {
        flag = 0x2c4;
    }
    if (item == 0xe4) {
        flag = 0xc2;
    }
    if (item == 0xe5) {
        flag = 0xc9;
    }
    if (item == 0xe6) {
        flag = 0x12c;
    }
    if (item == 0xe7) {
        flag = 0x12c;
    }
    if (item == 0xe8) {
        flag = 0x12c;
    }
    if (item == 0xe9) {
        flag = 0x2d7;
    }
    if (item == 0xea) {
        flag = 0x131;
    }
    if (item == 0xeb) {
        flag = 0x134;
    }
    if (item == 0xec) {
        flag = 0x100;
    }
    if (item == 0xed) {
        flag = 0x2d5;
    }
    if (item == 0xee) {
        flag = 0x116;
    }
    if (item == 0xef) {
        flag = 0x170;
    }
    if (item == 0xf0) {
        flag = 0x19c;
    }
    if (item == 0xf1) {
        flag = 0x2c7;
    }
    if (item == 0xf2) {
        flag = 0x233;
    }
    if (item == 0xf3) {
        flag = 0x1e5;
    }
    if (item == 0xf4) {
        flag = 0xd2;
    }
    if (item == 0xf6) {
        flag = 0x173;
    }
    if (item == 0xf5) {
        flag = 0x108;
    }
    if (item == 0xf7) {
        flag = 0x1ec;
    }
    if (item == 0xf8) {
        flag = 0x15f;
    }
    if (item == 0xf9) {
        flag = 0x237;
    }
    if (item == 0xfa) {
        flag = 0x228;
    }
    return flag;
}

// DQV: a message by index (2-11)
THUMB int unkfunc_dqv_ov019_02178f7c(int index)
{
    int message = 0;
    switch (index) {
    case 11:
        message = 0xe0000361;
        break;
    case 10:
        message = 0xe0000362;
        break;
    case 9:
        message = 0xe0000363;
        break;
    case 8:
        message = 0xe0000364;
        break;
    case 7:
        message = 0xe0000365;
        break;
    case 6:
        message = 0xe0000366;
        break;
    case 5:
        message = 0xe0000367;
        break;
    case 4:
        message = 0xe0000368;
        break;
    case 3:
        message = 0xe0000369;
        break;
    case 2:
        message = 0xe000036a;
        break;
    }
    return message;
}
