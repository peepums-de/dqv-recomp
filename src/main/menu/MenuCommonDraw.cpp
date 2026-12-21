// Dragon Quest V: from DQIV-DECOMP's src/main/menu/MenuCommonDraw.cpp, changed to DQV's
// DQV: the windows work on a member's index through DqvPartyApi (the party,
// or the members Luida's bar and the monster keeper hold, 999 with a
// record's index), and many more of them: the status, equipment, spells,
// abilities and items of a member, the party's HP/MP and attack/defence
// summaries, the money and play time. The functions other files call keep
// the names are ours or DQIV's, extern "C" as the overlays declare them.
#pragma ipa file
#include "main/menu/MenuCommonDraw.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/HaveAction.hpp"
#include "main/status/MemberStore.hpp"
#include "main/status/GameStatus.hpp"
#include "main/global/DqvGlobal.hpp"

// DqvPartyApi.cpp
extern "C" {
void setPartyMode(int mode);
void setPartyAccessMode(unsigned int mode);
int getPartyAccessMode();
unsigned int getPartyGold();
unsigned int getPartyCasinoCoins();
unsigned int func_0201caf0();
unsigned int func_0201cb0c();
int getPartyMemberCount(int kind);
int getPartyMemberIndex(int member);
int func_0201cce4(int member);
int func_0201cd88(int member);
int getPartyMemberItem(int member, int index);
int isPartyMemberType(int member, int state);
int getPartyMemberItemCount(int member);
int isPartyMemberItemEquipped(int member, int index);
int getPartyMemberEquipItem(int member, int type, int nth);
int isPartyMemberInState(int member, int state);
int getPartyMemberActionCount(int member, int kind);
int getPartyMemberAction(int member, int index);
int getPartyMemberActionByKind(int member, int index, int kind);
status::HaveStatusInfo* getPartyMemberStatusInfo(int member);
int getActionWordIndex(int action);
}
// a member record's stats (main 0x02032A90-)

extern "C" {
void drawPartyStatusWindows();
int getHpTextColorIndex(int member);
void drawFaceIcon(int icon, int x, int y);
void drawPartyMemberWindow(int member, int pos);
void drawMemberHpMpSummary(int member, int x, int y);
void drawMemberAttackDefenceSummary(int member, int x, int y);
void drawMemberLevelSummary(int member, int col, int w, int y);
// DqvMenuText.cpp
int getStatName(int kind);
int getMemberStat(int member, int stat, int current);
int getMemberClassName(int member);
int getMemberStateName(int member);
}

