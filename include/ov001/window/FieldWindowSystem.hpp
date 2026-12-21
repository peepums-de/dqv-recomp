#pragma once
#include "globaldefs.h"

// DQV: the world map's window system keeps only a flag (the message windows
// are window::g_MessageControl's)
struct FieldWindowSystem {
    int message_enable_;                        // 0x00

    FieldWindowSystem();
    static FieldWindowSystem* getSingleton();
    void initialize();
    void terminate();
    void execute();
    void draw();
    void openMessage(int index, int count);
    void addCommonMessage(int index);
    void openCommonMessage();
};
