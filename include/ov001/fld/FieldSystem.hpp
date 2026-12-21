#pragma once
#include "globaldefs.h"
#include "main/dss/Render.hpp"
#include "main/dss/DssUtils.hpp"
#include "ov005/fld/FieldParts.hpp"

// DQV's (ov005, the singleton at 0x02169254, 0xBA8 bytes): a word before the
// render, and the ten parts DqvPartManager runs (DQIV's execEncount is part 8's)
struct FieldSystem {
    int unk_000;                                                                    // 0x000
    Render render_;                                                                 // 0x004
    int cameraLock_;                                                                // 0x60C
    int encountStart_;                                                              // 0x610
    int unk_614;                                                                    // 0x614
    int exitSound_;                                                                 // 0x618
    int scriptLock_;                                                                // 0x61C
    DqvFieldPart021347e4 part1_;                                                    // 0x620
    DqvFieldPart02134548 part8_;                                                    // 0x77C
    DqvFieldPart0212aba8 part3_;                                                    // 0x780
    DqvFieldPart0212ab6c part5_;                                                    // 0x784
    DqvFieldPart0212ab30 part4_;                                                    // 0x788
    DqvFieldPart0212ac50 part6_;                                                    // 0x78C
    DqvFieldPart0212abe4 part7_;                                                    // 0x790
    DqvFieldPart021346fc part9_;                                                    // 0x794
    DqvFieldPart0212a9c0 part10_;                                                   // 0x7A0
    DqvFieldPart021289b0 part2_;                                                    // 0xBA4

    FieldSystem();
    static FieldSystem* getSingleton();
    void initialize();
    void terminate();
    void execute();
    void draw();
    void setLookAtPos(dss::Fix32Vector3 pos);
};

int unkfunc_dqv_ov005_02130d3c();                                                  // the world map's music