// The parts lists, named by address. They are defined in the order that,
// with the windows' initializers, gives DQV's .data and .rodata layout
// (docs/DECOMP.md, "Object order, the full model"; tools/object_order.py).
// only unkfunc_dqv_unused_0201b128 draws it (not in the ROM)
static MenuPartsEntry s_parts_02094670[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 0x60, 0x42, 0x18, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_02094590[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0x00, 0x00, 0x00, 0x00 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_020945ac[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 0x08, 0x10, 0xf0, 0x18 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_020946c4[] = {
    { 0x0a, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_02094734[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0xa0, 0xaa, 0x10, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x10, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_02094600[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0xd0, 0x08, 0x38, 0x0a },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_020945c8[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x14, 0x08, 0x60, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_02094902[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x08, 0x0a, 0x30, 0x0a },
    { 0x0d, 0x08, (short)0xf000, 1, 0x08, 0x20, 0x10, 0x0a },
    { 0x0f, 0x0a, (short)0xf000, 2, 0x10, 0x20, 0x28, 0x0a },
    { 0x0d, 0x08, (short)0xf000, 3, 0x08, 0x2e, 0x10, 0x0a },
    { 0x0f, 0x0a, (short)0xf000, 4, 0x10, 0x2e, 0x28, 0x0a },
    { 0x0d, 0x08, (short)0xf000, 5, 0x08, 0x3c, 0x30, 0x0a },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_020945e4[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x20, 0x00, 0x80, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_02094788[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 0x00, 0xaa, 0x40, 0x0c },
    { 0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x10, 0x0c },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_02094574[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x0c, 0x08, 0x10, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_020949d4[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x08, 0x0a, 0x30, 0x0a },
    { 0x0d, 0x08, (short)0xf000, 1, 0x08, 0x20, 0x10, 0x0a },
    { 0x0f, 0x0a, (short)0xf000, 2, 0x10, 0x20, 0x28, 0x0a },
    { 0x0d, 0x08, (short)0xf000, 3, 0x08, 0x2e, 0x10, 0x0a },
    { 0x0f, 0x0a, (short)0xf000, 4, 0x10, 0x2e, 0x28, 0x0a },
    { 0x0d, 0x08, (short)0xf000, 5, 0x08, 0x3c, 0x10, 0x0a },
    { 0x0d, 0x0b, (short)0xf000, 6, 0x00, 0x00, 0x08, 0x0a },
    { 0x0f, 0x0a, (short)0xf000, 7, 0x10, 0x3c, 0x28, 0x0a },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_0209461c[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 0x00, 0xaa, 0x40, 0x0c },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_02094638[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x08, 0x04, 0x30, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_02094654[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x20, 0x00, 0x0e, 0x0a },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_02094876[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0xa0, 0x08, 0x30, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 1, 0xd8, 0x08, 0x08, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 2, 0xe0, 0x08, 0x18, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_02094bcc[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x9c, 0x08, 0x30, 0x0a },
    { 0x0d, 0x08, (short)0xf000, 1, 0x9c, 0x20, 0x18, 0x0a },
    { 0x0f, 0x0a, (short)0xf000, 2, 0xb4, 0x20, 0x20, 0x0a },
    { 0x0d, 0x08, (short)0xf000, 3, 0xd4, 0x20, 0x08, 0x0a },
    { 0x0f, 0x0a, (short)0xf000, 4, 0xd4, 0x20, 0x20, 0x0a },
    { 0x0d, 0x08, (short)0xf000, 5, 0x9c, 0x2e, 0x18, 0x0a },
    { 0x0f, 0x0a, (short)0xf000, 6, 0xb4, 0x2e, 0x20, 0x0a },
    { 0x0d, 0x08, (short)0xf000, 7, 0xd4, 0x2e, 0x08, 0x0a },
    { 0x0f, 0x0a, (short)0xf000, 8, 0xd4, 0x2e, 0x20, 0x0a },
    { 0x0d, 0x08, (short)0xf000, 9, 0x9c, 0x42, 0x38, 0x0a },
    { 0x0d, 0x08, (short)0xf000, 10, 0xd4, 0x42, 0x08, 0x0a },
    { 0x0f, 0x0a, (short)0xf000, 11, 0xd4, 0x42, 0x20, 0x0a },
    { 0x0d, 0x08, (short)0xf000, 12, 0x9c, 0x50, 0x38, 0x0a },
    { 0x0d, 0x08, (short)0xf000, 13, 0xd4, 0x50, 0x08, 0x0a },
    { 0x0f, 0x0a, (short)0xf000, 14, 0xd4, 0x50, 0x20, 0x0a },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_020947dc[] = {
    { 0x0f, 0x08, (short)0xf000, 0, 0x08, 0x08, 0x10, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x10, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_020946a8[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 0xc0, 0xaa, 0x38, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_020946e0[] = {
    { 0x0f, 0x08, (short)0xf000, 0, 0x08, 0x08, 0x10, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x10, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_0209470a[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x10, 0x6a, 0x10, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x60, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_02094806[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x08, 0x03, 0x10, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 1, 0x08, 0x00, 0x08, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 2, 0x18, 0x03, 0x20, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_0209483e[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0xd0, 0x08, 0x10, 0x0a },
    { 0x0d, 0x08, (short)0xf000, 1, 0xdc, 0x08, 0x10, 0x0a },
    { 0x0f, 0x0a, (short)0xf000, 2, 0xdc, 0x08, 0x18, 0x0a },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_02094964[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x10, 0x5b, 0x78, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 1, 0xb8, 0x5b, 0x08, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 2, 0xc0, 0x5b, 0x08, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 3, 0xc8, 0x5b, 0x08, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 4, 0xd0, 0x5b, 0x08, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 5, 0xd8, 0x5b, 0x08, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 6, 0xe0, 0x5b, 0x08, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_0209468c[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x0c, 0x68, 0x48, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_02094b08[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x08, 0x08, 0x40, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0x08, 0x1c, 0x18, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x08, 0x3c, 0x18, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 3, 0x18, 0x16, 0x20, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 4, 0x20, 0x20, 0x08, 0x08 },
    { 0x0d, 0x0a, (short)0xf000, 5, 0x28, 0x20, 0x08, 0x08 },
    { 0x0d, 0x0a, (short)0xf000, 6, 0x30, 0x20, 0x08, 0x08 },
    { 0x0f, 0x0a, (short)0xf000, 7, 0x18, 0x28, 0x20, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 8, 0x18, 0x36, 0x20, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 9, 0x20, 0x40, 0x08, 0x08 },
    { 0x0d, 0x0a, (short)0xf000, 10, 0x28, 0x40, 0x08, 0x08 },
    { 0x0d, 0x0a, (short)0xf000, 11, 0x30, 0x40, 0x08, 0x08 },
    { 0x0f, 0x0a, (short)0xf000, 12, 0x18, 0x48, 0x20, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_02094cac[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x08, 0x0a, 0x40, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0x58, 0x0a, 0x10, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x68, 0x0a, 0x28, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 3, 0x38, 0x24, 0x58, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 4, 0x38, 0x34, 0x28, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 5, 0x00, 0x00, 0x08, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 6, 0x00, 0x00, 0x28, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 7, 0x38, 0x42, 0x28, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 8, 0x00, 0x00, 0x08, 0x10 },
    { 0x0f, 0x0b, (short)0xf000, 17, 0x00, 0x00, 0x28, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 9, 0x38, 0x4f, 0x18, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 10, 0x48, 0x4f, 0x20, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 11, 0x00, 0x00, 0x08, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 12, 0x68, 0x4f, 0x20, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 13, 0x38, 0x5c, 0x18, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 14, 0x48, 0x5c, 0x20, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 15, 0x00, 0x00, 0x08, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 16, 0x68, 0x5c, 0x20, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_02094a52[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x10, 0x08, 0x90, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0xa0, 0x08, 0x10, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 2, 0xa8, 0x08, 0x40, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 3, 0x10, 0x18, 0x90, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 4, 0xa0, 0x18, 0x10, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 5, 0xa8, 0x18, 0x40, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 6, 0x10, 0x30, 0x90, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 7, 0xa0, 0x30, 0x48, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 8, 0xe8, 0x30, 0x10, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 9, 0x10, 0x40, 0x90, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 10, 0x90, 0x40, 0x58, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 11, 0xe8, 0x40, 0x10, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_0209475e[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 0xb6, 0x8a, 0x38, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 1, 0x00, 0x00, 0x10, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_020948ae[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x08, 0x08, 0x40, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0x08, 0x18, 0x30, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 2, 0x18, 0x24, 0x20, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 3, 0x08, 0x30, 0x28, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 4, 0x18, 0x3c, 0x20, 0x10 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

static MenuPartsEntry s_parts_020947b2[] = {
    { 0x14, 0xc0, 0x0000, -1, 0x04, 0x10, 0x20, 0x18 },
    { 0x0c, 0xf1, 0x0000, 0, 0x00, 0x00, 0x20, 0x20 },
    { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
};

THUMB void drawMenuFrame(int x, int y, int w, int h, int lineY)
{
    s_parts_02094590[0].x_ = x;
    s_parts_02094590[0].y_ = y;
    s_parts_02094590[0].w_ = w;
    s_parts_02094590[0].h_ = h;
    drawMenuPartsPlain(s_parts_02094590, NULL);
    if (lineY > 0) {
        drawMenuFrameLine(x, lineY, w);
    }
}

// not in the ROM (dead-stripped), its parts list is still in .data
THUMB void unkfunc_dqv_unused_0201b128()
{
    drawMenuPartsPlain(s_parts_02094670, NULL);
}

THUMB void drawMenuFrameLine(int x, int y, int w)
{
    MenuPartsEntry parts[] = {
        { 0x16, 0x00, (short)0xf000, 0, 0x00, 0x00, 0x00, 0x00 },
        { 0xff, 0x00, 0x0000, 0, 0x00, 0x00, 0x00, 0x00 },
    };
    parts[0].x_ = x;
    parts[0].y_ = y;
    parts[0].w_ = w;
    drawMenuPartsPlain(parts, NULL);
}

// the party's small status windows (DQIV's drawPartyStatusWindows)
extern "C" THUMB void drawPartyStatusWindows()
{
    int mode = getPartyAccessMode();
    setPartyMode(2);
    int count = getPartyMemberCount(2);
    for (int i = 0; i < count; i++) {
        drawPartyMemberWindow(i, i);
        drawMenuFrame(i * 0x40, 0, 0x40, 0x50, 0x18);
    }
    setPartyAccessMode(mode);
}

// the member's text colour (DQIV's getHpTextColorIndex): 2 dead, 1 near death
extern "C" THUMB int getHpTextColorIndex(int member)
{
    int color = 0;
    if (isPartyMemberInState(member, 1) == 1) {
        color = 2;
    } else if (isPartyMemberInState(member, 2) == 1) {
        color = 1;
    }
    return color;
}

THUMB void drawMoneyWindow(int x, int y, int kind)
{
    MenuPartsEntry* parts = s_parts_02094788;
    int param[2] = { 0, (int)0xe0000071 };
    param[0] = getPartyGold();
    if (kind == 1) {
        param[0] = getPartyCasinoCoins();
        parts = s_parts_0209461c;
        param[1] = 0;
    }
    if (kind == 2) {
        param[0] = func_0201cb0c();
        parts = s_parts_0209461c;
        param[1] = 0;
    }
    if (data_020d432c.check(0x82) && !data_020d432c.check(0x84)) {
        param[0] = 0;
    }
    if (x == -1 && y == -1) {
        parts[0].x_ = 0xb6;
        if (kind != 1) {
            parts[0].w_ = 0x38;
        }
        setMenuDrawOffset(0, 0);
        drawMenuPartsColored(parts, param, g_menuTextColors[0]);
        drawMenuFrame(0xb0, 0xa0, 0x50, 0x20, -1);
    } else {
        parts[0].x_ = x + 6;
        if (kind != 1) {
            parts[0].w_ = 0x38;
        }
        drawMenuPartsColored(parts, param, g_menuTextColors[0]);
        drawMenuFrame(x, y, 0x50, 0x20, -1);
    }
}

// the member's status window (DQIV's drawCharaStatusWindow)
extern "C" THUMB void drawCharaStatusWindow(int member, int mode)
{
    MenuPartsEntry* parts = s_parts_0209483e;
    int x = 0;
    int y = 0;
    int frameX = 0x90;
    int frameY = 0;
    int lineY = 0x18;
    if (mode == 1) {
        setMenuDrawOffset(0, 0);
        x -= 0x90;
        y += 0x58;
        frameX = 0;
        frameY = 0x58;
        lineY = 0x70;
    }
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(member);
    int param[15] = {
        0, (int)0xe0000014, 0, (int)"\xff\xfe\xa7\x24\0\0\0", 0, (int)0xe0000015, 0, (int)"\xff\xfe\xa7\x24\0\0\0",
        0, (int)0xe0000019, (int)"\xff\xfe\xa8\x24\0\0\0", 0, (int)0xe000001a, (int)"\xff\xfe\xa8\x24\0\0\0", 0,
    };
    param[0] = getPartyMemberIndex(member) + 0x50000000;
    param[2] = info->haveStatus_.getHp();
    param[4] = info->haveStatus_.getHpMax();
    param[6] = info->haveStatus_.getMp();
    param[8] = info->haveStatus_.getMpMax();
    param[11] = info->getAttack(0);
    param[14] = info->getDefence(0);
    int level[3] = { (int)0xe0000016, (int)"\xff\xfe\xa8\x24\0\0\0", 0 };
    level[2] = info->haveStatus_.level_;
    int text = getMemberStateName(member);
    if (text) {
        level[0] = text;
        parts = s_parts_02094600;
    }
    drawMenuParts(s_parts_02094bcc, param, x, y, g_menuTextColors[getHpTextColorIndex(member)]);
    drawMenuParts(parts, level, x, y, g_menuTextColors[getHpTextColorIndex(member)]);
    drawMenuFrame(frameX, frameY, 0x70, 0x68, lineY);
}

// an icon (a member's face, or -1 to -3)
extern "C" THUMB void drawFaceIcon(int icon, int x, int y)
{
    int value = icon;
    drawMenuPartsAt(s_parts_020947b2, &value, x, y);
}

// a member's face with the marks of its state
extern "C" THUMB void drawMemberFace(int member, int x, int y)
{
    int color = 0;
    int value = 0;
    switch (member) {
    case -1:
        value = 0x5d;
        break;
    case -2:
        value = 0x5c;
        break;
    case -3:
        value = 0x5e;
        break;
    default:
        value = func_0201cce4(member);
        color = getHpTextColorIndex(member);
        break;
    }
    drawFaceIcon(value, x, y);
    if (member > -1) {
        if (isPartyMemberInState(member, 5) == 1 || isPartyMemberInState(member, 6) == 1) {
            value = 0xe0000039;
            drawMenuParts(s_parts_02094654, &value, x - 6, y + 0x14, g_menuTextColors[color]);
        }
        if (color == 2) {
            value = 0xe0000037;
            drawMenuParts(s_parts_02094654, &value, x - 6, y + 8, g_menuTextColors[color]);
            return;
        }
        if (isPartyMemberInState(member, 3) == 1 || isPartyMemberInState(member, 4) == 1) {
            value = 0xe0000038;
            drawMenuParts(s_parts_02094654, &value, x - 6, y + 8, g_menuTextColors[color]);
        }
    }
}

// a member's page: name, class, HP, MP and level (999: a kept member's record)
extern "C" THUMB void drawMemberPage(int member, int a, int index)
{
    int param[18] = { -1 };
    for (int i = 0; i < 18; i++) {
        param[i] = -1;
    }
    param[1] = (int)"\xff\xfe\xac\x24\0\0\0";
    param[2] = 0xe0000123;
    param[4] = 0xe0000113;
    param[5] = (int)"\xff\xfe\xa8\x24\0\0\0";
    param[6] = (int)"???";
    param[7] = 0xe0000118;
    param[8] = (int)"\xff\xfe\xa8\x24\0\0\0";
    param[9] = 0xe0000014;
    param[11] = (int)"\xff\xfe\xa7\x24\0\0\0";
    param[13] = 0xe0000015;
    param[15] = (int)"\xff\xfe\xa7\x24\0\0\0";
    int level;
    int color = 0;
    int face = 0;
    if (member == 999) {
        int store = getMemberStoreBase(index);
        MemberStore* rec = &g_MemberStore[store];
        int job = rec->unkfunc_02032d94();
        face = rec->unkfunc_02032c7c();
        int name;
        switch (rec->charaIndex_) {
        case 0x3a:
        case 0x3b:
            name = 0xe000010b;
            break;
        case 0x52:
            name = 0xe000010c;
            break;
        default:
            name = job + 0x60000000;
            break;
        }
        param[0] = store + 0x50000000;
        param[3] = name;
        param[10] = rec->status_.hp_;
        param[12] = rec->status_.hpMax_;
        param[14] = rec->status_.mp_;
        param[16] = rec->status_.mpMax_;
        switch (rec->unkfunc_02032df4()) {
        case 0x114:
            param[6] = 0xe0000114;
            break;
        case 0x115:
            param[6] = 0xe0000115;
            break;
        }
        level = rec->status_.level_;
    } else {
        getPartyMemberStatusInfo(member);
        face = func_0201cce4(member);
        param[0] = getPartyMemberIndex(member) + 0x50000000;
        param[3] = getMemberClassName(member);
        param[10] = getMemberStat(member, 7, 0);
        param[12] = getMemberStat(member, 8, 0);
        param[14] = getMemberStat(member, 9, 0);
        param[16] = getMemberStat(member, 10, 0);
        if (a == 0) {
            param[2] = 0xe0000066;
        }
        switch (func_0201cd88(member)) {
        case 0x114:
            param[6] = 0xe0000114;
            break;
        case 0x115:
            param[6] = 0xe0000115;
            break;
        }
        level = getMemberStat(member, 11, 0);
        color = getHpTextColorIndex(member);
    }
    param[17] = level;
    drawMenuPartsColored(s_parts_02094cac, param, g_menuTextColors[color]);
    drawMenuPartsAt(s_parts_020946c4, &face, 6, 0x28);
    drawMenuFrame(0, 0, 0x98, 0x70, 0x18);
}

// a member's strength, agility, protection, wisdom, luck, attack and defence
extern "C" THUMB void drawMemberStats(int member, int index)
{
    int stats[7] = { 2, 3, 4, 5, 6, 0, 1 };
    int param[3] = { -1 };
    for (int i = 0; i < 3; i++) {
        param[i] = -1;
    }
    if (member == 999) {
        MemberStore* rec = &g_MemberStore[getMemberStoreBase(index)];
        int values[7];
        values[0] = rec->status_.strength_;
        values[1] = rec->status_.agility_;
        values[2] = rec->status_.protection_;
        values[3] = rec->status_.wisdom_;
        values[4] = rec->status_.luck_;
        values[5] = rec->getAttack();
        values[6] = rec->getDefence();
        for (int j = 0; j < 7; j++) {
            param[0] = getStatName(stats[j]);
            param[1] = (int)"\xff\xfe\xa8\x24\0\0\0";
            param[2] = values[j];
            drawMenuParts(s_parts_02094876, param, 0, j * 14, g_menuTextColors[0]);
        }
    } else {
        for (int j = 0; j < 7; j++) {
            param[0] = getStatName(stats[j]);
            param[1] = (int)"\xff\xfe\xa8\x24\0\0\0";
            param[2] = getMemberStat(member, stats[j], 0);
            drawMenuParts(s_parts_02094876, param, 0, j * 14, g_menuTextColors[getHpTextColorIndex(member)]);
        }
    }
    drawMenuFrame(0x98, 0, 0x68, 0x70, -1);
}

// a member's equipment, experience and the money (DQIV's drawStatusEquipment)
extern "C" THUMB void drawStatusEquipment(int member, int mode)
{
    setMenuDrawOffset(0, 0);
    int items[5] = { -1 };
    for (int i = 0; i < 5; i++) {
        items[i] = -1;
    }
    for (int i = 0; i < 5; i++) {
        int item = getPartyMemberEquipItem(member, i, 0);
        if (item) {
            items[i] = item;
        }
    }
    int count = 0;
    int others[7] = { 0 };
    for (int i = 0; i < 7; i++) {
        others[i] = 0;
    }
    for (int i = 0; i < 7; i++) {
        others[i] = getPartyMemberEquipItem(member, 4, i);
        if (others[i]) {
            count++;
        }
    }
    int param[2] = { 0 };
    for (int i = 0; i < 2; i++) {
        param[i] = 0;
    }
    for (int i = 0; i < 5; i++) {
        if (items[i] != -1) {
            int x = 0;
            int y = i * 16;
            if (count > 1) {
                y -= (count - 1) * 16;
            }
            param[0] = 0xe000003c;
            param[1] = items[i] + 0x40000000;
            if (mode == 1) {
                x = 0x68;
            }
            drawMenuParts(s_parts_0209470a, param, x, y, g_menuTextColors[getHpTextColorIndex(member)]);
        }
    }
    int frameY = 0x60;
    int frameH = 0x60;
    if (count > 1) {
        for (int i = 1; i < 7; i++) {
            if (others[i]) {
                int x = 0;
                int y = i * 16 + 0x40 - (count - 1) * 16;
                if (mode == 1) {
                    x = 0x68;
                }
                param[1] = others[i] + 0x40000000;
                drawMenuParts(s_parts_0209470a, param, x, y, g_menuTextColors[getHpTextColorIndex(member)]);
            }
        }
        frameY -= (count - 1) * 16;
        frameH += (count - 1) * 16;
    }
    if (mode == 1) {
        drawMenuFrame(0x68, frameY, 0x98, frameH, -1);
        return;
    }
    drawMenuFrame(0, frameY, 0x98, frameH, -1);
    param[0] = 0xe0000124;
    param[1] = (int)"\xff\xfe\xa8\x24\0\0\0";
    drawMenuPartsColored(s_parts_02094734, param, g_menuTextColors[getHpTextColorIndex(member)]);
    int exp = getMemberStat(member, 12, 0);
    drawMenuPartsColored(s_parts_020946a8, &exp, g_menuTextColors[getHpTextColorIndex(member)]);
    param[0] = getPartyGold();
    param[1] = 0xe0000071;
    if (data_020d432c.check(0x82) && !data_020d432c.check(0x84)) {
        param[0] = 0;
    }
    drawMenuPartsColored(s_parts_0209475e, param, g_menuTextColors[getHpTextColorIndex(member)]);
    drawMenuFrame(0x98, 0xa0, 0x68, 0x20, -1);
    drawMenuFrame(0x98, 0x80, 0x68, 0x20, -1);
}

// a member's spells, in battle (mode 1) or in town (DQIV's drawStatusSpellList)
extern "C" THUMB void drawStatusSpellList(int member, int mode)
{
    int title = 0;
    status::HaveAction::ActionMode actionMode = status::HaveAction::getActionMode();
    if (mode == 1) {
        setMenuDrawOffset(0, 0);
        title = 0xe000001b;
        if (isPartyMemberType(member, 1) == 1) {
            title = 0xe000001c;
        }
        drawMenuPartsColored(s_parts_020945ac, &title, g_menuTextColors[0]);
        status::HaveAction::setBattleMode();
        int count = getPartyMemberActionCount(member, 2);
        for (int i = 0; i < count; i++) {
            int name = getActionWordIndex(getPartyMemberAction(member, i)) + 0x70000000;
            drawMenuParts(s_parts_020945e4, &name, (i % 2) * 0x80, (i / 2) * 12 + 0x34, g_menuTextColors[getHpTextColorIndex(member)]);
        }
    } else {
        title = 0xe000012c;
        if (isPartyMemberType(member, 1) == 1) {
            title = 0xe000012e;
        }
        drawMenuPartsColored(s_parts_020945ac, &title, g_menuTextColors[0]);
        status::HaveAction::setTownMode();
        int count = getPartyMemberActionCount(member, 1);
        for (int i = 0; i < count; i++) {
            int name = getActionWordIndex(getPartyMemberAction(member, i)) + 0x70000000;
            drawMenuParts(s_parts_020945e4, &name, (i % 2) * 0x80, (i / 2) * 12 + 0x34, g_menuTextColors[getHpTextColorIndex(member)]);
        }
    }
    status::HaveAction::setActionMode(actionMode);
    if (mode == 1) {
        drawMenuFrame(0, 0, 0x100, 0xc0, 0x28);
    } else {
        drawMenuFrame(0, 0, 0x100, 0x70, 0x28);
    }
}

// the party's money, casino coins, medals and the play time (DQIV's drawPartyMoneyAndPlayTime)
extern "C" THUMB void drawPartyMoney()
{
    int param[12] = {
        (int)0xe0000140, (int)"\xff\xfe\xa9\x24\0\0\0", 0, (int)0xe0000141, (int)"\xff\xfe\xa9\x24\0\0\0", 0,
        (int)0xe0000142, 0, (int)0xe0000071, (int)0xe0000143, 0, (int)0xe0000071,
    };
    param[2] = getPartyCasinoCoins();
    param[5] = func_0201cb0c();
    param[7] = getPartyGold();
    param[10] = func_0201caf0();
    if (data_020d432c.check(0x82) && !data_020d432c.check(0x84)) {
        param[2] = 0;
        param[5] = 0;
        param[7] = 0;
    }
    int time = status::g_Game.getPlayTime();
    int hours = time / 216000;
    int minutes = time % 216000 / 3600;
    int clock[7] = { (int)0xe0000144, 0, 0, 0, (int)"\xff\xfe\xa8\x24\0\0\0", 0, 0 };
    clock[1] = hours / 100;
    clock[2] = hours / 10 % 10;
    clock[3] = hours % 10;
    clock[5] = minutes / 10;
    clock[6] = minutes % 10;
    drawMenuPartsColored(s_parts_02094a52, param, g_menuTextColors[0]);
    drawMenuPartsColored(s_parts_02094964, clock, g_menuTextColors[0]);
    drawMenuFrame(0, 0, 0x100, 0x70, 0x28);
    drawMenuFrameLine(0, 0x50, 0x100);
}

// the party's HP and MP, four members a row (DQIV's drawPartyHpMpSummary)
extern "C" THUMB void drawPartyHpMpSummary(int mode)
{
    int count = getPartyMemberCount(0);
    int param[2] = { 0, (int)"\xff\xfe\xa8\x24\0\0\0" };
    int n = count > 4 ? 4 : count;
    if (mode == 1) {
        n = 1;
    }
    for (int i = 0; i < n; i++) {
        param[0] = i + 1;
        drawMenuParts(s_parts_020947dc, param, i * 0x40, 0, g_menuTextColors[getHpTextColorIndex(i)]);
        drawMemberHpMpSummary(i, i * 0x40, 0x10);
    }
    if (count < 5) {
        if (mode == 1) {
            drawMenuFrame(0, 0, 0x40, 0x70, -1);
            return;
        }
        drawMenuFrame(0, 0, count << 6, 0x70, -1);
        return;
    }
    drawMenuFrame(0, 0, 0x100, 0x70, -1);
    setMenuDrawOffset(0, 0);
    int rest = count - 4;
    if (rest > 4) {
        for (int i = 0; i < 4; i++) {
            drawMemberHpMpSummary(i + 4, i * 0x40, 0x60);
        }
        drawMenuFrame(0, 0x60, 0x100, 0x60, -1);
        rest = count - 8;
        for (int i = 0; i < rest; i++) {
            drawMemberHpMpSummary(i + 8, i * 0x40, 0);
        }
        drawMenuFrame(0, 0, (rest - 4) << 6, 0x60, -1);
        return;
    }
    for (int i = 0; i < rest; i++) {
        drawMemberHpMpSummary(i + 4, i * 0x40, 0x60);
    }
    drawMenuFrame(0, 0x60, rest << 6, 0x60, -1);
}

// the party's attack and defence, four members a row (DQIV's drawPartyAttackDefenceSummary)
extern "C" THUMB void drawPartyAttackDefence(int mode)
{
    int count = getPartyMemberCount(0);
    int param[2] = { 0, (int)"\xff\xfe\xa8\x24\0\0\0" };
    int n = count > 4 ? 4 : count;
    if (mode == 1) {
        n = 1;
    }
    for (int i = 0; i < n; i++) {
        param[0] = i + 1;
        drawMenuParts(s_parts_020946e0, param, i * 0x40, 0, g_menuTextColors[getHpTextColorIndex(i)]);
        drawMemberLevelSummary(i, i, 0x40, 0x58);
        drawMemberAttackDefenceSummary(i, i * 0x40, 0x10);
    }
    if (count < 5) {
        if (mode == 1) {
            drawMenuFrame(0, 0, 0x40, 0x70, -1);
            return;
        }
        drawMenuFrame(0, 0, count << 6, 0x70, -1);
        return;
    }
    drawMenuFrame(0, 0, 0x100, 0x70, -1);
    setMenuDrawOffset(0, 0);
    int rest = count - 4;
    if (rest > 4) {
        for (int i = 0; i < 4; i++) {
            drawMemberAttackDefenceSummary(i + 4, i * 0x40, 0x60);
            drawMemberLevelSummary(i + 4, i, 0x40, 0xa8);
        }
        drawMenuFrame(0, 0x60, 0x100, 0x60, -1);
        count = getPartyMemberCount(0) - 8;
        for (int i = 0; i < count; i++) {
            int m = i + 8;
            drawMemberAttackDefenceSummary(m, i * 0x40, 0);
            drawMemberLevelSummary(m, i, 0x40, 0x48);
        }
        drawMenuFrame(0, 0, (count - 4) << 6, 0x60, -1);
        return;
    }
    for (int i = 0; i < rest; i++) {
        drawMemberAttackDefenceSummary(i + 4, i * 0x40, 0x60);
        drawMemberLevelSummary(i + 4, i, 0x40, 0xa8);
    }
    drawMenuFrame(0, 0x60, rest << 6, 0x60, -1);
}

// a member's items, the equipped ones marked
extern "C" THUMB void drawMemberItems(int member)
{
    setMenuDrawOffset(0, 0);
    if (member != 999) {
        int count = getPartyMemberItemCount(member);
        int item = 0;
        for (int i = 0; i < count; i++) {
            item = getPartyMemberItem(member, i) + 0x40000000;
            int x = (i % 2) * 0x78;
            int y = (i / 2) * 8 + (i / 2) * 5;  // the font's 8 and 5 between lines
            if (isPartyMemberItemEquipped(member, i) == 1) {
                int mark = 0xe000003c;
                drawMenuParts(s_parts_02094574, &mark, x, y, g_menuTextColors[getHpTextColorIndex(member)]);
            }
            drawMenuParts(s_parts_020945c8, &item, x, y, g_menuTextColors[getHpTextColorIndex(member)]);
        }
    }
    drawMenuFrame(0, 0, 0xf0, 0x60, -1);
}

// a member's abilities, three a row
extern "C" THUMB void drawMemberAbilities(int member, int index)
{
    setMenuDrawOffset(0, 0);
    int name = 0;
    if (member == 999) {
        int count;
        status::HaveAction* actions = &g_MemberStore[getMemberStoreBase(index)].haveAction_;
        count = actions->getAllCount();
        for (int i = 0; i < count; i++) {
            name = actions->getHaveAction(i) + 0x70000000;
            drawMenuParts(s_parts_0209468c, &name, (i % 3) * 0x50, (i / 3) * 12, g_menuTextColors[0]);
        }
    } else {
        int count = getPartyMemberActionCount(member, 0);
        for (int i = 0; i < count; i++) {
            name = getPartyMemberActionByKind(member, i, 0) + 0x70000000;
            drawMenuParts(s_parts_0209468c, &name, (i % 3) * 0x50, (i / 3) * 12, g_menuTextColors[getHpTextColorIndex(member)]);
        }
    }
    drawMenuFrame(0, 0x60, 0x100, 0x60, -1);
}

// a member's small status window (DQIV's drawPartyMemberWindow)
extern "C" THUMB void drawPartyMemberWindow(int member, int pos)
{
    setMenuDrawOffset(0, 0);
    MenuPartsEntry* parts = s_parts_020949d4;
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(member);
    int param[8] = { 0, (int)0xe0000014, 0, (int)0xe0000015, 0, (int)0xe0000016, (int)"\xff\xfe\xa8\x24\0\0\0", 0 };
    param[0] = getPartyMemberIndex(member) + 0x50000000;
    param[2] = info->getHp();
    param[4] = info->getMp();
    param[7] = info->haveStatus_.level_;
    int text = getMemberStateName(member);
    if (text) {
        parts = s_parts_02094902;
        param[5] = text;
    }
    drawMenuParts(parts, param, pos << 6, 0, g_menuTextColors[getHpTextColorIndex(member)]);
}

// a member's HP and MP in the summary
extern "C" THUMB void drawMemberHpMpSummary(int member, int x, int y)
{
    int param[13] = {
        0, (int)0xe0000014, (int)0xe0000015, 0, (int)"@\x81\x5c", (int)"@\x81\x5c", (int)"@\x81\x5c",
        0, 0, (int)"@\x81\x5c", (int)"@\x81\x5c", (int)"@\x81\x5c", 0,
    };
    param[0] = getPartyMemberIndex(member) + 0x50000000;
    param[3] = getMemberStat(member, 7, 0);
    param[7] = getMemberStat(member, 8, 0);
    param[8] = getMemberStat(member, 9, 0);
    param[12] = getMemberStat(member, 10, 0);
    drawMenuParts(s_parts_02094b08, param, x, y, g_menuTextColors[getHpTextColorIndex(member)]);
}

// a member's attack and defence in the summary
extern "C" THUMB void drawMemberAttackDefenceSummary(int member, int x, int y)
{
    int param[5];
    param[0] = getPartyMemberIndex(member) + 0x50000000;
    param[1] = getStatName(0);
    param[2] = getMemberStat(member, 0, 0);
    param[3] = getStatName(1);
    param[4] = getMemberStat(member, 1, 0);
    drawMenuParts(s_parts_020948ae, param, x, y, g_menuTextColors[getHpTextColorIndex(member)]);
}

// a member's level (or state) in the summary
extern "C" THUMB void drawMemberLevelSummary(int member, int col, int w, int y)
{
    int param[3] = { (int)0xe0000016, (int)"\xff\xfe\xa8\x24\0\0\0", 0 };
    param[2] = getMemberStat(member, 11, 0);
    MenuPartsEntry* parts = s_parts_02094806;
    int text = getMemberStateName(member);
    if (text) {
        parts = s_parts_02094638;
        param[0] = text;
    }
    drawMenuParts(parts, param, w * col, y, g_menuTextColors[getHpTextColorIndex(member)]);
}
