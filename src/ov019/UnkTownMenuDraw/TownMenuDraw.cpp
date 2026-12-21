// Dragon Quest V: from DQIV-DECOMP's src/ov016/UnkTownMenuDraw/TownMenuDraw.cpp, changed to DQV's
// DQV: members are indices (main's getMemberStat reads their stats, 7/8
// HP, 9/10 MP, 11 the level); the face and the text colour are main's
// (drawMemberFace, getHpTextColorIndex); the item and spell lists come from main's
// party functions. DQV's own: the shop goods (unkfunc_dqv_ov019_02172ad0)
// and the setting labels (unkfunc_dqv_ov019_02172728). The part lists are
// named by their DQV addresses and defined in the order that, with the
// functions' initializers, gives DQV's .data and .rodata layout
// (docs/DECOMP.md, "Object order, the full model"; tools/object_order.py).
#pragma ipa file
#include "ov016/UnkTownMenuDraw/TownMenuDraw.hpp"
#include "ov016/TownMenuPlayerControl/TownMenuPlayerControl.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemUseManager.hpp"
#include "ov016/status/FukuroItemInfo.hpp"
#include "main/cmn/DqvUnk020a1618.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/menu/MenuBase.hpp"
#include "main/menu/MenuCommonDraw.hpp"
#include "main/menu/MenuDataCommon.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/ShopList.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseItem.hpp"

extern "C" int getHpTextColorIndex(int member);       // DQV: the member's text colour index
extern "C" void drawMemberFace(int member, int x, int y);        // DQV: the member's face (-1 to -3: the bag, the empty slot, the wagon)
extern "C" int func_0201c364(int itemType);     // DQV: DQIV's MenuDataCommon::getEquipKind
extern "C" int getMemberStat(int member, int stat, int);        // DQV: the member's status value
extern "C" int func_0201c5f4(int town);         // DQV: DQIV's MenuDataCommon::getRuraName
extern "C" int getItemTypeName(int item);         // DQV: DQIV's MenuDataCommon::getItemMessageNo
extern "C" int getItemEffectName(int item);         // DQV: DQIV's MenuDataCommon::getItemMessageNo2
extern "C" int getMemberStateName(int member);       // DQV: the member's condition message (0: none)
extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size (2: out of the wagon)
extern "C" int func_0201cb74();                 // DQV: the carriage is there
extern "C" int checkPartyMemberCarriage(int member, int);  // DQV: the member is out of the wagon (1)
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int func_0201cce4(int member);       // DQV: the member's icon
extern "C" int getPartyMemberItem(int member, int index);    // DQV: the member's item
extern "C" int isPartyMemberType(int member, int);  // DQV: the member's state
extern "C" int getPartyMemberItemCount(int member);       // DQV: how many items the member holds
extern "C" int partyMemberHasItem(int member, int item);     // DQV: the member holds the item
extern "C" int partyMemberWearsItem(int member, int item);     // DQV: the member has the item equipped
extern "C" int isPartyMemberItemEquipped(int member, int slot);     // DQV: 1 if the item is equipped
extern "C" int getPartyMemberEquipItem(int member, int type, int);        // DQV: the member's equipment of the type
extern "C" int getPartyMemberActionCount(int member, int);  // DQV: how many spells the member knows (1: in town)
extern "C" int getPartyMemberAction(int member, int index);    // DQV: the member's action
extern "C" int isActionOfKind(int action, int);  // DQV: DQIV's UseAction::isUsuallyUse
extern "C" int getPartyMemberTactics(int member);       // DQV: the member's tactics
extern "C" status::HaveStatusInfo* getPartyMemberStatusInfo(int index);    // DQV: the member's status
extern "C" int getSackItemCount();                 // DQV: how many items the bag holds
extern "C" int getSackItemNumber(int index);        // DQV: how many of the bag's item
extern "C" int getSackItem(int index, int page);      // DQV: the bag's item
extern "C" int getSackItemTotal(int item);         // DQV: how many the bag holds
extern "C" int getActionWordIndex(int action);       // DQV: UseAction::getWordDBIndex

int getCharaTextColorIndex(int member);
int getEquipCompareValues(int member, int item, int* param);
int getEquipSlotCompareValues(int member, int itemType, int* param);

