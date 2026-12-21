// Dragon Quest V: from DQIV-DECOMP's src/ov016/MenuInstances/TownMenuInstances.cpp, changed to
// DQV's (ov019 .init 0x0217E3A8): DQV drops ITEM_MOVE and OPERATION_CAREER and adds its own
// spell, item use, specialty request, item sort and equipment member menus.
#pragma ipa file
#include "ov016/TownMenu_ROOT/TownMenu_ROOT.hpp"
#include "ov016/TownMenuMapCaption/TownMenuMapCaption.hpp"
#include "main/menu/TownMenu_PARTY_TALK.hpp"
#include "ov016/TownShopMenu/TownShopMenu.hpp"
#include "ov016/TownMenu_MAGIC/TownMenu_MAGIC_ROOT.hpp"
#include "ov019/DqvMagicSpellMenu.hpp"
#include "ov016/TownMenu_MAGIC/TownMenu_MAGIC_CHARSELECT.hpp"
#include "ov016/TownMenu_MAGIC/TownMenu_MAGIC_MOVE.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectChara.hpp"
#include "ov016/TownMenuItemSelectItem/TownMenuItemSelectItem.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectTargetChara.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectTargetItem.hpp"
#include "ov016/TownMenu_ITEM/TownMenuItemSelectCommand.hpp"
#include "ov019/DqvItemUseMenu.hpp"
#include "ov019/DqvSpecialtyRequestMenu.hpp"
#include "ov016/TownMenu_ITEM/TownMenu_ITEM_USE.hpp"
#include "ov016/TownMenu_ITEM/TownMenu_ITEM_CHECKTARGET.hpp"
#include "ov016/TownMenu_ITEM/TownMenu_ITEM_EQUIPCHECK.hpp"
#include "ov016/TownMenu_STATUS/TownMenu_STATUS.hpp"
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_ROOT.hpp"
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_TACTICS.hpp"
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_SHIFT_PARTY.hpp"
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_SETTING.hpp"
#include "ov019/DqvItemSortMenu.hpp"
#include "ov019/DqvEquipMemberMenu.hpp"
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_EQUIP.hpp"

// global instances of the town menus
THUMB
TownMenu_ROOT gTownMenu_ROOT;
TownMenuMapCaption data_ov019_02182f0c;
TownMenu_PARTY_TALK gTownMenu_PARTY_TALK;
TownShopMenu data_ov019_02182f2c;
TownMenu_MAGIC_ROOT gTownMenu_MAGIC_ROOT;
DqvMagicSpellMenu data_ov019_02183490;
TownMenu_MAGIC_CHARSELECT gTownMenu_MAGIC_CHARSELECT;
TownMenu_MAGIC_MOVE gTownMenu_MAGIC_MOVE;
TownMenuItemSelectChara gTownMenuItemSelectChara;
TownMenuItemSelectItem gTownMenuItemSelectItem;
TownMenuItemSelectTargetChara gTownMenuItemSelectTargetChara;
TownMenuItemSelectTargetItem gTownMenuItemSelectTargetItem;
TownMenuItemSelectCommand gTownMenuItemSelectCommand;
DqvItemUseMenu data_ov019_02182fc0;
DqvSpecialtyRequestMenu data_ov019_0218324c;
TownMenu_ITEM_USE gTownMenu_ITEM_USE;
TownMenu_ITEM_CHECKTARGET gTownMenu_ITEM_CHECKTARGET;
TownMenu_ITEM_EQUIPCHECK gTownMenu_ITEM_EQUIPCHECK;
TownMenu_STATUS gTownMenu_STATUS;
TownMenu_OPERATION_ROOT gTownMenu_OPERATION_ROOT;
TownMenu_OPERATION_TACTICS gTownMenu_OPERATION_TACTICS;
TownMenu_OPERATION_SHIFT_PARTY gTownMenu_OPERATION_SHIFT_PARTY;
TownMenu_OPERATION_SETTING gTownMenu_OPERATION_SETTING;
DqvItemSortMenu data_ov019_021836f8;
DqvEquipMemberMenu data_ov019_021831c0;
TownMenu_OPERATION_EQUIP gTownMenu_OPERATION_EQUIP;
