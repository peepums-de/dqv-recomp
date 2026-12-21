// Dragon Quest V: from DQIV-DECOMP's src/ov016/UnkMaterielMenuDraw/MaterielMenuDrawExtra.cpp, changed to
// DQV's (in main; the poker pages are gone, the diary slot and the fight stadium's bet are DQV's,
// unkfunc_dqv_0202a274 draws the quick save's slot)
#pragma ipa file
#include "ov016/UnkMaterielMenuDraw/MaterielMenuDrawExtra.hpp"
#include "main/menu/MenuBase.hpp"
#include "main/menu/MenuManager.hpp"
#include "main/menu/MenuPartsDraw.hpp"

// parts lists (their definition order sets the .data layout: under ipa file mwcc heapsorts the
// objects by size, see docs/DECOMP.md)
static MenuPartsEntry s_partsJournalSlotEmpty[] = {
    { 0x0f, 0x08, (short)0xf000, 0, 8, 0, 0xa, 0xa },
    { 0x0d, 0x0b, (short)0xf000, 7, 0, 0, 0xe, 0xa },
    { 0x0d, 0x0b, (short)0xf000, 1, 0, 0, 0x50, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsQuickSaveSlotHead[] = {
    { 0x0d, 0x0a, (short)0xf000, 1, 0x78, 0, 0x10, 0xa },
    { 0x0d, 0x08, (short)0xf000, 2, 0x8a, 0, 0xe, 0xa },
    { 0x0f, 0x0b, (short)0xf000, 3, 0, 0, 0x18, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsMessageColumnSmallRow[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0, 0, 0x90, 0xe },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsFightStadiumLineTall[] = {
    { 0x05, 0x00, (short)0xf000, 5, 0xb0, 0, 8, 8 },
    { 0x03, 0xd0, (short)0xf000, 0, 0xb0, 8, 8, 0x38 },
    { 0x05, 0x00, (short)0xf000, 0xb, 0xb0, 0x40, 8, 8 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsCenteredMessage[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 0, 0, 0, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsFightStadiumHand[] = {
    { 0x15, 0xb0, 0, 0, 0xdd, 0x26, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsNameEditCommentChar[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x18, 0, 0xc, 0xc },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsFightStadiumEntry[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x10, 0, 0x64, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 6, 0, 0, 0xa, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0x74, 0, 0xa, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 2, 0x7e, 0, 0x18, 0x24 },
    { 0x0d, 0x0b, (short)0xf000, 3, 0, 0, 0xa, 0x10 },
    { 0x0f, 0x0b, (short)0xf000, 4, 0, 0, 8, 0xe },
    { 0x0d, 0x0b, (short)0xf000, 5, 0, 0, 0xc, 0xe },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsQuickSaveSlot[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0, 0x50, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 4, 0x98, 0, 0x18, 0xa },
    { 0x0f, 0x0b, (short)0xf000, 8, 0, 0, 0xa, 0xa },
    { 0x0f, 0x0b, (short)0xf000, 9, 0, 0, 0xa, 0xa },
    { 0x0d, 0x0b, (short)0xf000, 5, 0, 0, 8, 0xa },
    { 0x0f, 0x0b, (short)0xf000, 6, 0, 0, 0xa, 0xa },
    { 0x0f, 0x0b, (short)0xf000, 7, 0, 0, 0xa, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsMessageColumnRow[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0, 0, 0x58, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsJournalSlotHead[] = {
    { 0x0d, 0x0a, (short)0xf000, 3, 0x78, 0, 0x10, 0xa },
    { 0x0d, 0x08, (short)0xf000, 4, 0x8a, 0, 0xe, 0xa },
    { 0x0f, 0x0b, (short)0xf000, 5, 0, 0, 0x18, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsNameEditCommentCursor[] = {
    { 0x15, 0xb0, 0, 0, 0, 0, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsFightStadiumCursor[] = {
    { 0x15, 0xb5, 0, 0, 0, 0, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsNameEditFieldChar[] = {
    { 0x0d, 0x05, (short)0xf000, 0, 0, 0, 0xc, 0xe },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsFightStadiumBetHand[] = {
    { 0x15, 0xb1, 0, 0, 0xdd, 0x26, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsJournalSlot[] = {
    { 0x0f, 0x08, (short)0xf000, 0, 8, 0, 0xe, 0xa },
    { 0x0d, 0x0b, (short)0xf000, 7, 0, 0, 0xe, 0xa },
    { 0x0d, 0x0b, (short)0xf000, 1, 0, 0, 0x50, 0xc },
    { 0x0f, 0x0a, (short)0xf000, 6, 0x98, 0, 0x18, 0xa },
    { 0x0f, 0x0b, (short)0xf000, 0xb, 0, 0, 0xa, 0xa },
    { 0x0f, 0x0b, (short)0xf000, 0xc, 0, 0, 0xa, 0xa },
    { 0x0d, 0x0b, (short)0xf000, 7, 0, 0, 8, 0xa },
    { 0x0f, 0x0b, (short)0xf000, 8, 0, 0, 0xa, 0xa },
    { 0x0f, 0x0b, (short)0xf000, 9, 0, 0, 0xa, 0xa },
    { 0x0d, 0x08, (short)0xf000, 0xa, 0x74, 0xc, 0x70, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsFightStadiumLineShort[] = {
    { 0x05, 0x00, (short)0xf000, 5, 0xb0, 0, 8, 8 },
    { 0x03, 0xd0, (short)0xf000, 0, 0xb0, 8, 8, 0x10 },
    { 0x05, 0x00, (short)0xf000, 0xb, 0xb0, 0x18, 8, 8 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsNameEditFieldCursor[] = {
    { 0x15, 0xb0, 0, 0, 0, 0, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsNameEditCharRow[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0, 0, 0x10, 0xc },
    { 0x0d, 0x08, (short)0xf000, 1, 0x10, 0, 0x10, 0xc },
    { 0x0d, 0x08, (short)0xf000, 2, 0x20, 0, 0x10, 0xc },
    { 0x0d, 0x08, (short)0xf000, 3, 0x30, 0, 0x10, 0xc },
    { 0x0d, 0x08, (short)0xf000, 4, 0x40, 0, 0x10, 0xc },
    { 0x0d, 0x08, (short)0xf000, 5, 0x58, 0, 0x10, 0xc },
    { 0x0d, 0x08, (short)0xf000, 6, 0x68, 0, 0x10, 0xc },
    { 0x0d, 0x08, (short)0xf000, 7, 0x78, 0, 0x10, 0xc },
    { 0x0d, 0x08, (short)0xf000, 8, 0x88, 0, 0x10, 0xc },
    { 0x0d, 0x08, (short)0xf000, 9, 0x98, 0, 0x10, 0xc },
    { 0x0d, 0x08, (short)0xf000, 0xa, 0xb0, 0, 0x28, 0xc },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_partsFightStadiumBetDigits[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0, 0, 0x38, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 1, 0, 0xc, 0x38, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};

THUMB void drawFightStadiumLayout(int flag)
{
    if (flag) {
        drawMenuPartsPlain(s_partsFightStadiumLineTall, 0);
    } else {
        drawMenuPartsPlain(s_partsFightStadiumLineShort, 0);
    }
}

THUMB void drawFightStadiumPanels(bool flag)
{
    if (flag) {
        drawMenuPartsPlain(s_partsFightStadiumBetHand, 0);
    } else {
        drawMenuPartsPlain(s_partsFightStadiumHand, 0);
    }
}

THUMB void drawMessageColumn(int* message, int count, int x, int y)
{
    int param = 0;
    s_partsMessageColumnRow[0].x_ = x;
    s_partsMessageColumnRow[0].y_ = y;
    for (int i = 0; i < count; i++) {
        param = message[i];
        drawMenuParts(s_partsMessageColumnRow, &param, 0, i * 16, 1);
    }
}

THUMB void drawMessageColumnSmall(int* message, int count, int x, int y)
{
    int param = 0;
    s_partsMessageColumnSmallRow[0].x_ = x;
    s_partsMessageColumnSmallRow[0].y_ = y;
    for (int i = 0; i < count; i++) {
        param = message[i];
        drawMenuParts(s_partsMessageColumnSmallRow, &param, 0, i * 14, 1);
    }
}

THUMB void drawFightStadiumEntry(int monsterID, int diameter, int index, int orderCount)
{
    if (monsterID < 0) {
        return;
    }
    const char* order[5] = { "", "\xff\xfe\x21\xff\0", "\xff\xfe\x22\xff\0", "\xff\xfe\x23\xff\0", "\xff\xfe\x24\xff\0" };
    int param[7];
    param[0] = monsterID + 0x60000000;
    param[1] = (int)"\xff\xfe\xa9\x24\0";
    param[2] = diameter / 10;
    param[3] = (int)"@.";
    param[4] = diameter % 10;
    param[5] = 0xe0000353;
    param[6] = (int)order[orderCount + 1];
    drawMenuParts(s_partsFightStadiumEntry, param, 0, index * 0x18 + 0x10, 1);
}

THUMB void drawFightStadiumCursor(int index)
{
    drawMenuPartsAt(s_partsFightStadiumCursor, 0, 0xc, index * 0x18 + 0x16);
}

THUMB void drawFightStadiumBetDigits(int coin, int x, int y, int flag)
{
    int param[2] = { 0xe0000352, 0 };
    param[1] = coin;
    if (flag) {
        param[0] = (int)"@";
    }
    drawMenuParts(s_partsFightStadiumBetDigits, param, x + 0xc0, y + 8, 1);
    if (flag != 0 && coin < 10) {
        param[0] = (int)"@";
        param[1] = 0;
        drawMenuParts(s_partsFightStadiumBetDigits, param, x + 0xb8, y + 8, 1);
    }
}

THUMB void drawCenteredMessage(int* message, int x, int y, int w, int h)
{
    s_partsCenteredMessage[0].x_ = x;
    s_partsCenteredMessage[0].y_ = y + ((h - y) >> 1);
    s_partsCenteredMessage[0].w_ = w;
    s_partsCenteredMessage[0].h_ = 10;
    drawMenuPartsColored(s_partsCenteredMessage, message, 1);
}

THUMB void drawJournalSlot(int index, char* name, int chapter, int level, int town, int time, int y, int flag)
{
    MenuPartsEntry* draw = s_partsJournalSlot;
    int mode;
    if (flag) {
        mode = 1;
    } else {
        mode = 2;
    }
    unsigned int hour = time / 216000;
    unsigned int minute = time % 216000 / 3600;
    int param[13];
    param[0] = index + 1;
    param[1] = (int)name;
    param[3] = (int)"\xff\xfe\xb9\x24\0";
    param[4] = 0xe0000016;
    param[5] = level;
    param[6] = hour / 100;
    param[7] = (int)"\xff\xfe\xa8\x24\0";
    param[8] = minute / 10;
    param[9] = minute % 10;
    param[10] = town;
    param[11] = hour % 100 / 10;
    param[12] = hour % 10;
    if (chapter == 0) {
        param[3] = (int)"";
    }
    if (town == -1) {
        param[10] = (int)"";
    }
    if (name == 0) {
        param[1] = 0xe0000262;
        draw = s_partsJournalSlotEmpty;
        if (flag) {
            mode = 2;
        } else {
            mode = 1;
        }
    } else {
        drawMenuParts(s_partsJournalSlotHead, param, 0x10, y + index * 0x1a, mode);
    }
    drawMenuParts(draw, param, 0x10, y + index * 0x1a, mode);
}

// DQV: the quick save's slot
THUMB void unkfunc_dqv_0202a274(char* name, int chapter, int level, int time)
{
    unsigned int hour = time / 216000;
    unsigned int minute = time % 216000 / 3600;
    int param[10];
    param[0] = (int)name;
    param[1] = (int)"\xff\xfe\xb9\x24\0";
    param[2] = 0xe0000016;
    param[3] = level;
    param[4] = hour / 100;
    param[5] = (int)"\xff\xfe\xa8\x24\0";
    param[6] = minute / 10;
    param[7] = minute % 10;
    param[8] = hour % 100 / 10;
    param[9] = hour % 10;
    if (chapter == 0) {
        param[1] = (int)"";
    }
    drawMenuParts(s_partsQuickSaveSlotHead, param, 0x10, 0x5a, 1);
    drawMenuParts(s_partsQuickSaveSlot, param, 0x10, 0x5a, 1);
}

THUMB void drawNameEditCharTable(int* name, int type)
{
    int y = 0x10;
    if (type == 1) {
        y += 0x18;
    }
    for (int i = 0; i < 6; i++) {
        int param[11];
        for (int j = 0; j < 11; j++) {
            param[j] = *name++;
        }
        drawMenuParts(s_partsNameEditCharRow, param, 0x18, i * 12 + 0x44 + y, 1);
    }
}

THUMB void drawNameEditField(int country, int* name, int count, int max, int mode, int flag)
{
    int i;
    int x = 0x8c - (max >> 1) * 14 - (max % 2) * 7;
    int y = 0x18;
    if (flag == 1) {
        x -= 8;
        y += 4;
    }
    for (i = 0; i < max; i++) {
        int param = 0;
        if (count < i) {
            param = (int)"@\x81Q";
            if (mode == 2) {
                param = (int)"@ ";
            }
        } else {
            param = name[i];
        }
        if (count != i) {
            drawMenuParts(s_partsNameEditFieldChar, &param, x + i * 12, y, 1);
        } else if (mode == 0) {
            drawMenuParts(s_partsNameEditFieldCursor, 0, x + i * 12 + 6, 0x28, 1);
        }
    }
}

THUMB void drawNameEditCommentField(int* name, int count)
{
    for (int i = 0; i < 45; i++) {
        int param = name[i];
        int x = 0;
        if (count < i) {
            param = (int)"@*";
            x = 2;
        }
        if (count != i) {
            drawMenuParts(s_partsNameEditCommentChar, &param, x + i % 15 * 14, i / 15 * 16 + 0xe, 1);
        } else {
            drawMenuParts(s_partsNameEditCommentCursor, 0, i % 15 * 14 + 0x1e, i / 15 * 16 + 0x1c, 1);
        }
    }
}

// not in the ROM (dead-stripped), its const locals stay in .rodata
THUMB void unkfunc_unused_1(int* param)
{
    const int unk0 = 0x10;
    const int unk1 = 0x90;
    const int unk2 = 0x58;
    const int unk3 = 0xe;
    s_partsMessageColumnRow[0].x_ = unk0 + unk1 + unk2 + unk3;
    drawMenuPartsPlain(s_partsMessageColumnRow, param);
}
