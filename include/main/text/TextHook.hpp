#pragma once
#include "globaldefs.h"
#include "GameInfo.hpp"
#include "main/text/TextAPI.hpp"

struct TextHookBase {
    virtual int extractDefaultText(char* text, int size, int id, int param) = 0;
    virtual int getMacroStat(int id, int param) = 0;
};

struct TextHook : TextHookBase {
    virtual int extractDefaultText(char* text, int size, int id, int param);
    virtual int getMacroStat(int id, int param);

    int equipable_pc_list_[10];                 /* 0x04 */
    int equipable_pc_count_;                    /* 0x2C */
    const char* equipable_pc_delimiter1_;       /* 0x30 */
    const char* equipable_pc_delimiter2_;       /* 0x34 */
    // DQV: from here on its own members (filled by checkPlayer)
    int unk_38;                                 /* 0x38  a member of 1-7 or 9-14 */
    int unk_3c;                                 /* 0x3C  a member 8 or 15 */
    int unk_40;                                 /* 0x40  any other member */
    int unk_44;                                 /* 0x44  the first of types 1, 2, 5 */
    int firstchar_;                             /* 0x48  the first member */
    int topchar_;                               /* 0x4C */
    int leader_;                                /* 0x50 */
    int leaderpc_;                              /* 0x54 */
    int mostheroic_;                            /* 0x58  member 1 */
    int sister_;                                /* 0x5C */
    int male_;                                  /* 0x60 */
    int female_;                                /* 0x64 */
    int monster_;                               /* 0x68 */
    int corpse_;                                /* 0x6C */
    Sex leaderSex_;                             /* 0x70 */
    Sex leadPcSex_;                             /* 0x74 */
    int unk_78;                                 /* 0x78  the "%d-%d" text's numbers (minus 1) */
    int unk_7c;                                 /* 0x7C */

    int extractDefaultTextTest(char* text, int size, int id, int param);
    int extractDefaultTextString(char* text, int size, int id, int param);
    int extractDefaultTextNumber(char* text, int size, int id, int param);
    void resetEQUIPABLE_PC();
    void setEQUIPABLE_PC(int playerIndex);
    void checkPlayer();
    void extractParty(char* text, int size, int value);
    void extractNumber(char* text, int size, int value);
};

extern TextHook gTextHook;

extern "C" {
}
