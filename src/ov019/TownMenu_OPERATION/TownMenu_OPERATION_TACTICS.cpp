// Dragon Quest V: from DQIV-DECOMP's src/ov016/TownMenu_OPERATION/TownMenu_OPERATION_TACTICS.cpp, changed to DQV's
// DQV: the cursors are the menu items' own, one navigator, no cancel
// button (the pad's cancel steps back); the members through main's
// functions (those who can be given orders, not the first two).
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_TACTICS.hpp"
#include "ov016/TownMenu_OPERATION/TownMenu_OPERATION_ROOT.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "GameInfo.hpp"
#include "ov016/MenuTemplate/MenuTemplate_town.hpp"
#include "ov016/UnkTownMenuDraw/TownMenuScreens.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
extern "C" int getPartyMemberCount(int);              // DQV: the party's size
extern "C" int getPartyMemberIndex(int member);       // DQV: the member's character
extern "C" int isPartyMemberType(int member, int);  // DQV: the member's state (0: in the party)
extern "C" int getPartyMemberTactics(int member);       // DQV: the member's tactics
extern "C" void setPartyMemberTactics(int member, int command); // DQV: sets the member's tactics

THUMB void TownMenu_OPERATION_TACTICS::menuSetup()
{
    setPartyMode(2);
    charaItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    tacticsItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    navigator_.setupBase();
    mode_ = 0;
    prevMode_ = 0;
    charaCount_ = 0;
    for (char i = 0; i < getPartyMemberCount(0); i++) {
        if (isPartyMemberType(i, 0) == 1 && getPartyMemberIndex(i) > 1) {
            chara_[charaCount_] = i;
            charaCount_++;
        }
    }
    chara_[charaCount_] = -1;
}

THUMB void TownMenu_OPERATION_TACTICS::menuExecute()
{
    setPartyMode(2);
    if (mode_ == 0) {
        int active = charaItem_.active_;
        if (charaCount_ < 5) {
            MenuTemplate_town::townMenuTacticsSelectHalfChara(&charaItem_, charaCount_ + 1, active, -1, -1);
        } else {
            MenuTemplate_town::townMenuTacticsSelectChara(&charaItem_, charaCount_ + 1, active, -1, -1);
        }
    } else {
        MenuTemplate_town::townMenuTacticsSelectTC(&tacticsItem_, tacticsItem_.active_);
    }
}

THUMB void TownMenu_OPERATION_TACTICS::menuDraw()
{
    setPartyMode(2);
    int active = charaItem_.active_;
    int chara = chara_[active];
    if (active == charaCount_) {
        chara = -2;
    }
    if (mode_ == 0) {
        drawTacticsScreen(chara_, chara);
    } else {
        drawTacticsSelectScreen(chara_, chara, active);
    }
    charaItem_.drawActive();
    tacticsItem_.drawActive();
}

THUMB void TownMenu_OPERATION_TACTICS::menuUpdate()
{
    setPartyMode(2);
    if (mode_ == 0) {
        navigator_.setup(5, 2, charaCount_ + 1);
        int result = MenuUpdate_Assist::menuSelect(charaItem_, navigator_);
        if (result != 0) {
            if (result == 3) {
                close();
                gTownMenu_OPERATION_ROOT.open();
            }
            if (result == 2) {
                mode_ = 1;
                loadActiveTactics();
            }
            redraw_ = 1;
        }
    }
    if (mode_ == 1) {
        navigator_.setup(3, 2, 6);
        int result = MenuUpdate_Assist::menuSelect(tacticsItem_, navigator_);
        if (result != 0) {
            if (result == 2 || result == 3) {
                mode_ = 0;
                if (result == 2) {
                    applyTactics();
                }
            }
            redraw_ = 1;
        }
    }
    if (prevMode_ != mode_) {
        int chara = charaItem_.active_;
        int tactics = tacticsItem_.active_;
        if (mode_ == 0) {
            charaItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
            tacticsItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
        } else {
            charaItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH, menu::MenuItem::CURSORTYPE_NONE);
            tacticsItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
        }
        charaItem_.active_ = chara;
        tacticsItem_.active_ = tactics;
        prevMode_ = mode_;
    }
}

THUMB void TownMenu_OPERATION_TACTICS::loadActiveTactics()
{
    int active = charaItem_.active_;
    unsigned char tactics;
    if (active == charaCount_) {
        tactics = getPartyMemberTactics(chara_[0]);
    } else {
        tactics = getPartyMemberTactics(chara_[active]);
    }
    tacticsItem_.active_ = tactics;
}

THUMB void TownMenu_OPERATION_TACTICS::applyTactics()
{
    CommandType command[6] = {
        COMMAND_GANGANIKOUZE,
        COMMAND_BACCHIRIGANBARE,
        COMMAND_ORENIMAKASERO,
        COMMAND_JYUMONTUKAUNA,
        COMMAND_INOCHIDAIZINI,
        COMMAND_MEIREISASERO,
    };
    int active = charaItem_.active_;
    int tactics = tacticsItem_.active_;
    if (active == charaCount_) {
        for (int i = 0; chara_[i] != -1; i++) {
            setPartyMemberTactics(chara_[i], command[tactics]);
        }
    } else {
        setPartyMemberTactics(chara_[active], command[tactics]);
    }
}
