#pragma once
#include "globaldefs.h"
#include "nitro/fx.hpp"
// Dragon Quest V: Slime Touch (overlay 2, DQV's own; files SlimeTouch/...).
// Built like the slime race (overlay 3): main's game part starts it with a
// heap and the game's parameters, steps it every frame and reads the
// parameters back at the end.

// the game's parameters (main's part, DqvWirelessPart, fills the first three
// and reads the rest back at the end)
struct SlimeTouchParam {
    int unk_00;                                 // 0x00 (main: 6)
    int unk_04;                                 // 0x04 (main: 1)
    int unk_08;                                 // 0x08 (main: 0)
    int unk_0c;                                 // 0x0C
    int unk_10;                                 // 0x10
    int unk_14;                                 // 0x14
    int unk_18[17];                             // 0x18
};

// the game's task: its step (1 not set up yet)
struct SlimeTouchTask {
    int step;                                   // 0x00
    int unk_04;                                 // 0x04
    int unk_08;                                 // 0x08
    int unk_0c;                                 // 0x0C
};

struct SlimeTouchWork {
    int unk_00;                                 // 0x00
    int unk_04;                                 // 0x04
    SlimeTouchParam param;                      // 0x08
};

// an object on the board (SlimeTouchParam.cpp's tables): its id, kind and
// what it gives
struct SlimeTouchObjectData {
    char* label;                                // 0x00 (Japanese)
    int unk_04;                                 // 0x04 (an item id)
    int unk_08;                                 // 0x08
    int unk_0c;                                 // 0x0C
    fx32 unk_10;                                // 0x10 (seconds)
    fx32 unk_14;                                // 0x14 (seconds)
};

struct SlimeTouchObject {
    char* name;                                 // 0x00
    int unk_04;                                 // 0x04
    int unk_08;                                 // 0x08
    SlimeTouchObjectData* data;                 // 0x0C
};

// a stage's settings, picked by the stage number (1-99, then 5000-99000)
struct SlimeTouchStage {
    int stage;                                  // 0x00 (the last one at or above the number)
    int unk_04;                                 // 0x04
    int unk_08;                                 // 0x08
    int unk_0c;                                 // 0x0C
    fx32 unk_10;                                // 0x10 (seconds)
    fx32 unk_14;                                // 0x14 (seconds)
    int unk_18;                                 // 0x18
    int unk_1c;                                 // 0x1C
    int weights[20];                            // 0x20 (of the 20 objects in g_slimeTouchUnk0212f890)
    int unk_70;                                 // 0x70 (frames)
    int weights2[3];                            // 0x74 (of the 3 in g_slimeTouchUnk0212f8e4)
    int unk_80;                                 // 0x80
    int unk_84;                                 // 0x84
    int unk_88;                                 // 0x88
};

// a piece on the board (0x7C bytes)
struct NNSG3dRenderObj;
struct SlimeTouchSprite;
struct SlimeTouchPiece {
    NNSG3dRenderObj* renderObj;                 // 0x00 (its model)
    int* unk_04[4];                             // 0x04 (each gets unk_14's value when drawn)
    int unk_14[4];                              // 0x14
    int unk_24;                                 // 0x24
    int unk_28;                                 // 0x28
    int unk_2c;                                 // 0x2C
    SlimeTouchSprite* sprite;                   // 0x30 (a 2D piece's sprite, else NULL)
    VecFx32 pos;                                // 0x34
    int unk_40;                                 // 0x40
    int unk_44;                                 // 0x44
    int object;                                 // 0x48 (SlimeTouchParam.cpp's object number)
    int unk_4c;                                 // 0x4C
    int unk_50;                                 // 0x50 (its sprite's alpha)
    int unk_54;                                 // 0x54
    int unk_58;                                 // 0x58
    int unk_5c;                                 // 0x5C
    int unk_60;                                 // 0x60
    int unk_64;                                 // 0x64
    int unk_68;                                 // 0x68
    int unk_6c;                                 // 0x6C
    int unk_70;                                 // 0x70
    int unk_74;                                 // 0x74
    unsigned short unk_78;                      // 0x78
    unsigned short unk_7a;                      // 0x7A (an angle)
};

// the game's state per player (.bss 0x0213408c, 0x8DC bytes)
struct SlimeTouchGame {
    SlimeTouchPiece pieces[17];                 // 0x000
    int stage;                                  // 0x83C
    int unk_840;                                // 0x840
    int unk_844;                                // 0x844
    int unk_848;                                // 0x848
    int unk_84c;                                // 0x84C
    int unk_850;                                // 0x850
    int unk_854;                                // 0x854
    int unk_858;                                // 0x858
    int unk_85c;                                // 0x85C
    int unk_860;                                // 0x860
    int unk_864;                                // 0x864
    int unk_868;                                // 0x868
    int unk_86c;                                // 0x86C
    int unk_870;                                // 0x870
    int unk_874[4];                             // 0x874
    int unk_884[17];                            // 0x884 (one a piece)
    int unk_8c8;                                // 0x8C8
    int unk_8cc;                                // 0x8CC
    int unk_8d0;                                // 0x8D0
    int unk_8d4;                                // 0x8D4
    int unk_8d8;                                // 0x8D8
};

// SlimeTouchParam.cpp
int unkfunc_dqv_ov002_0212dd3c(int object, int field);
fx32 unkfunc_dqv_ov002_0212de34(int object);
int unkfunc_dqv_ov002_0212de90(int stage, int field);
int unkfunc_dqv_ov002_0212dfd4(const int* weights, int count, const int* values);
int unkfunc_dqv_ov002_0212dfe8(int stage);
int unkfunc_dqv_ov002_0212e018(int stage);
int unkfunc_dqv_ov002_0212e038(int stage);
int unkfunc_dqv_ov002_0212e058(int kind, int column);
int unkfunc_dqv_ov002_0212e168();

// the game's heap (SlimeTouch.cpp)
extern void* data_ov002_02133a50;               // its memory
extern unsigned int data_ov002_02133a54;        // its size

// SlimeTouchEntry.cpp (what main's part calls)
void slimeTouchStart(void* heap, unsigned int size, const SlimeTouchParam* param);  // start
void slimeTouchDraw();             // one frame (the part's draw)
void slimeTouchExecute();             // the part's execute
void slimeTouchEnd();             // end
int slimeTouchResult(SlimeTouchParam* param); // the parameters back; whether the game is over

// SlimeTouch.cpp
int slimeTouchRand(int lo, int hi);                 // a random number in [lo, hi]
int slimeTouchRandWeighted(const int* weights, int count);  // a random index by weight
int unkfunc_dqv_ov002_02128fd8();                                // the player (0)
SlimeTouchGame* slimeTouchGetGame(int player);
void** slimeTouchHeap();           // the game's heap (made on first use)
void slimeTouchSetWork(SlimeTouchWork* work);
int slimeTouchTaskUpdate(SlimeTouchTask* task);   // one frame: 1 once over
void slimeTouchUnloadModels();
void slimeTouchFreeAllTextures();
void slimeTouchFreeVramCache();