static int s_equipTitles[4] = { 0xe000015f, 0xe0000161, 0xe0000162, 0xe0000163 };
static MenuPartsEntry s_parts_0217f7e0[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 0x50, 0x18, 0x18, 8 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217fa56[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x3c, 0x22, 0x68, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 1, 0xa8, 0x22, 0x28, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f818[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x38, 0x18, 0xe, 0xe },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217fefc[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0xa, 0x80, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0xc, 0x1a, 0x10, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x18, 0x1a, 0x40, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 3, 8, 0x32, 0x80, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 4, 0xa8, 0x32, 0x1c, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 5, 0xc8, 0x32, 0xc, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 6, 0xb0, 0x32, 0x44, 0x10 },
    { 0x0c, 0xf0, 0, 7, 0xd8, 4, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f850[] = {
    { 0x11, 0x00, 0, 0, 0, 0, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217fc08[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0x80, 0xa0, 0xc },
    { 0x0d, 0x08, (short)0xf000, 1, 8, 0x98, 0x48, 0xc },
    { 0x0d, 0x08, (short)0xf000, 2, 8, 0xa8, 0x28, 0xc },
    { 0x0f, 0x0a, (short)0xf000, 3, 0x30, 0xa8, 0x20, 0xc },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f888[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 2, 0x40, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217fc4e[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0, 0, 0x30, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0, 0x10, 0x10, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 2, 0, 0, 0x10, 0x10 },
    { 0x0f, 0x0b, (short)0xf000, 3, 0, 0, 0x10, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f8c0[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 2, 0x60, 0xe },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f620[] = {
    { 0x0e, 0x08, (short)0xf000, 0, 8, 0x78, 0xc0, 0x1c },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f8f8[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 0x94, 0x52, 0x48, 0xc },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217fc94[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0xa, 0x10, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 1, 0x10, 0xa, 0x20, 0xa },
    { 0x0d, 0x08, (short)0xf000, 2, 0x30, 0xa, 0x10, 0xa },
    { 0x0f, 0x0a, (short)0xf000, 3, 0x30, 0xa, 0x20, 0xa },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217fdd6[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0x80, 0xa0, 0xc },
    { 0x0d, 0x08, (short)0xf000, 1, 8, 0x98, 0x48, 0xc },
    { 0x0f, 0x0a, (short)0xf000, 2, 8, 0xa8, 0x18, 0xc },
    { 0x0d, 0x08, (short)0xf000, 3, 0x28, 0xa8, 0x10, 0xc },
    { 0x0f, 0x0a, (short)0xf000, 4, 0x30, 0xa8, 0x20, 0xc },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f658[] = {
    { 0x07, 0x00, (short)0xf000, 0x11, 8, 0, 0x30, 8 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static const int s_tactics[6] = { 0x90000001, 0x90000002, 0x90000005, 0x90000003, 0x90000004, 0x90000006 };
static MenuPartsEntry s_parts_0217fb7c[] = {
    { 0x0f, 0x08, (short)0xf000, 0, 0xc, 0, 0xa, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 1, 0, 0, 0xa, 0x10 },
    { 0x0f, 0x0b, (short)0xf000, 2, 0, 0, 0xa, 0x10 },
    { 0x0c, 0xf4, 0, 3, 0x10, 8, 0x18, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f6c8[] = {
    { 0x15, 0xb5, 0, 0, 0, 0, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f6ac[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 2, 0x4c, 0xe },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217fbc2[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x10, 0x98, 0x90, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 1, 0xa8, 0x98, 0x40, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x10, 0xa8, 0x90, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 3, 0xa8, 0xa8, 0x40, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f95a[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0x80, 0xa0, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 8, 0x98, 0xa0, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f604[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x14, 0x54, 0x60, 0xe },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f5e8[] = {
    { 0x11, 0x00, 0, 0, 0, 0, 0, 0 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217fad4[] = {
    { 0x14, 0xc0, 0, -0x1, 0, 8, 0x68, 0x18 },
    { 0x0e, 0x08, (short)0xf000, 0, 4, 8, 0x48, 0x18 },
    { 0x0c, 0xf0, 0, 1, 0x48, 0, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f984[] = {
    { 0x0f, 0x08, (short)0xf000, 0, 0, 0, 0x10, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 1, 0, 0, 0x10, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217fb0c[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0x80, 0xa0, 0xc },
    { 0x0d, 0x08, (short)0xf000, 1, 8, 0x98, 0xa0, 0xc },
    { 0x0d, 0x08, (short)0xf000, 2, 8, 0xa8, 0xa0, 0xc },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f674[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 0, 0, 0x10, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f690[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0x80, 0xa0, 0xc },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f700[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0xc, 0x54, 0, 0xe },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f71c[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0, 0x30, 8 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f8a4[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 8, 0x2c, 0xf8, 0xc },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217fd82[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0xa, 0x80, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0xc, 0x1a, 0x10, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x18, 0x1a, 0x40, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 3, 8, 0x32, 0x80, 0x10 },
    { 0x0c, 0xf0, 0, 4, 0xd8, 4, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f86c[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x18, 0, 0x80, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f754[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x50, 0xaa, 0x48, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f78c[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x18, 0x72, 0x50, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217fb44[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x1f, 0x27, 0x18, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 1, 0, 0, 0x10, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 2, 0x28, 0x27, 0x18, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f7a8[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x1f, 0x27, 0x30, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217fa02[] = {
    { 0x01, 0x00, (short)0xf000, 0, 0, 0, 0x58, 0x20 },
    { 0x07, 0x00, (short)0xf000, 0x19, 0x50, 8, 8, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f7c4[] = {
    { 0x0f, 0x09, (short)0xf000, 0, 0, 3, 0x20, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f7fc[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x14, 0x54, 0x60, 0xe },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217fe8c[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0xa, 0x80, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0xc, 0x1a, 0x10, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 2, 0x18, 0x1a, 0x40, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 3, 8, 0x32, 0x80, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 4, 0xc8, 0x32, 0xc, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 5, 0xb0, 0x32, 0x44, 0x10 },
    { 0x0c, 0xf0, 0, 6, 0xd8, 4, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f834[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 8, 0, 0xe8, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217fa80[] = {
    { 0x0e, 0x08, (short)0xf000, 0, 4, 8, 0x40, 0x18 },
    { 0x0c, 0xf0, 0, 1, 0x48, 0, 0x20, 0x20 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f8dc[] = {
    { 0x0e, 0x08, (short)0xf000, 0, 8, 0x78, 0xf0, 0x1c },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217faaa[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0xaa, 0x80, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 1, 0x88, 0xaa, 0x10, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f914[] = {
    { 0x14, 0xc0, 0, -0x1, 0, 8, 0x68, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f6e4[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0, 0, 0x30, 8 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f930[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x10, 0, 0x78, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0x80, 0, 0x70, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217fe2a[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x10, 0, 0x50, 0x10 },
    { 0x0f, 0x09, (short)0xf000, 1, 0x70, 0, 0x10, 0x10 },
    { 0x0f, 0x09, (short)0xf000, 2, 0x88, 0, 0x10, 0x10 },
    { 0x0f, 0x09, (short)0xf000, 3, 0xa0, 0, 0x10, 0x10 },
    { 0x0f, 0x09, (short)0xf000, 4, 0xb8, 0, 0x10, 0x10 },
    { 0x0f, 0x09, (short)0xf000, 5, 0xd0, 0, 0x10, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217ff7a[] = {
    { 0x14, 0xc0, 0, -0x1, 0, 0, 0x70, 0x38 },
    { 0x0c, 0xf1, 0, 0, -0x4, 0x10, 0x20, 0x20 },
    { 0x0d, 0x08, (short)0xf000, 1, 0x1c, 3, 0x50, 0x10 },
    { 0x0d, 0x09, (short)0xf000, 2, 0x1c, 0x10, 0x10, 0x10 },
    { 0x0d, 0x09, (short)0xf000, 3, 0x44, 0x10, 0x10, 0x10 },
    { 0x0d, 0x09, (short)0xf000, 4, 0x1c, 0x1a, 0x10, 0x10 },
    { 0x0d, 0x09, (short)0xf000, 5, 0x44, 0x1a, 0x10, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 6, 0x30, 0x10, 0x18, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 7, 0x50, 0x10, 0x18, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 8, 0x30, 0x1a, 0x18, 0x10 },
    { 0x0f, 0x0a, (short)0xf000, 9, 0x50, 0x1a, 0x18, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f63c[] = {
    { 0x0e, 0x08, (short)0xf000, 0, 8, 0, 0x38, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217fcda[] = {
    { 0x0f, 0x0a, (short)0xf000, 0, 0x12, 0, 0x12, 0x10 },
    { 0x0d, 0x0b, (short)0xf000, 1, 0, 0, 0x12, 0x10 },
    { 0x0f, 0x0b, (short)0xf000, 2, 0, 0, 0x12, 0x10 },
    { 0x0c, 0xf4, 0, 3, 0x28, 8, 0x18, 0x18 },
    { 0x0c, 0xf4, 0, 4, 8, 8, 0x18, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217fd2e[] = {
    { 0x0c, 0xf4, 0, 0, 8, 8, 0x18, 0x18 },
    { 0x0f, 0x08, (short)0xf000, 1, 0x24, 0x12, 8, 8 },
    { 0x0d, 0x0b, (short)0xf000, 2, 0, 0, 8, 8 },
    { 0x0f, 0x0b, (short)0xf000, 3, 0, 0, 8, 8 },
    { 0x0c, 0xf4, 0, 4, 0x40, 8, 0x18, 0x18 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f9ae[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 0x80, 0xa0, 0xc },
    { 0x0d, 0x08, (short)0xf000, 1, 8, 0x98, 0x48, 0xc },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f738[] = {
    { 0x07, 0x00, (short)0xf000, 0x11, 8, 0, 0x30, 8 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f770[] = {
    { 0x0d, 0x09, (short)0xf000, 0, 0x38, 0x28, 0x98, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217f9d8[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 8, 2, 0x58, 0x10 },
    { 0x0d, 0x0a, (short)0xf000, 1, 0x60, 2, 0x10, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
static MenuPartsEntry s_parts_0217fa2c[] = {
    { 0x0d, 0x08, (short)0xf000, 0, 0x76, 0, 0x20, 0x10 },
    { 0x0d, 0x08, (short)0xf000, 1, 0xd4, 0, 0x20, 0x10 },
    { 0xff, 0x00, 0, 0, 0, 0, 0, 0 },
};
THUMB void drawRootMenuButtonFrames(int x, int y, int flag)
{
    if (flag != 0) {
        for (int i = 0; i < 6; i++) {
            drawMenuFrame((i % 2) * 0x48 + 0x40, (i / 2) * 32 + 0x60, 0x48, 0x20, -1);
        }
        return;
    }
    drawMenuFrame(x, y, 0x48, 0x20, -1);
}

THUMB void drawRootMenuCommands(int type, int x)
{
    MenuPartsEntry kindPart = { 0x0c, 0xf4, 0, 0, 0, 0, 0x18, 0x18 };
    MenuPartsEntry namePart = { 0x0d, 0x08, (short)0xf100, 0, 4, 0, 0x30, 0xc };
    int name = 0;
    int kind = 0;
    if (type == -1) {
        for (int i = 0; i < 6; i++) {
            kind = menu::MenuDataCommon::getRootMenuKind(i);
            name = menu::MenuDataCommon::getRootMenuName(i);
            drawMenuPartAt(&kindPart, &kind, (i % 2) * 0x48 + 0x68, (i / 2) * 32 + 0x60);
            drawMenuPartAt(&namePart, &name, (i % 2) * 0x48 + 0x44, (i / 2) * 32 + 0x6a);
        }
        return;
    }
    TownMenuPlayerControl::getSingleton();
    kind = menu::MenuDataCommon::getRootMenuKind(type);
    name = menu::MenuDataCommon::getRootMenuName(type);
    if (x != -1) {
        drawMenuPartAt(&kindPart, &kind, x + 0x28, 0xa0);
        drawMenuPartAt(&namePart, &name, x + 4, 0xaa);
        return;
    }
    drawMenuPartAt(&kindPart, &kind, 0x68, 0xa0);
    drawMenuPartAt(&namePart, &name, 0x44, 0xaa);
    drawTownCommandCursor(0x40, 0xb0);
}

THUMB void drawPartyMemberIcon(int member, int x, int y)
{
    drawMemberFace(member, x, y);
}

THUMB void drawCharaItemNameList(int member)
{
    int x;
    int y;
    int param[2];
    setMenuDrawOffset(0, 0);
    int count = getPartyMemberItemCount(member);
    for (int i = 0; i < count; i++) {
        x = (i % 2) * 0x78;
        y = (i / 2) * 16;
        param[1] = getPartyMemberItem(member, i) + 0x40000000;
        if (isPartyMemberItemEquipped(member, i) == 1) {
            param[0] = 0xe000003c;
            drawMenuParts(s_parts_0217f700, param, x, y + 6, g_menuTextColors[0]);
        }
        drawMenuParts(s_parts_0217f604, &param[1], x, y + 6, g_menuTextColors[0]);
    }
}

THUMB void drawBagItemNameList()
{
    setMenuDrawOffset(0, 0);
    int pageNum = 1;
    int page = 0;
    if (getSackItemCount() > 6) {
        pageNum = 2;
    }
    for (int n = 0; n < pageNum; n++) {
        int count = status::FukuroItemInfo::getPageItemCount(page);
        for (int i = 0; i < count; i++) {
            int param = getSackItem(i, page) + 0x40000000;
            drawMenuParts(s_parts_0217f7fc, &param, (i % 2) * 0x78, (i / 2 + n * 3) * 16 + 6, g_menuTextColors[0]);
        }
        page++;
    }
}

THUMB void drawActiveCharaNameBar(int member, int mode, int fukuro, int flag)
{
    int x = 0;
    int y = 0xaa;
    int name = 0;
    int percent;
    int color = 0;
    if (mode == 1) {
        x = flag + 0x88;
    }
    if (member == -2) {
        name = 0x5000024d;
    } else if (TownMenuPlayerControl::getSingleton()->activeFukuro_ == 1 && fukuro == 0) {
        name = 0x5000024e;
    } else {
        int hp = getMemberStat(member, 7, 0);
        int hpMax = getMemberStat(member, 8, 0);
        percent = hp * 100 / hpMax;
        if (percent <= 0 && hp > 0) {
            percent = 1;
        }
        if (hp != 0 && hp > hpMax / 4 - 1 && percent < 0x1a) {
            percent = 0x1a;
        }
        name = getPartyMemberIndex(member) + 0x50000000;
        y = 0xa6;
        color = getCharaTextColorIndex(member);
        drawMenuParts(s_parts_0217f850, &percent, x, 0xb6, g_menuTextColors[color]);
        drawMenuParts(s_parts_0217f658, 0, x, y, g_menuTextColors[color]);
    }
    drawMenuParts(s_parts_0217f71c, &name, x, y, g_menuTextColors[color]);
}

THUMB void drawTargetCharaNameBar(int member)
{
    int y = 0xaa;
    int name = 0;
    int percent;
    int color = 0;
    if (TownMenuPlayerControl::getSingleton()->targetFukuro_ == 1) {
        name = 0x5000024e;
    } else {
        int hp = getMemberStat(member, 7, 0);
        int hpMax = getMemberStat(member, 8, 0);
        percent = hp * 100 / hpMax;
        if (percent <= 0 && hp > 0) {
            percent = 1;
        }
        if (hp > hpMax / 4 - 1 && percent < 0x1a) {
            percent = 0x1a;
        }
        name = getPartyMemberIndex(member) + 0x50000000;
        y = 0xa6;
        color = getCharaTextColorIndex(member);
        drawMenuParts(s_parts_0217f5e8, &percent, 0x88, 0xb6, g_menuTextColors[color]);
        drawMenuParts(s_parts_0217f738, 0, 0x88, y, g_menuTextColors[color]);
    }
    drawMenuParts(s_parts_0217f6e4, &name, 0x90, y, g_menuTextColors[color]);
}

THUMB void drawItemSlot(int item, int x, int y)
{
    int param[2];
    if (item != -1) {
        param[0] = item + 0x40000000;
        param[1] = item;
        drawMenuParts(s_parts_0217fa80, param, x, y, g_menuTextColors[0]);
    }
    drawMenuParts(s_parts_0217f914, 0, x, y, g_menuTextColors[0]);
}

THUMB void drawBagItemSlot(int item, int index, int x, int y)
{
    int param[2];
    param[0] = item + 0x40000000;
    param[1] = item;
    drawMenuParts(s_parts_0217fad4, param, x, y, g_menuTextColors[0]);
    if (getSackItemNumber(index) > 1) {
        int count = getSackItemNumber(index);
        drawMenuParts(s_parts_0217f7e0, &count, x, y, g_menuTextColors[0]);
    }
}

THUMB void drawItemEquippedMark(int index)
{
    int param = 0xe000003c;
    drawMenuParts(s_parts_0217f818, &param, ((index % 2) + 1) * 32 + (index % 2) * 0x58, (index / 2) * 8 + (index / 2) * 0x18, g_menuTextColors[0]);
}

THUMB void drawPageIndicator(int x, int pageMax, int page, int flag)
{
    MenuPartsEntry* parts = s_parts_0217fb7c;
    int param[5] = { page + 1, (int)"\xff\xfe\xa7\x24\0\0\0", pageMax + 1, 0xd, 0xc };
    if (flag == 1) {
        parts = s_parts_0217fcda;
    }
    drawMenuParts(parts, param, x, 0x78, g_menuTextColors[0]);
}

THUMB void drawPageIndicatorWide(int x, int pageMax, int page)
{
    int param[5] = { 0xc, page + 1, (int)"\xff\xfe\xa7\x24\0\0\0", pageMax + 1, 0xd };
    drawMenuParts(s_parts_0217fd2e, param, x, 0x78, g_menuTextColors[0]);
}

THUMB void drawMenuDescription(int index, int flag, int mode)
{
    int param = 0;
    if (flag != 0) {
        param = status::UseAction::getMenuMessage(index) + 0x30000000;
    } else {
        param = status::UseItem::getMenuMessage(index) + 0x20000000;
    }
    if (mode != 0) {
        if (TownMenuPlayerControl::getSingleton()->targetItem_ == -1) {
            param = 0xcc3cf;
        } else {
            param = 0xcc3d1;
        }
    }
    drawMenuPartsColored(s_parts_0217f620, &param, g_menuTextColors[0]);
}

THUMB void drawItemUsageInfo(int item)
{
    if (item == 0) {
        return;
    }
    setMenuDrawOffset(0, 0);
    int param[2];
    param[0] = getItemTypeName(item);
    param[1] = getItemEffectName(item);
    drawMenuPartsColored(s_parts_0217f95a, param, g_menuTextColors[0]);
}

THUMB void drawEquipCompareWindow(int member, int item, int itemType, int flag, int mode, int button)
{
    setMenuDrawOffset(0, 0);
    MenuPartsEntry* parts = 0;
    int param[6] = { -1 };
    for (int i = 0; i < 6; i++) {
        param[i] = -1;
    }
    if (item == -1) {
        parts = s_parts_0217fdd6;
        int equip = getEquipSlotCompareValues(member, itemType, param);
        param[0] = func_0201c364(itemType);
        if (equip == 0) {
            if (itemType == 0) {
                param[1] = 0xe0000019;
            } else {
                param[1] = 0xe000001a;
            }
        } else {
            param[1] = getItemEffectName(equip);
            if (status::UseItem::unkfunc_dqv_02022f90(equip) == 0xb) {
                parts = s_parts_0217f9ae;
            }
        }
        if (itemType == 4 && button == 1) {
            param[0] = 0xe00000cc;
            param[1] = 0xe000001a;
            param[2] = 0xe000003c;
            parts = s_parts_0217fc08;
            param[3] = getMemberStat(member, 1, 0);
        }
        drawMenuPartsColored(parts, param, g_menuTextColors[getCharaTextColorIndex(member)]);
        return;
    }
    if (status::UseItem::unkfunc_dqv_02022960(item) == 0xb && mode == 0) {
        param[0] = 0xe00000d0;
    } else {
        param[0] = func_0201c364(status::UseItem::getItemType(item));
    }
    param[1] = getItemEffectName(item);
    if (TownMenuPlayerControl::getSingleton()->activeFukuro_ == 1 && flag == 0) {
        param[2] = 0;
        drawMenuPartsColored(s_parts_0217fb0c, param, g_menuTextColors[0]);
        return;
    }
    switch (getEquipCompareValues(member, item, param)) {
    case 0:
        parts = s_parts_0217fb0c;
        break;
    case 1:
        parts = s_parts_0217fdd6;
        if (status::UseItem::unkfunc_dqv_02022f90(item) == 0xb) {
            parts = s_parts_0217f9ae;
        }
        break;
    case 2:
        parts = s_parts_0217fc08;
        if (status::UseItem::unkfunc_dqv_02022f90(item) == 0xb) {
            parts = s_parts_0217f9ae;
        }
        break;
    }
    drawMenuPartsColored(parts, param, g_menuTextColors[getCharaTextColorIndex(member)]);
}

THUMB void drawItemUseCommands(int mode)
{
    int list[6] = { -1 };
    for (int i = 0; i < 6; i++) {
        list[i] = -1;
    }
    TownMenuPlayerControl::getSingleton();
    int count = 6;
    switch (mode) {
    case 0:
        list[0] = menu::MenuDataCommon::getItemUseCommand(0);
        list[1] = menu::MenuDataCommon::getItemUseCommand(1);
        list[2] = menu::MenuDataCommon::getItemUseCommand(2);
        list[3] = menu::MenuDataCommon::getItemUseCommand(5);
        count = 4;
        break;
    case 1:
        list[0] = menu::MenuDataCommon::getItemUseCommand(0);
        list[1] = menu::MenuDataCommon::getItemUseCommand(1);
        list[2] = menu::MenuDataCommon::getItemUseCommand(2);
        list[3] = menu::MenuDataCommon::getItemUseCommand(3);
        list[4] = menu::MenuDataCommon::getItemUseCommand(5);
        count = 5;
        break;
    case 2:
        list[0] = menu::MenuDataCommon::getItemUseCommand(0);
        list[1] = menu::MenuDataCommon::getItemUseCommand(1);
        list[2] = menu::MenuDataCommon::getItemUseCommand(2);
        list[3] = menu::MenuDataCommon::getItemUseCommand(4);
        list[4] = menu::MenuDataCommon::getItemUseCommand(5);
        count = 5;
        break;
    case 3:
        for (int i = 0; i < 6; i++) {
            list[i] = menu::MenuDataCommon::getItemUseCommand(i);
        }
        break;
    }
    for (int i = 0; i < count; i++) {
        drawMenuParts(s_parts_0217f888, &list[i], (i % 3) * 64 + 0x10 + (i % 3) * 16, (i / 3) * 0x18 + 0x70, g_menuTextColors[0]);
    }
}

THUMB void drawPartyIconRow(int mode, int flag)
{
    int w4;
    int x4;
    int w3;
    int x3;
    int w2;
    int x2;
    int w1;
    int x1;
    int count = getPartyMemberCount(0);
    if (mode == 1) {
        int n = 0;
        int i;
        for (i = 0; i < count; i++) {
            x1 = (n % 5) * 32 + 0x10;
            w1 = (n % 5) * 8;
            int y;
            if (count < 5) {
                y = 0x70;
            } else {
                y = (n / 5) * 0x28 + 0x48;
            }
            if (isPartyMemberType(i, 0) == 1) {
                drawPartyMemberIcon(i, x1 + w1, y);
                n++;
            }
        }
        n = 0;
        for (i = 0; i < getPartyMemberCount(2); i++) {
            x2 = (n % 5) * 32 + 0x10;
            w2 = (n % 5) * 8;
            int y;
            if (count < 5) {
                y = 0x70;
            } else {
                y = (n / 5) * 0x28 + 0x48;
            }
            if (isPartyMemberType(i, 0) == 1) {
                drawCarriageOrderNumber(i + 1, x2 + w2 - 8, y + 8, i);
                n++;
            }
        }
        if (!data_020d432c.check(0x82) || data_020d432c.check(0x84)) {
            drawPartyMemberIcon(-1, (count % 5) * 32 + 0x10 + (count % 5) * 8, 0x70);
        }
    } else {
        int i;
        for (i = 0; i < count; i++) {
            x3 = (i % 5) * 32 + 0x10;
            w3 = (i % 5) * 8;
            int y;
            if (count < 6) {
                y = 0x70;
            } else {
                y = (i / 5) * 0x28 + 0x48;
            }
            drawPartyMemberIcon(i, x3 + w3, y);
            if (flag == 0 && i < getPartyMemberCount(2)) {
                drawCarriageOrderNumber(i + 1, x3 + w3 - 8, y + 8, i);
            }
        }
        if (flag == 1) {
            int n = 0;
            for (i = 0; i < getPartyMemberCount(2); i++) {
                x4 = (n % 5) * 32 + 0x10;
                w4 = (n % 5) * 8;
                int y;
                if (count < 6) {
                    y = 0x70;
                } else {
                    y = (i / 5) * 0x28 + 0x48;
                }
                if (isPartyMemberType(i, 0) == 1) {
                    drawCarriageOrderNumber(i + 1, x4 + w4 - 8, y + 8, i);
                    n++;
                }
            }
        }
    }
}

THUMB void drawCharaSummaryPanel(int member, int index, int page)
{
    if (index == getPartyMemberCount(0)) {
        setPartyMode(1);
        return;
    }
    MenuPartsEntry* parts = s_parts_0217fb44;
    int param[10] = { 0, 0, 0xe0000017, (int)"\xff\xfe\xa7\x24\0\0\0", 0xe0000018, (int)"\xff\xfe\xa7\x24\0\0\0", 0, 0, 0, 0 };
    param[0] = func_0201cce4(member);
    param[1] = getPartyMemberIndex(member) + 0x50000000;
    param[6] = getMemberStat(member, 7, 0);
    param[7] = getMemberStat(member, 8, 0);
    param[8] = getMemberStat(member, 9, 0);
    param[9] = getMemberStat(member, 10, 0);
    int level[3] = { 0xe0000016, (int)"\xff\xfe\xa8\x24\0\0\0", 0 };
    level[2] = getMemberStat(member, 0xb, 0);
    int x = (index % 2) * 0x78 + 0xc;
    int y = (index / 2) * 64 + 0xc;
    int condition = getMemberStateName(member);
    if (condition != 0) {
        level[0] = condition;
        parts = s_parts_0217f7a8;
    }
    drawMenuParts(parts, level, x, y, g_menuTextColors[getCharaTextColorIndex(member)]);
    if (page == 0 && checkPartyMemberCarriage(member, 1) == 1) {
        int number = index + 1;
        drawMenuParts(s_parts_0217f7c4, &number, x, y, g_menuTextColors[getCharaTextColorIndex(member)]);
    }
    drawMenuParts(s_parts_0217ff7a, param, x, y, g_menuTextColors[getCharaTextColorIndex(member)]);
}

THUMB void drawCasterMpBar(int member, int mp, int useMp)
{
    drawMenuPartsAt(s_parts_0217fa02, 0, 0x88, 0xa0);
    int param[4] = { 0xe0000018, useMp, (int)"\xff\xfe\xa7\x24\0\0\0", mp };
    drawMenuParts(s_parts_0217fc94, param, 0x88, 0xa0, g_menuTextColors[getCharaTextColorIndex(member)]);
}

// not in the ROM (dead-stripped), keeps a constant of this file
THUMB void unkfunc_unused_12(int x, int y)
{
    int param[4] = { (int)"\x40\x82\xd0\x82\xe5\x82\xa4\x82\xa9\x83\x7c\x83\x43\x83\x93\x83\x67", 0, 0xe0000145, 0 };
    drawMenuParts(s_parts_0217fc94, param, x, y, g_menuTextColors[0]);
}

THUMB void drawTownSpellList(int member)
{
    setMenuDrawOffset(0, 0);
    int count = getPartyMemberActionCount(member, 1);
    int n = 0;
    for (int i = 0; i < count; i++) {
        int action = getPartyMemberAction(member, i);
        if (isActionOfKind(action, 1) == 1) {
            int message = getActionWordIndex(action);
            drawSpellName((n % 2) << 7, (n / 2) * 16 + 0x74, message + 0x70000000, member);
            n++;
        }
    }
    drawMenuFrame(0, 0x68, 0x100, 0x58, -1);
}

THUMB void drawSpellName(int x, int y, int value, int member)
{
    int param = value;
    drawMenuParts(s_parts_0217f86c, &param, x, y, g_menuTextColors[getCharaTextColorIndex(member)]);
}

THUMB void drawRuraTownList(int page)
{
    int i = 0;
    int n = 0;
    for (int index = 1; index < 0x15; index++) {
        if (DqvUnk020a1618::getSingleton()->unkfunc_dqv_02015b8c(index) == 1) {
            n++;
            if (n > page * 8) {
                int param = func_0201c5f4(index - 1);
                drawMenuParts(s_parts_0217f8c0, &param, (i % 2) * 0x78 + 0x14, (i / 2) * 16 + 0xc + (i / 2) * 8, g_menuTextColors[0]);
                i++;
                if (i > 7) {
                    break;
                }
            }
        }
    }
    int count = DqvUnk020a1618::getSingleton()->unkfunc_dqv_02015bb0();
    if (count > 8) {
        drawPageIndicator(0xb8, (count - 1) / 8, page, 1);
    }
    int msg = status::UseAction::getMenuMessage(0x81) + 0x30000000;
    drawMenuPartsColored(s_parts_0217f8dc, &msg, g_menuTextColors[0]);
}

THUMB void drawCarriageOrderNumber(int number, int x, int y, int index)
{
    if (index < 0) {
        drawMenuParts(s_parts_0217f674, &number, x, y, g_menuTextColors[0]);
        return;
    }
    drawMenuParts(s_parts_0217f674, &number, x, y, g_menuTextColors[getCharaTextColorIndex(index)]);
}

THUMB void drawMenuHeaderText(int x, int y, int value)
{
    setMenuDrawOffset(0, 0);
    int param = value;
    drawMenuParts(s_parts_0217f834, &param, x, y, g_menuTextColors[0]);
}

THUMB void drawCommandLabel(int x, int y, int value)
{
    int param = value;
    drawMenuParts(s_parts_0217f6ac, &param, x, y, g_menuTextColors[0]);
}

THUMB void drawCharaTacticsRow(int member, int x, int y)
{
    setMenuDrawOffset(0, 0);
    int tactics = getPartyMemberTactics(member);
    int param[2];
    param[0] = getPartyMemberIndex(member) + 0x50000000;
    param[1] = s_tactics[tactics];
    drawMenuParts(s_parts_0217f930, param, x, y, g_menuTextColors[getCharaTextColorIndex(member)]);
}

THUMB void drawTacticsOptions()
{
    for (int i = 0; i < 6; i++) {
        int param = s_tactics[i];
        drawMenuParts(s_parts_0217f63c, &param, (i % 3) * 0x38 + 0x1c + (i % 3) * 8, (i / 3) * 0x18 + 8 + (i / 3) * 8, g_menuTextColors[0]);
    }
}

THUMB void drawShiftPartyIconList(char* order, char* list, int count)
{
    int carriageOut = getPartyMemberCount(2);
    for (int i = 0; i < count; i++) {
        int x = (i % 5) * 32 + 0x10 + (i % 5) * 8;
        int y = (i / 5) * 32 + 0x68 + (i / 5) * 8;
        drawPartyMemberIcon(list[i], x, y);
        if (list[i] < carriageOut) {
            drawCarriageOrderNumber(list[i] + 1, x - 8, y + 8, list[i]);
        }
    }
    if (order[0] != -1 && func_0201cb74() == 1) {
        drawPartyMemberIcon(-3, (count % 5) * 32 + 0x10 + (count % 5) * 8, (count / 5) * 32 + 0x68 + (count / 5) * 8);
        return;
    }
    if (count == 0 && func_0201cb74() == 0) {
        drawPartyMemberIcon(-3, 0x10, 0x68);
    }
}

THUMB void drawShiftPartyFrontSlots(char* order)
{
    int param[4] = { -1 };
    for (int i = 0; i < 4; i++) {
        param[i] = -1;
    }
    param[1] = (int)"\xff\xfe\xa8\x24\0\0\0";
    for (int i = 0; i < 4; i++) {
        param[0] = i + 1;
        drawMenuParts(s_parts_0217f984, param, (i % 2) * 64 + 8, (i / 2) * 0x30 + 8, g_menuTextColors[0]);
    }
    for (int i = 0; order[i] != -1 && i < 4; i++) {
        param[0] = getPartyMemberIndex(order[i]) + 0x50000000;
        param[1] = 0xe0000016;
        param[2] = (int)"\xff\xfe\xa8\x24\0\0\0";
        param[3] = getMemberStat(order[i], 0xb, 0);
        drawMenuParts(s_parts_0217fc4e, param, (i % 2) * 64 + 0x18, (i / 2) * 0x30 + 8, g_menuTextColors[getCharaTextColorIndex(order[i])]);
    }
}

THUMB void drawEquipTitle(int type)
{
    drawMenuPartsColored(s_parts_0217f754, &s_equipTitles[type], g_menuTextColors[0]);
    drawMenuFrame(0x48, 0xa0, 0x50, 0x20, -1);
}

THUMB void drawEquipTypeTitle(int itemType)
{
    if (itemType == 4) {
        int param[2] = { 0xe0000181, 0xe0000182 };
        drawMenuPartsColored(s_parts_0217f78c, param, g_menuTextColors[0]);
        drawMenuParts(s_parts_0217f78c, &param[1], 0x78, 0, g_menuTextColors[0]);
        return;
    }
    int param = 0xe0000181;
    drawMenuPartsColored(s_parts_0217f78c, &param, g_menuTextColors[0]);
}

THUMB void unkfunc_dqv_ov019_02172728()
{
    int param1[32];
    int param2[32];
    int param3[32];
    param1[1] = 1;
    param1[2] = 2;
    param1[3] = 3;
    param1[4] = 4;
    param1[5] = 5;
    param1[0] = 0xe00001b5;
    drawMenuParts(s_parts_0217fe2a, param1, 0, 0x59, g_menuTextColors[0]);
    param1[0] = 0xe00001b3;
    drawMenuParts(s_parts_0217fe2a, param1, 0, 0x76, g_menuTextColors[0]);
    param1[0] = 0xe00001b4;
    drawMenuParts(s_parts_0217fe2a, param1, 0, 0x88, g_menuTextColors[0]);
    param2[0] = 0xe00001b7;
    param2[1] = 0xe00001b8;
    drawMenuParts(s_parts_0217fa2c, param2, 0, 0x4d, g_menuTextColors[0]);
    param2[0] = 0xe00001b9;
    param2[1] = 0xe00001ba;
    drawMenuParts(s_parts_0217fa2c, param2, 0, 0x6a, g_menuTextColors[0]);
    param3[0] = 0xe00001b6;
    drawMenuPartsColored(s_parts_0217f8a4, param3, g_menuTextColors[0]);
    drawMenuFrame(0, 0x20, 0x100, 0x80, 0x40);
}

THUMB void unkfunc_dqv_ov019_02172804()
{
    int param = 0xe000019a;
    drawMenuPartsColored(s_parts_0217f8f8, &param, g_menuTextColors[0]);
    drawMenuFrame(0x90, 0x48, 0x50, 0x20, -1);
}

THUMB void drawTownCommandCursor(int x, int y)
{
    drawMenuPartsAt(s_parts_0217f6c8, 0, x, y);
}

THUMB void drawItemTargetInfo(int member, int item, int flag)
{
    MenuPartsEntry* parts = 0;
    int param[8] = { 0 };
    for (int i = 0; i < 8; i++) {
        param[i] = 0;
    }
    int values[5] = { 0 };
    for (int i = 0; i < 5; i++) {
        values[i] = 0;
    }
    param[0] = item + 0x40000000;
    param[1] = (int)"\xff\xfe\xaf\x24\0\0\0";
    if (TownMenuPlayerControl::getSingleton()->targetFukuro_ != 0) {
        param[2] = 0x5000024e;
    } else {
        param[2] = getPartyMemberIndex(member) + 0x50000000;
    }
    if ((status::UseItem::getItemType(item) <= ITEM_ACCESSORY || unkfunc_dqv_ov019_021789b4(item) == 1)
        && TownMenuPlayerControl::getSingleton()->targetFukuro_ == 0) {
        param[3] = getItemEffectName(item);
        switch (getEquipCompareValues(member, item, values)) {
        case 0:
            param[3] = values[2];
            if (flag == 0) {
                param[4] = item;
            }
            parts = s_parts_0217fd82;
            break;
        case 1:
            param[4] = values[2];
            param[5] = values[3];
            param[6] = values[4];
            if (status::UseItem::unkfunc_dqv_02022f90(item) == 0xb) {
                if (flag == 0) {
                    param[4] = item;
                }
                parts = s_parts_0217fd82;
            } else {
                if (flag == 0) {
                    param[7] = item;
                }
                parts = s_parts_0217fefc;
            }
            break;
        case 2:
            param[4] = values[2];
            param[5] = values[3];
            if (status::UseItem::unkfunc_dqv_02022f90(item) == 0xb) {
                if (flag == 0) {
                    param[4] = item;
                }
                parts = s_parts_0217fd82;
            } else {
                if (flag == 0) {
                    param[6] = item;
                }
                parts = s_parts_0217fe8c;
            }
            break;
        }
    } else {
        if (TownMenuPlayerControl::getSingleton()->targetFukuro_ != 0) {
            if (getSackItemTotal(item) != 0) {
                param[3] = 0xe00000e3;
            } else {
                param[3] = 0xe00000e4;
            }
        } else if (partyMemberHasItem(member, item) == 1) {
            param[3] = 0xe00000e1;
        } else {
            param[3] = 0xe00000e2;
        }
        parts = s_parts_0217fd82;
        if (flag == 0) {
            param[4] = item;
        }
    }
    int y = 0;
    if (flag == 1) {
        setMenuDrawOffset(0, 0);
        y = 8;
    }
    drawMenuParts(parts, param, 0, y, g_menuTextColors[0]);
}

THUMB void drawChooseCharaPrompt(int mode)
{
    int param[2] = { 0xe0000082, (int)"\xff\xfe\xac\x24\0\0\0" };
    int y = 0x58;
    int count = getPartyMemberCount(0);
    if (mode == 1) {
        if (count + 1 > 5) {
            y = 0x30;
        }
        param[0] = 0xe00000a0;
    } else {
        if (count > 5) {
            y = 0x30;
        }
        if (isPartyMemberType(TownMenuPlayerControl::getSingleton()->member_, 1) == 1) {
            param[0] = 0xe0000083;
        }
    }
    drawMenuParts(s_parts_0217f9d8, param, 0, y, g_menuTextColors[0]);
    drawMenuFrame(0, y - 8, 0x78, 0x20, -1);
}

THUMB void drawSpellOrTownSelectPrompt(int mode)
{
    setMenuDrawOffset(0, 0);
    int param[2] = { 0xe0000084, (int)"\xff\xfe\xad\x24\0\0\0" };
    int member = TownMenuPlayerControl::getSingleton()->member_;
    if (mode == 1) {
        param[0] = 0xe0000086;
    } else if (isPartyMemberType(member, 1) == 1) {
        param[0] = 0xe0000085;
    }
    drawMenuPartsColored(s_parts_0217faaa, param, g_menuTextColors[0]);
    drawMenuFrame(0, 0xa0, 0xa0, 0x20, -1);
}

THUMB void unkfunc_dqv_ov019_02172ad0(int type)
{
    int title;
    int shop;
    setMenuDrawOffset(0, 0);
    shop = 2;
    title = 0;
    int param[2] = { 0 };
    for (int i = 0; i < 2; i++) {
        param[i] = 0;
    }
    switch (type) {
    case 0:
        title = 0xe00001c4;
        shop = 2;
        break;
    case 1:
        title = 0xe00001c5;
        shop = 3;
        break;
    case 2:
        title = 0xe00001c6;
        shop = 4;
        break;
    case 3:
        title = 0xe00001c6;
        shop = 5;
        break;
    case 4:
        title = 0xe00001c4;
        shop = 9;
        break;
    case 5:
        title = 0xe00001c5;
        shop = 0xa;
        break;
    case 6:
        title = 0xe00001c6;
        shop = 0xb;
        break;
    case 7:
        title = 0xe00001c6;
        shop = 0xc;
        break;
    }
    int count = status::g_Shop.unkfunc_dqv_02031570(shop);
    for (int i = 0; i < count; i++) {
        int item = status::g_Shop.unkfunc_dqv_020316cc(shop, i);
        param[0] = item + 0x40000000;
        param[1] = status::UseItem::unkfunc_dqv_02022b48(item);
        if (data_0209d6cc.mapType_ == 10 && data_020d4718.unk_04 == 1 && type == 2) {
            if (i == 0) {
                param[1] = 6;
            } else {
                param[1] = 8;
            }
        }
        drawMenuParts(s_parts_0217fa56, param, 0, i * 16 + 0x20, g_menuTextColors[0]);
    }
    drawMenuPartsColored(s_parts_0217f770, &title, g_menuTextColors[0]);
    drawMenuFrame(0x30, 0x20, 0xa8, 0x88, 0x38);
}

THUMB int getCharaTextColorIndex(int member)
{
    return getHpTextColorIndex(member);
}

THUMB int getEquipCompareValues(int member, int item, int* param)
{
    status::HaveStatusInfo* info = getPartyMemberStatusInfo(member);
    int result = 1;
    if (!info->isEquipEnable(item)) {
        param[2] = 0xe00000de;
        return 0;
    }
    int equipped = partyMemberWearsItem(member, item);
    param[3] = (int)"\xff\xfe\xaf\x24\0\0\0";
    switch (status::UseItem::getEquipType(item)) {
    case Strength:
        if (equipped == 1) {
            param[2] = 0xe000003c;
            param[3] = getMemberStat(member, 2, 0);
            result = 2;
        } else {
            param[2] = getMemberStat(member, 2, 0);
            param[4] = info->getChangeStrength(item);
        }
        break;
    case Attack:
        if (equipped == 1) {
            param[2] = 0xe000003c;
            param[3] = getMemberStat(member, 0, 0);
            result = 2;
        } else {
            param[2] = getMemberStat(member, 0, 0);
            param[4] = info->getChangeAttack(item);
        }
        break;
    case Defence:
        if (equipped == 1) {
            param[2] = 0xe000003c;
            param[3] = getMemberStat(member, 1, 0);
            result = 2;
        } else {
            param[2] = getMemberStat(member, 1, 0);
            param[4] = info->getChangeDefence(item);
        }
        break;
    case Agility:
        if (equipped == 1) {
            param[2] = 0xe000003c;
            param[3] = getMemberStat(member, 3, 0);
            result = 2;
        } else {
            param[2] = getMemberStat(member, 3, 0);
            param[4] = info->getChangeAgility(item);
        }
        break;
    case Wisdom:
        if (equipped == 1) {
            param[2] = 0xe000003c;
            param[3] = getMemberStat(member, 5, 0);
            result = 2;
        } else {
            param[2] = getMemberStat(member, 5, 0);
            param[4] = info->getChangeWisdom(item);
        }
        break;
    case Luck:
        if (equipped == 1) {
            param[2] = 0xe000003c;
            param[3] = getMemberStat(member, 6, 0);
            result = 2;
        } else {
            param[2] = getMemberStat(member, 6, 0);
            param[4] = info->getChangeLuck(item);
        }
        break;
    }
    return result;
}

THUMB int getEquipSlotCompareValues(int member, int itemType, int* param)
{
    getPartyMemberStatusInfo(member);
    int equip = getPartyMemberEquipItem(member, itemType, 0);
    int value = status::UseItem::getEquipValue(equip);
    switch (itemType) {
    case 0: {
        int attack = getMemberStat(member, 0, 0);
        if (equip == 0) {
            param[2] = param[4] = attack;
        } else {
            param[2] = attack;
            param[4] = attack - value;
        }
        break;
    }
    case 1:
    case 2:
    case 3: {
        int defence = getMemberStat(member, 1, 0);
        if (equip == 0) {
            param[2] = param[4] = defence;
        } else {
            param[2] = defence;
            param[4] = defence - value;
        }
        break;
    }
    case 4:
        if (equip == 0) {
            param[2] = param[4] = getMemberStat(member, 1, 0);
            break;
        }
        switch (status::UseItem::getEquipType(equip)) {
        case Strength:
            param[2] = getMemberStat(member, 2, 0);
            param[4] = getMemberStat(member, 2, 1);
            break;
        case Attack:
            param[2] = getMemberStat(member, 0, 0);
            param[4] = param[2] - value;
            break;
        case Defence:
            param[2] = getMemberStat(member, 1, 0);
            param[4] = param[2] - value;
            break;
        case Wisdom:
            param[2] = getMemberStat(member, 5, 0);
            param[4] = getMemberStat(member, 5, 1);
            break;
        case Agility:
            param[2] = getMemberStat(member, 3, 0);
            param[4] = getMemberStat(member, 3, 1);
            break;
        case Luck:
            param[2] = getMemberStat(member, 6, 0);
            param[4] = getMemberStat(member, 6, 1);
            break;
        }
        break;
    }
    param[4] = dss::clamp<int>(param[4], 0, 999);
    param[3] = (int)"\xff\xfe\xaf\x24\0\0\0";
    return equip;
}

// not in the ROM (dead-stripped), keeps the unused parts lists of this file
THUMB void unkfunc_unused_10(int* param)
{
    drawMenuPartsPlain(s_parts_0217f690, param);
    drawMenuPartsPlain(s_parts_0217fbc2, param);
}
