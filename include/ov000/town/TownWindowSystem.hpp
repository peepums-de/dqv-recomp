#pragma once
#include "globaldefs.h"
#include "main/global/DemoPart.hpp"

// DQV: the town's window system keeps only two words (no command window:
// the message windows are MenuAPI's and window::g_MessageControl's); the
// town map's image map is run by TownSystem's part DqvTownUnk02148e10
struct TownWindowSystem {
    int unk_00;                                 // 0x00 (DQIV 0x70)
    int town_message_;                          // 0x04

    TownWindowSystem();
    static TownWindowSystem* getSingleton();
    void initialize();
    void terminate();
    void unkfunc_dqv_02148d18(int index, int count);    // DQV: MenuAPI::openMessage
    void unkfunc_dqv_02148d28();                // DQV: g_MessageControl.openCommonMessage
    void openMessage(int index, int count);
    void unkfunc_dqv_02148d6c(int index, int count);    // DQV: as 0x02148D18
    void openCommonMessage();
    void unkfunc_dqv_02148d94();                // DQV: as 0x02148D28
    void addCommonMessage(int index);
    void serialCommonMessage(int index);
    void waitCommonMessage();
    void clearCommonMessage();
    int unkfunc_dqv_02148dec();                 // DQV: town_message_
    bool isOpen();
    void unkfunc_dqv_02148e04(int flag);        // DQV: town_message_ = flag
    bool isWait();
};

// DQV: TownSystem's part for the town map (DQIV's TownWindowSystem ran its
// image map): the image map and the map control (data_020dc02c)
struct DqvTownUnk02148e10 : DemoPart {
    DqvTownUnk02148e10();
    ~DqvTownUnk02148e10();
    virtual void initialize();
    virtual void terminate();
    virtual void execute();
    virtual void draw();
};
