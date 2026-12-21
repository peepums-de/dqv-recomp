#pragma once
#include <globaldefs.h>

// DQV (ov019 0x0217D800; not in DQIV, the name is ours): the chosen member
// and list entry, the base of the materiel menus' state
// (DqvMaterielMenuState) and the town menus' player control
// (TownMenuPlayerControl)
struct DqvMenuSelection {
    short member_;                              // 0x00  the chosen member
    unsigned char page2_;                       // 0x02  (Luida's member list)
    unsigned char unk_03;
    short index_;                               // 0x04  the chosen entry
    short targetMember_;                        // 0x06  (the town menus' target member)
    short targetPage_;                          // 0x08  (the town item menu's target page)
    short unk_0a;                               // 0x0A  (the town menus' spell)

    void unkfunc_dqv_ov019_0217d800();          // clears it (but targetPage_)
    void setMember(short member) { member_ = member; }
    void setTargetMember(short member) { targetMember_ = member; }
    void setTargetPage(short page) { targetPage_ = page; }
};
