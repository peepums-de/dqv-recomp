#pragma once
#include "globaldefs.h"
#include "main/menu/MenuBase.hpp"

// Dragon Quest V (overlay 19, DQV's own; the name is ours): naming party
// member 13 or 14 with the name entry (gMaterielMenu_NameEdit's object in
// ov019, 0x02185B98)
struct DqvMemberNameMenu : menu::MenuBase {
    int member_;                                // 0x1C  13 or 14

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void setMember(int member);                 // the name to start from
};
