#pragma once
#include <globaldefs.h>
#include "main/menu/DqvMenuSelection.hpp"

// selection state shared by the town menus
// DQV (ov019 0x021747EC-0x02174B68): built on DqvMenuSelection (member_ is
// DQIV's activeChara_, index_ its activeItem_, targetMember_ its
// targetChara_); setTakanome is gone. The fields DQIV does not show are
// unk_ by offset.
struct TownMenuPlayerControl : DqvMenuSelection {
    char activeItemPage_;                       // 0x0C
    int activeFukuro_;                          // 0x10
    short targetItem_;                          // 0x14
    char targetItemPage_;                       // 0x16
    int targetFukuro_;                          // 0x18
    int initializeLock_;                        // 0x1C
    unsigned char unk_20;                       // 0x20
    unsigned char unk_21;                       // 0x21
    unsigned char activeCommand_;               // 0x22
    unsigned char activeTactics_;               // 0x23  (the operation menu's command)
    unsigned char unk_24;                       // 0x24
    unsigned char unk_25;                       // 0x25
    char unk_26;                                // 0x26

    static TownMenuPlayerControl* getSingleton();
    void initialize();
    short getActiveItemIndexToAll();
    short getTargetItemIndexToAll();
    void setActiveCommand(unsigned char activeCommand);
    unsigned char getActiveCommand();
    unsigned char getDrawCharaCount(int menuType);  // DQV: 2, the item menu, counts the bag
    void setPlayerActiveItemByChangeMax();
    void setFukuroActiveItemByChangeMax();
    void setPlayerTargetItemByChangeMax();
    void setFukuroTargetItemByChangeMax();
    void setActiveChara(unsigned char chara) { member_ = chara; }
    void setActiveTactics(unsigned char tactics) { activeTactics_ = tactics; }
    void setActiveItem(short item) { index_ = item; }
    void setActiveItemPage(char page) { activeItemPage_ = page; }
    void setActiveMagic(unsigned char magic) { unk_0a = magic; }
    void setTargetChara(unsigned char chara) { targetMember_ = chara; }
    void setTargetItem(short item) { targetItem_ = item; }
    void setTargetItemPage(char page) { targetItemPage_ = page; }
};

extern TownMenuPlayerControl gTownMenuPlayerControl;
