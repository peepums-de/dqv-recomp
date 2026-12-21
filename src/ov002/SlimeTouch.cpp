// Dragon Quest V: Slime Touch, the game (overlay 2, DQV's own; 0x02128060-0x0212DD3C).
// Built like the slime race (ov003's SlimeRace.cpp): many helpers are the
// race's byte for byte (their names there are the race's addresses). ARM.
// Functions not decompiled yet are DQV's ARM instructions as asm
// (scratch/ov002/gen_st.py).
#define NNS_G3D_NO_CHECKS  // the older NitroSystem lookups (see g3d.hpp)
#include "globaldefs.h"
#include "main/dss/VramManager.hpp"
#include "nitro/fx/fx_division.h"
#include "nitro/fs.hpp"
#include "nitro/g3.hpp"
#include "nnsys/fnd.hpp"
#include "nnsys/g3d.hpp"
#include "mem.h"
#include "printf.h"
#include "nitro/pad.h"
#include "nitro/tp.h"
#include "nitro/hw.h"
#include "nitro/fx/fx_trig.h"
#include "ov002/SlimeTouch.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/sound/SoundManager.hpp"

// NitroSystem G2D's unpacked character and palette data (as SlimeRace.cpp)
struct NNSG2dCharacterData {
    unsigned short H;                           // 0x00 (in tiles)
    unsigned short W;                           // 0x02
    int pixelFmt;                               // 0x04
    int mapingType;                             // 0x08
    unsigned int characterFmt;                  // 0x0C
    unsigned int szByte;                        // 0x10
    void* pRawData;                             // 0x14
};

struct NNSG2dPaletteData {
    int fmt;                                    // 0x00
    int bExtendedPlt;                           // 0x04
    unsigned int szByte;                        // 0x08
    void* pRawData;                             // 0x0C
};

// an animation (bssa): cells of the sheet, frames, and each frame's parts
// (SlimeRace's types)
struct SlimeTouchCell {
    short u0;                                   // 0x00
    short v0;                                   // 0x02
    short u1;                                   // 0x04
    short v1;                                   // 0x06
};

struct SlimeTouchFrame {
    short count;                                // 0x00 (parts)
    short first;                                // 0x02
};

struct SlimeTouchPart {
    unsigned char cell;                         // 0x00
    unsigned char alpha : 5;                    // 0x01
    unsigned char flipH : 1;
    unsigned char flipV : 1;
    short rot;                                  // 0x02 (fx32 radians)
    short x;                                    // 0x04
    short y;                                    // 0x06
    short sx;                                   // 0x08
    short sy;                                   // 0x0A
};

struct SlimeTouchAnim {
    short unk_00;                               // 0x00
    short frameCount;                           // 0x02
    short unk_04;                               // 0x04
    short texture;                              // 0x06
    SlimeTouchCell* cells;                      // 0x08
    SlimeTouchFrame* frames;                    // 0x0C
    SlimeTouchPart* parts;                      // 0x10
};

// a bssa file's chunk header (SlimeRace's)
struct SlimeTouchChunk {
    unsigned int tag;                           // 0x00
    unsigned int size;                          // 0x04
};

#define SLIME_TAG(a, b, c, d) ((a) | ((b) << 8) | ((c) << 16) | ((d) << 24))

// a sprite: an animation drawn in 3D
struct SlimeTouchSprite {
    int x;                                      // 0x00
    int y;                                      // 0x04
    int z;                                      // 0x08
    int alpha;                                  // 0x0C
    int texture;                                // 0x10
    int unk_14;                                 // 0x14
    int frame;                                  // 0x18
    unsigned short color;                       // 0x1C (the diffuse colour)
    unsigned short angle;                       // 0x1E
    int scale;                                  // 0x20
    int unk_24;                                 // 0x24
    int anim;                                   // 0x28
    int frameCount;                             // 0x2C
};

extern "C" {
    void func_02072d44(unsigned int texKey);                                    // NNS_GfdFreeTexVram
    void GX_BeginLoadTex();                                                       // GX_BeginLoadTex
    void GX_LoadTex(const void* src, unsigned int dest, unsigned int size);  // GX_LoadTex
    void GX_EndLoadTex();                                                       // GX_EndLoadTex
    void GX_BeginLoadTexPltt();                                                       // GX_BeginLoadTexPltt
    void GX_LoadTexPltt(const void* src, unsigned int dest, unsigned int size);  // GX_LoadTexPltt
    void GX_EndLoadTexPltt();                                                       // GX_EndLoadTexPltt
    unsigned int func_02072cb4(unsigned int size, int is4x4, int opt);         // NNS_GfdAllocTexVram
    unsigned int func_02072ffc(unsigned int size, int is4pltt, int opt);       // NNS_GfdAllocPlttVram
    void func_020730c8(unsigned int plttKey);                                   // NNS_GfdFreePlttVram
    void DC_PurgeRange(const void* addr, unsigned int count);
    void func_020626a0(const VecFx32* vec, const MtxFx43* m, VecFx32* dst);    // MTX_MultVec43
    void func_0206b294(int* x1, int* y1, int* x2, int* y2);                     // NNS_G3dGlbGetViewPort
    void* func_02068a5c(void* file, unsigned int signature);                    // NNS_G2dFindBinaryBlock
}

static inline fx32 Mul32x64c(fx32 v32, s64 v64c)
{
    return (fx32)((v64c * v32 + 0x80000000LL) >> 32);
}

void slimeTouchUnpackCharacter(NNSG2dCharacterData* character);
void slimeTouchUnpackPalette(NNSG2dPaletteData* palette);

// a texture slot: a sprite sheet (NCBR) and its palette (NCLR) in VRAM
// (SlimeRace's)
struct SlimeTouchTexParam {
    int sizeS;                                  // 0x00 (GX_TEXSIZE_S*)
    int sizeT;                                  // 0x04
    int format;                                 // 0x08
    int repeat;                                 // 0x0C
    int pltt0;                                  // 0x10 (color 0 transparent)
    int mapping;                                // 0x14 (the character data's mapping type)
};

struct SlimeTouchTexture {
    int fileNo;                                 // 0x00 (0 free)
    SlimeTouchTexParam param;                   // 0x04
    unsigned int texKey;                        // 0x1C
    unsigned int plttKey;                       // 0x20
    short width;                                // 0x24
    short height;                               // 0x26
    void* texData;                              // 0x28 (kept in main memory, else in VRAM)
    void* plttData;                             // 0x2C
};

// VRAM taken for data kept in main memory, freed at the end of each frame
struct SlimeTouchVramCache {
    unsigned int key;                           // 0x00
    void* data;                                 // 0x04
};


// FX_RAD_TO_IDX: fx32 radians to a sine table index
#define FX_RAD_TO_IDX(rad) ((u16)((0x28BE60DB9391LL * (rad) + 0x80000000000LL) >> 44))

extern "C" {
    void G3_RotZ(fx32 s, fx32 c);                                         // G3_RotZ
    void G3_RotX(fx32 s, fx32 c);                                         // another G3 rotation
    void MTX_OrthoW(fx32 t, fx32 b, fx32 l, fx32 r, fx32 n, fx32 f, fx32 scaleW, MtxFx44* mtx);
    void G3_LoadMtx44(const MtxFx44* m);                                       // G3_LoadMtx44
    void slimeTouchDrawPartQuad(const SlimeTouchPart* part, const SlimeTouchCell* cell, int polygonID);
    int slimeTouchWorldToScreen(const VecFx32* pos, fx32* outX, fx32* outY, fx32* outZ);
}
void slimeTouchBindTexture(int index);
void slimeTouchDrawAnimFrame2D(const SlimeTouchAnim* anim, int frame, int x, int y, int z, fx32 scale);
void slimeTouchDrawAnimFrame3D(const SlimeTouchAnim* anim, int frame, int x, int y, int z, fx32 scale);
unsigned int slimeTouchCacheTexVram(void* data, unsigned int size, int load);
unsigned int slimeTouchCachePlttVram(void* data, unsigned int size, int load);
void slimeTouchSetEffectOrtho();
int slimeTouchIsEffectPlaying(int effect, int anim);
int unkfunc_dqv_ov002_02128f34();
int slimeTouchUpdateBonusTime(int player, int dt);
void slimeTouchLoadModels();
void slimeTouchLoadSheets();
int unkfunc_dqv_ov002_02128fc8();
void slimeTouchClearPieces(int player, int keep);
void unkfunc_dqv_ov002_02129e40(int a);
void unkfunc_dqv_ov002_02129e54(int a);
SlimeTouchPiece* unkfunc_dqv_ov002_02129e04(int player, int index, int a);
void slimeTouchInitAllocator();
void slimeTouchResetVramCache();
void unkfunc_dqv_ov002_02128fc4();
void slimeTouchReadKeys();
void slimeTouchSetOrtho2D();
void slimeTouchHitPieces(int player, int x, int y);
void unkfunc_dqv_ov002_0212aa88(SlimeTouchPiece* piece, int dt);
void slimeTouchDrawSpriteCell(SlimeTouchSprite* sprite, int split);
int slimeTouchDrawEffects(int layer);
void slimeTouchDrawNumberRight(int x, int y, int n, int alpha);
void slimeTouchLoadScreenSheets();
void slimeTouchDrawNumber2(int n);
void slimeTouchStepPieces(int player, int dt, int from, int to);
struct SlimeTouchPieceLook;
void unkfunc_dqv_ov002_02129cc0(SlimeTouchPiece* piece, int object, SlimeTouchPieceLook* look, int kind);
int unkfunc_dqv_ov002_02129030(int player, int index);
void slimeTouchSet2DMaterial();
int slimeTouchSetPieceObject(SlimeTouchPiece* piece, int object, int a);
int unkfunc_dqv_ov002_021284a4();
int slimeTouchLoadSheetGroup(int fileNo, int a);
void slimeTouchFreeSheetGroup(int index);
void slimeTouchFreeSheet(int fileNo);
void unkfunc_dqv_ov002_0212bed4();
int slimeTouchStartEffect(int anim, int x, int y, int scale, int flags);
SlimeTouchPiece* slimeTouchGetPiece(int player, int index);
int unkfunc_dqv_ov002_02128c04();
void* slimeTouchAlloc(unsigned int size);
void slimeTouchFree(void* p);
void slimeTouchFreeTexVram(unsigned int texKey);
void slimeTouchFreePlttVram(unsigned int plttKey);
int slimeTouchLoadTexVram(unsigned int texKey, const void* data, int queue);
int slimeTouchLoadPlttVram(unsigned int plttKey, const void* data, int queue);

// key state, as NitroSDK's DEMO library keeps it (SlimeRace's SlimeRaceKeys)
struct SlimeTouchKeys {
    unsigned short trigger;                     // 0x00
    unsigned short release;                     // 0x02
    unsigned short press;                       // 0x04
};

// NitroSDK's random number context
struct MATHRandContext16 {
    unsigned int x;                             // 0x00
    unsigned int mul;                           // 0x04
    unsigned int add;                           // 0x08
};

struct MATHRandContext32 {
    unsigned long long x;                       // 0x00
    unsigned long long mul;                     // 0x08
    unsigned long long add;                     // 0x10
};

// a point on the touch screen
struct SlimeTouchPos {
    short x;                                    // 0x00
    short y;                                    // 0x02
};

// a touch kept (s_touches)
struct SlimeTouchTouch {
    int touched;                                // 0x00
    short x;                                    // 0x04
    short y;                                    // 0x06
    SlimeTouchTouch() {}
};


// an effect playing (SlimeRace's SlimeRaceEffect)
struct SlimeTouchEffect {
    int x;                                      // 0x00
    int y;                                      // 0x04
    int z;                                      // 0x08
    int scale;                                  // 0x0C
    short frame;                                // 0x10
    signed char anim;                           // 0x12
    signed char flags;                          // 0x13 (1 loop, 4 hold frame, 8 hidden, 0x10/0x20 layer, 0x40 stop at end, 0x80 3D)
};

// 8 of them, the newest first (12 bytes each)
struct SlimeTouchUnk02133bbc {
    int unk_00;                                 // 0x00
    int unk_04;                                 // 0x04
    int unk_08;                                 // 0x08 (frames: 120 at the start)
};

// a piece kind's look (16 bytes each)
struct SlimeTouchPieceLook {
    int unk_00;                                 // 0x00
    int unk_04;                                 // 0x04
    int unk_08;                                 // 0x08
    int unk_0c;                                 // 0x0C
};


// an animation file of a model (a list ends with a NULL path)
struct SlimeTouchAnimFile {
    const char* path;                           // 0x00
    void* anim;                                 // 0x04 (its first animation once loaded)
};

// a model (s_models) and its animations
struct SlimeTouchModel {
    const char* path;                           // 0x00
    NNSG3dResMdl* mdl;                          // 0x04 (once loaded)
    void* file;                                 // 0x08
    SlimeTouchAnimFile* anims;                  // 0x0C
};

// an effect's animation file (SlimeRace's SlimeRaceEffectFile)
struct SlimeTouchEffectFile {
    const char* path;                           // 0x00
    int id;                                     // 0x04 (its texture, 0 none)
};

// a sprite sheet the game loads (s_texFiles)
struct SlimeTouchTexFile {
    int fileNo;                                 // 0x00 (0 none)
    int handle;                                 // 0x04 (0x0212bccc's result; -1 not loaded)
    int unk_08;                                 // 0x08
};

// 12 bytes each, 15 of them (s_buttons)
struct SlimeTouchButton {
    short unk_00;                               // 0x00
    short unk_02;                               // 0x02
    short unk_04;                               // 0x04
    short unk_06;                               // 0x06
    short unk_08;                               // 0x08
    short unk_0a;                               // 0x0A
};

// referred to by s_models before its definition (.data)
extern SlimeTouchAnimFile g_slimeTouchAnimFiles[9][4];
extern "C" void func_0208294c(void* file);      // main: frees a file
extern "C" void func_0207e968(void* heap, int groupId);  // NNS_FndSetGroupIDForExpHeap
extern "C" void func_02068f00(int x, int y, int z, int w, int h, int u0, int v0, int u1, int v1);  // draws a textured quad
void unkfunc_02068ec8(int attr);
extern "C" void func_020827d0(void* res);       // main
extern "C" {
    void func_ov002_0212a238(int player, int a);
    void func_ov002_0212a4fc(SlimeTouchPiece* piece, int a);
    unsigned long long func_ov002_02128d7c();
    void slimeTouchNewGame();
    void func_ov002_0212cb9c();
    void slimeTouchUpdatePieceTimer(SlimeTouchPiece* piece, int dt);         // parked
    void func_ov002_0212ad74(SlimeTouchPiece* piece, int dt);
    void func_ov002_0212ae08(SlimeTouchPiece* piece, int dt);
    void slimeTouchDrawNumber(int n, int kind, int x, int y, u16 color);
    void func_ov002_021292d4(int x, int b, int c, int d, int e);              // parked
    void slimeTouchFadeUpdate(int n);                                             // parked
}
SlimeTouchSprite* slimeTouchNewSprite(int texture);
void slimeTouchDeleteSprite(void* p);
void slimeTouchSetSpriteAnim(SlimeTouchSprite* sprite, int anim, int frame);
int unkfunc_dqv_ov002_0212b8cc(SlimeTouchPiece* piece, int object, int a);
int unkfunc_dqv_ov002_0212b3e8(int player);
void slimeTouchDrawSpriteQuad(SlimeTouchSprite* sprite, int split);
int slimeTouchSetupResource(void* res);
int slimeTouchGetCharacterData(void* file, void** character);
int slimeTouchGetPaletteData(void* file, void** palette);
unsigned int slimeTouchAllocTexVram(unsigned int size);
unsigned int slimeTouchAllocPlttVram(unsigned int size);
void slimeTouchUnloadPieceModel(SlimeTouchPiece* piece);
int slimeTouchIsBonusPaused(int player, int dt);
void unkfunc_dqv_ov002_02129924(int a, int b, int c);
void unkfunc_dqv_ov002_021298f8(int a);
void unkfunc_dqv_ov002_0212990c(int a, int b);
void unkfunc_dqv_ov002_021291e0(int n);
void unkfunc_dqv_ov002_02129574(int kind);
int unkfunc_dqv_ov002_02129acc(int player);
void unkfunc_dqv_ov002_02128f54();
void slimeTouchSetBoardRotation();
void slimeTouchDrawPieceSprite(SlimeTouchPiece* piece);
void slimeTouchDrawSpritePart(SlimeTouchSprite* sprite, int x0, int y0, int x1, int y1);
void slimeTouchDrawPieces(int player, const MtxFx33* rot, int from, int to);
void slimeTouchDrawStageMark(int x, int y, int z, int d, int alpha, int unk, int scale);
short slimeTouchGetAnimFrameCount(int anim);
SlimeTouchAnim* slimeTouchGetAnim(int anim);    // an animation's frame count
void slimeTouchInitSprite(SlimeTouchSprite* sprite);

extern "C" void OS_GetLowEntropyData(unsigned int buffer[8]);
extern "C" void _Z23slimeTouchDrawStageMarkiiiiiii();
extern "C" void _Z24slimeTouchDrawSpriteCellP16SlimeTouchSpritei();
extern "C" void _Z26unkfunc_dqv_ov002_0212de34i();
extern "C" void _Z26unkfunc_dqv_ov002_0212de90ii();
extern "C" void _Z26unkfunc_dqv_ov002_0212dfe8i();
extern "C" void _Z26unkfunc_dqv_ov002_0212e018i();
extern "C" void _Z26unkfunc_dqv_ov002_0212e058ii();
extern "C" void _ZN12SoundManager6playSeEii();
extern "C" void _s32_div_f();
extern "C" const short data_02090d20[];         // main: sine and cosine pairs (the first: a half turn)
extern "C" void GX_BeginLoadTex();
extern "C" void GX_EndLoadTex();
extern "C" void GX_BeginLoadTexPltt();
extern "C" void GX_EndLoadTexPltt();
extern "C" void TP_RequestSamplingAsync();                // TP_RequestSamplingAsync
extern "C" int TP_GetCalibratedResult(TPData* data);    // TP_GetCalibratedResult (0: done)
extern "C" u16 TP_GetLatestIndexInAuto();                 // TP_GetLatestIndexInAuto
extern "C" void MATH_CalcMD5(void* digest, const void* data, unsigned int size);
extern "C" void _Z26unkfunc_dqv_ov002_02128fc8v();
extern "C" void _Z26unkfunc_dqv_ov002_02128fd8v();
extern "C" void _Z17slimeTouchGetGamei();
extern "C" void _Z18slimeTouchGetPieceii();
extern "C" void _Z26unkfunc_dqv_ov002_02129030ii();
extern "C" int func_ov002_02129200(int a, int b, int* out);
extern "C" void _Z21slimeTouchClearPiecesii();
extern "C" void _Z26unkfunc_dqv_ov002_02129b6ciPj();
extern "C" void _Z26unkfunc_dqv_ov002_02129bd8ji();
extern "C" void _Z26unkfunc_dqv_ov002_02129e40i();
extern "C" void _Z26unkfunc_dqv_ov002_02129e54i();
extern "C" void _Z26unkfunc_dqv_ov002_02129fd4i();
extern "C" void _Z26unkfunc_dqv_ov002_0212a188ii();
extern "C" void _Z26unkfunc_dqv_ov002_0212a484P15SlimeTouchPieceiiiii();
extern "C" void _Z20slimeTouchLoadModelsv();
extern "C" void _Z20slimeTouchLoadSheetsv();
extern "C" void _Z24slimeTouchLoadSheetGroupii();
extern "C" void _Z20slimeTouchDrawAnim2Diiiiii();
extern "C" void _Z20slimeTouchDrawAnim3Diiiiii();
extern "C" void _Z23slimeTouchParseAnimFilePv();
extern "C" void _Z18slimeTouchLoadFilePKcPj();
extern "C" void _Z26unkfunc_dqv_ov002_02129cc0P15SlimeTouchPieceiP19SlimeTouchPieceLooki();
extern "C" void _Z26unkfunc_dqv_ov002_02129e04iii();
extern "C" void _Z24slimeTouchSetPieceObjectP15SlimeTouchPieceii();

// the .bss, declared so that the sort gives the order of st_bss.txt
static SlimeTouchTexture s_textures[48];
static SlimeTouchGame s_game;              // the player's state
static SlimeTouchEffect s_effects[32];
static TPData s_tpSamples[16];              // the touch panel's auto sampling buffer
static SlimeTouchVramCache s_plttCache[16];
static SlimeTouchVramCache s_texCache[16];
static SlimeTouchAnim* s_anims[28];         // SlimeRace's s_anims
static SlimeTouchUnk02133bbc s_messages[8];   // the newest first
static int s_unused_148[21];
static SlimeTouchTouch s_touches[8];          // the last touches (constructed by the .init)
static int s_unk_0e4[9];
static MATHRandContext32 s_rand32;            // SlimeRace's s_rand32
static NNSFndAllocator s_allocatorBody;     // s_allocator points here (SlimeRace's)
static VecFx32 s_unk_08c;                    // the last 2D piece's place (whole pixels)
static MATHRandContext16 s_rand16;            // SlimeRace's s_rand16
static int s_unused_0a4[3];
static int s_unused_0b0[3];
static SlimeTouchSprite* s_unk_07c[2];
static int s_unk_084[2];
static SlimeTouchKeys s_keys;
static int s_unk_06c;
static int s_unused_068;
static int s_unk_064;
static int s_unk_060;
// a new game for a player: the models and sheets loaded once, the player's
// state and board reset. An inline function defined here, among the .bss
// declarations: its static local is then created before the first function
// and sorted with them (DQV has it at 0x05c), and being a static local its
// read moves above a store through the game pointer, as DQV's does.
static inline void slimeTouchResetPlayer(int player)
{
    static int loaded;                          // .bss 0x05c
    if (loaded == 0) {
        loaded = 1;
        slimeTouchLoadModels();
        slimeTouchLoadSheets();
    }
    SlimeTouchGame* game = slimeTouchGetGame(player);
    game->stage = 1;
    game->unk_840 = 4;
    game->unk_844 = 0;
    game->unk_848 = 0;
    game->unk_84c = unkfunc_dqv_ov002_02128fc8();
    game->unk_850 = unkfunc_dqv_ov002_02128fc8();
    game->unk_854 = 0;
    game->unk_858 = 0;
    game->unk_85c = 0;
    game->unk_860 = 0;
    game->unk_864 = 0;
    game->unk_868 = 0;
    game->unk_86c = 0;
    game->unk_870 = 0;
    int i;
    for (i = 0; i < 4; i++) {
        game->unk_874[i] = 0;
    }
    for (i = 0; i < 17; i++) {
        game->unk_884[i] = 0;
    }
    game->unk_8c8 = 0;
    game->unk_8d0 = 0;
    game->unk_8d4 = 0;
    game->unk_8d8 = 0;
    slimeTouchClearPieces(player, loaded);
    unkfunc_dqv_ov002_02129e40(player);
    unkfunc_dqv_ov002_02129e54(player);
    unkfunc_dqv_ov002_02129e04(player, 16, 0x19)->unk_74 = 0;
}
static int s_unk_058;
static int s_fadeState;                       // 0 none, 1 running, 2 done, 3 held (SlimeRace's)
static int s_unk_050;
static int s_unk_044;
static int s_unk_01c;
static int s_unk_014;
static int s_unused_040;
static int s_unk_03c;
void* data_ov002_02133a50;                   // the heap's memory (SlimeTouchEntry sets it)
static int s_unused_070;
static SlimeTouchWork* s_work;               // main's part's work
static int s_unk_02c;
static NNSFndAllocator* s_allocator;         // SlimeRace's s_allocator
static int s_unk_024;
static SlimeTouchPos s_touchPos;             // the touch (screen pixels)
static SlimeTouchPos s_unk_010;
static void* s_heap;                         // made by 0x02128060
unsigned int data_ov002_02133a54;            // and its size
static int s_heapMade;
static int s_unk_00c;
static int s_unk_054;
static int s_unused_04c;
static short s_texCacheCount;
static unsigned short s_touchCount;          // samples taken this frame
static short s_plttCacheCount;               // SlimeRace's s_plttCacheCount
static short s_unk_004;

// the game's heap: made from main's memory on first use (SlimeRace's 0x02128060)
ARM void** slimeTouchHeap()
{
    if (s_heapMade == 0) {
        s_heapMade = 1;
        s_heap = func_020685e0(data_ov002_02133a50, data_ov002_02133a54, 0);
    }
    return &s_heap;
}

// created after the first function: not sorted, in creation order
static char s_bonusText[32];          // 0x0212abb0's "bounus %d"

// Slime Touch's .data (0x0212E2C0-0x0212F1F4), made by scratch/ov002/gen_data.py.
// After the first function, so mwcc keeps the creation order; each char array
// gets its own section, after the one the other objects share. DQV keeps its
// zero-filled objects (s_none, s_texFiles[0].fileNo) in .data.
#pragma explicit_zero_data on

// the fade's quad (SlimeRace's SlimeRaceFade without the stamina costs): its own object,
// right after the settings in .data (DQV reaches both from the same pool word)
struct SlimeTouchFade {
    short          x;                      // 0x00
    short          y;                      // 0x02
    short          w;                      // 0x04
    short          h;                      // 0x06
    char           unk_08[2];              // 0x08
    unsigned char  z;                      // 0x0A
    unsigned char  alpha;                  // 0x0B
    char           unk_0c[14];             // 0x0C
    unsigned short color;                  // 0x1A
};

static char s_none[] = "";
// the game's settings (.data 0x00-0x83): a static each, not one struct. DQV reads
// them across stores to a local sprite (slimeTouchDrawNumber), which mwcc does
// for a static variable and not for a struct's member.
static short s_settings_unk_00 = 0x10;            // 0x00
static short s_settings_unk_02 = 0x16;            // 0x02
static short s_settings_unk_04 = 0;               // 0x04
static short s_settings_unk_06 = 0x20;            // 0x06
static unsigned short s_settings_unk_08 = 0x3e00; // 0x08
static short s_settings_unk_0a = 0;               // 0x0A
static short s_settings_unk_0c = 0;               // 0x0C
static short s_settings_unk_0e = 0;               // 0x0E
static int s_settings_unk_10 = 0x1f;              // 0x10
static int s_settings_unk_14 = -1;                // 0x14
static int s_settings_unk_18 = 1;                 // 0x18
static int s_settings_unk_1c = 0x3c000;           // 0x1C
static int s_settings_unk_20 = 0x1f;              // 0x20
static int s_settings_unk_24 = 0x4c;              // 0x24
static int s_settings_unk_28 = 0xc800;            // 0x28
static int s_settings_unk_2c = 0x10;              // 0x2C
static int s_settings_unk_30 = -2;                // 0x30
static int s_settings_unk_34 = 0x1000;            // 0x34
static int s_settings_unk_38 = 0x40200000;        // 0x38
static int s_settings_unk_3c = 4;                 // 0x3C
static int s_settings_unk_40 = 1;                 // 0x40
static int s_settings_unk_44 = 0x1e000;           // 0x44
static int s_settings_unk_48 = 4;                 // 0x48
static int s_settings_unk_4c = 8;                 // 0x4C
static int s_settings_unk_50 = 0x1e380;           // 0x50
static int s_settings_unk_54 = 0x3333;            // 0x54
static int s_settings_unk_58 = 3;                 // 0x58
static int s_settings_unk_5c = -0xa;              // 0x5C
static int s_settings_unk_60 = 0x58;              // 0x60
static int s_settings_unk_64 = 4;                 // 0x64
static int s_settings_unk_68 = 0x22;              // 0x68
static int s_settings_unk_6c = 0xa8;              // 0x6C
static int s_settings_unk_70 = 0x12c;             // 0x70
static int s_settings_unk_74 = 0x60;              // 0x74
static int s_settings_unk_78 = 0xc000;            // 0x78
static int s_settings_unk_7c = 1;                 // 0x7C
static int s_settings_unk_80 = 0x80;              // 0x80
static SlimeTouchFade s_fade = {
    0, 0, 256, 192, {0, 0}, 255, 31, {0}, 0,
};
static signed char s_cellWidths[6] = { 11, 22, 8, 24, 25, 32 };
static signed char s_cellHeights[6] = { 16, 22, 8, 32, 32, 32 };
static char s_str_sound[] = "sound";
static char s_str_spDraw[] = "spDraw";
static char s_str_BgDisp[] = "BgDisp";
static char s_str_soundSe[] = "soundSe";
static char s_str_lightVec[] = "lightVec";
static char s_str_nextStage[] = "nextStage";
static char s_str_playerDir[] = "playerDir";
static char s_str_slimeScale[] = "slimeScale";
static char s_str_bonusStage[] = "bonusStage";
static char s_str_playerChara[] = "playerChara";
static char s_str_PositionTest[] = "PositionTest";
static char s_str_skipNormaChk[] = "skipNormaChk";
static char s_str_nextKindItem[] = "nextKindItem";
static char s_str_ase_nsbmd[] = "SlimeTouch/ase.nsbmd";
static char s_str_ase_nsbca[] = "SlimeTouch/ase.nsbca";
static char s_str_ase_nsbma[] = "SlimeTouch/ase.nsbma";
static char s_str_ase_nsbva[] = "SlimeTouch/ase.nsbva";
static char s_str_START_nsbca[] = "SlimeTouch/START.nsbca";
static char s_str_START_nsbma[] = "SlimeTouch/START.nsbma";
static char s_str_START_nsbva[] = "SlimeTouch/START.nsbva";
static char s_str_START_nsbmd[] = "SlimeTouch/START.nsbmd";
static char s_str_board_1_nsbca[] = "SlimeTouch/board_1.nsbca";
static char s_str_board_2_nsbca[] = "SlimeTouch/board_2.nsbca";
static char s_str_board_3_nsbca[] = "SlimeTouch/board_3.nsbca";
static char s_str_board_4_nsbca[] = "SlimeTouch/board_4.nsbca";
static char s_str_board_5_nsbca[] = "SlimeTouch/board_5.nsbca";
static char s_str_board_6_nsbca[] = "SlimeTouch/board_6.nsbca";
static char s_str_board_sl_nsbmd[] = "SlimeTouch/board_sl.nsbmd";
static char s_str_board_bs_nsbmd[] = "SlimeTouch/board_bs.nsbmd";
static char s_str_board_mt_nsbmd[] = "SlimeTouch/board_mt.nsbmd";
static char s_str_gameover_nsbca[] = "SlimeTouch/gameover.nsbca";
static char s_str_gameover_nsbma[] = "SlimeTouch/gameover.nsbma";
static char s_str_gameover_nsbva[] = "SlimeTouch/gameover.nsbva";
static char s_str_coin_bssa[] = "SlimeTouch/bsaa/coin.bssa";
static char s_str_gameover_nsbmd[] = "SlimeTouch/gameover.nsbmd";
static char s_str_bakuhatu_bssa[] = "SlimeTouch/bsaa/bakuhatu.bssa";
static char s_str_touch_003_bssa[] = "SlimeTouch/bsaa/touch_003.bssa";
static char s_str_touch_004_bssa[] = "SlimeTouch/bsaa/touch_004.bssa";
static char s_str_touch_005_bssa[] = "SlimeTouch/bsaa/touch_005.bssa";
static char s_str_touch_006_bssa[] = "SlimeTouch/bsaa/touch_006.bssa";
static char s_str_touch_007_bssa[] = "SlimeTouch/bsaa/touch_007.bssa";
static char s_str_bonus001a_bssa[] = "SlimeTouch/bsaa/bonus001a.bssa";
static char s_str_bonus001b_bssa[] = "SlimeTouch/bsaa/bonus001b.bssa";
static char s_str_bonus001c_bssa[] = "SlimeTouch/bsaa/bonus001c.bssa";
static char s_str_bonus001d_bssa[] = "SlimeTouch/bsaa/bonus001d.bssa";
static char s_str_bonus002a_bssa[] = "SlimeTouch/bsaa/bonus002a.bssa";
static char s_str_bonus002b_bssa[] = "SlimeTouch/bsaa/bonus002b.bssa";
static char s_str_bonus002c_bssa[] = "SlimeTouch/bsaa/bonus002c.bssa";
static char s_str_touch_001_bssa[] = "SlimeTouch/bsaa/touch_001.bssa";
static char s_str_bonus002d_bssa[] = "SlimeTouch/bsaa/bonus002d.bssa";
static char s_str_touch_002_bssa[] = "SlimeTouch/bsaa/touch_002.bssa";
static char s_str_touch_002b_bssa[] = "SlimeTouch/bsaa/touch_002b.bssa";
static char s_str_item_null3_bssa[] = "SlimeTouch/bsaa/item_null3.bssa";
static char s_str_item_null4_bssa[] = "SlimeTouch/bsaa/item_null4.bssa";
static char s_str_item_null1_bssa[] = "SlimeTouch/bsaa/item_null1.bssa";
static char s_str_item_null2_bssa[] = "SlimeTouch/bsaa/item_null2.bssa";
static char s_str_touch_002a_bssa[] = "SlimeTouch/bsaa/touch_002a.bssa";
static char s_str_m_kemu_siro_bssa[] = "SlimeTouch/bsaa/m_kemu_siro.bssa";
static char s_str_touch_fx_001_bssa[] = "SlimeTouch/bsaa/touch_fx_001.bssa";
static char s_str_touch_fx_002_bssa[] = "SlimeTouch/bsaa/touch_fx_002.bssa";
static char s_str_touch_001_6fl_bssa[] = "SlimeTouch/bsaa/touch_001_6fl.bssa";
static char s_str_touch_001_9fl_bssa[] = "SlimeTouch/bsaa/touch_001_9fl.bssa";
// the debug switches' names
static char* s_debugNames[14] = {
    s_none, s_str_nextStage, s_str_bonusStage, s_str_skipNormaChk, s_str_nextKindItem, s_str_sound, s_str_soundSe,
    s_str_spDraw, s_str_slimeScale, s_str_BgDisp, s_str_PositionTest, s_str_playerChara, s_str_playerDir, s_str_lightVec,
};
static int s_unk_e39c[17] = {
    5, 9, 0xd, 0x11, 0x15, 0x19, 0x1d, 0x21,
    0x25, 0x29, 0x2d, 0x31, 0x35, 0x39, 0x3d, 0x41,
    0x45,
};
// the models and their animations
static SlimeTouchModel s_models[7] = {
    { NULL, NULL, NULL, NULL },
    { s_str_START_nsbmd, NULL, NULL, g_slimeTouchAnimFiles[0] },
    { s_str_gameover_nsbmd, NULL, NULL, g_slimeTouchAnimFiles[1] },
    { s_str_ase_nsbmd, NULL, NULL, g_slimeTouchAnimFiles[2] },
    { s_str_board_sl_nsbmd, NULL, NULL, g_slimeTouchAnimFiles[3] },
    { s_str_board_bs_nsbmd, NULL, NULL, g_slimeTouchAnimFiles[3] },
    { s_str_board_mt_nsbmd, NULL, NULL, g_slimeTouchAnimFiles[3] },
};
static SlimeTouchButton s_buttons[15] = {
    { 0x28, 0x96, 0x2a, 0x20, 5, 1 },
    { 0x6f, 0x96, 0x2a, 0x20, 5, 1 },
    { 0xb5, 0x96, 0x2a, 0x20, 5, 1 },
    { 0x28, 0xb6, 0x2a, 0x10, 5, 0 },
    { 0x6f, 0xb6, 0x2a, 0x10, 5, 0 },
    { 0xb5, 0xb6, 0x2a, 0x10, 5, 0 },
    { 0x4f, 0xba, 0x2a, 0xe, 0xf, 0 },
    { 0x8b, 0xba, 0x2a, 0xe, 0xf, 0 },
    { 0x4f, 0xc6, 0x2a, 0x20, 0xf, 1 },
    { 0x8b, 0xc6, 0x2a, 0x20, 0xf, 1 },
    { 0x4f, 0xe6, 0x2a, 4, 0xf, 0 },
    { 0x8b, 0xe6, 0x2a, 4, 0xf, 0 },
    { 0x28, 0xe0, 0x2a, 0x20, 0x19, 0 },
    { 0x6f, 0xe0, 0x2a, 0x20, 0x19, 0 },
    { 0xb5, 0xe0, 0x2a, 0x20, 0x19, 0 },
};
// the effects' animations (SlimeRace's s_effectFiles)
static SlimeTouchEffectFile s_effectFiles[28] = {
    { s_str_bakuhatu_bssa, 0xc8 },
    { s_str_touch_fx_001_bssa, 0xc9 },
    { s_str_m_kemu_siro_bssa, 0xca },
    { s_str_touch_fx_002_bssa, 0xcb },
    { s_str_coin_bssa, 0xcc },
    { s_str_touch_001_bssa, 0 },
    { s_str_touch_001_6fl_bssa, 0 },
    { s_str_touch_001_9fl_bssa, 0 },
    { s_str_touch_002_bssa, 0 },
    { s_str_touch_002a_bssa, 0 },
    { s_str_touch_002b_bssa, 0 },
    { s_str_touch_003_bssa, 0 },
    { s_str_touch_004_bssa, 0 },
    { s_str_touch_005_bssa, 0 },
    { s_str_touch_006_bssa, 0 },
    { s_str_touch_007_bssa, 0 },
    { s_str_bonus001a_bssa, 0 },
    { s_str_bonus001b_bssa, 0 },
    { s_str_bonus001c_bssa, 0 },
    { s_str_bonus001d_bssa, 0x6c },
    { s_str_bonus002a_bssa, 0 },
    { s_str_bonus002b_bssa, 0 },
    { s_str_bonus002c_bssa, 0 },
    { s_str_bonus002d_bssa, 0x6c },
    { s_str_item_null1_bssa, 0 },
    { s_str_item_null2_bssa, 0 },
    { s_str_item_null3_bssa, 0 },
    { s_str_item_null4_bssa, 0 },
};
static SlimeTouchPieceLook s_pieceLooks[17] = {
    { 0x3c000, 0x53000, 0, 1 },
    { 0x82000, 0x53000, 0, 1 },
    { 0xc8000, 0x53000, 0, 1 },
    { 0x64000, 0x7b000, 0xa000, 1 },
    { 0xa0000, 0x7b000, 0xa000, 1 },
    { 0x3c000, 0xa3000, 0x14000, 1 },
    { 0x82000, 0xa3000, 0x14000, 1 },
    { 0xc8000, 0xa3000, 0x14000, 1 },
    { -0x40000, 0x28000, 0x2a000, 9 },
    { -0x16000, 0x28000, 0x2a000, 8 },
    { 0x14000, 0x28000, 0x2a000, 8 },
    { 0x3e000, 0x28000, 0x2a000, 8 },
    { 0x22000, 0x8e000, 0x2000, 0xf },
    { 0xc8000, 0x9a000, 0x1000, 0x10 },
    { 0, 0, 0xc000, 0x11 },
    { 0, 0, 0, 0x12 },
    { 0x55000, 0xa000, -0xf000, 0x13 },
};
// the sprite sheets loaded at the start (handle -1: not yet)
static SlimeTouchTexFile s_texFiles[24] = {
    { 0, -1, 1 },
    { 0x65, -1, 0 },
    { 0x66, -1, 0 },
    { 0x67, -1, 0 },
    { 2, -1, 1 },
    { 0, -1, 1 },
    { 0x68, -1, 1 },
    { 0x69, -1, 1 },
    { 0x6a, -1, 1 },
    { 0x6b, -1, 1 },
    { 0x6c, -1, 1 },
    { 0x6d, -1, 1 },
    { 0x6e, -1, 1 },
    { 0x6f, -1, 1 },
    { 0x70, -1, 1 },
    { 0x71, -1, 1 },
    { 0x72, -1, 1 },
    { 0x73, -1, 1 },
    { 0x74, -1, 1 },
    { 0x75, -1, 1 },
    { 0x76, -1, 1 },
    { 0x77, -1, 1 },
    { 0x78, -1, 1 },
    { 0x64, -1, 1 },
};
// the animation lists of the models (the start, the game over, ase, then one a board)
SlimeTouchAnimFile g_slimeTouchAnimFiles[9][4] = {
    { { s_str_START_nsbca, NULL }, { s_str_START_nsbma, NULL }, { s_str_START_nsbva, NULL }, { NULL, NULL } },
    { { s_str_gameover_nsbca, NULL }, { s_str_gameover_nsbma, NULL }, { s_str_gameover_nsbva, NULL }, { NULL, NULL } },
    { { s_str_ase_nsbca, NULL }, { s_str_ase_nsbma, NULL }, { s_str_ase_nsbva, NULL }, { NULL, NULL } },
    { { s_str_board_1_nsbca, NULL }, { NULL, NULL }, { NULL, NULL }, { NULL, NULL } },
    { { s_str_board_2_nsbca, NULL }, { NULL, NULL }, { NULL, NULL }, { NULL, NULL } },
    { { s_str_board_3_nsbca, NULL }, { NULL, NULL }, { NULL, NULL }, { NULL, NULL } },
    { { s_str_board_4_nsbca, NULL }, { NULL, NULL }, { NULL, NULL }, { NULL, NULL } },
    { { s_str_board_5_nsbca, NULL }, { NULL, NULL }, { NULL, NULL }, { NULL, NULL } },
    { { s_str_board_6_nsbca, NULL }, { NULL, NULL }, { NULL, NULL }, { NULL, NULL } },
};
// a piece's move, by its kind and state: 0x0212a484's values (two animations taken in turn)
struct SlimeTouchMove {
    int unk_00;                                 // 0x00
    int unk_04;                                 // 0x04
    int anim[2];                                // 0x08
    int se;                                     // 0x10
};
static SlimeTouchMove s_unk_e934[6][4] = {
    {
        { 1, 0, 9, 0xa, 0x192 },
        { 1, 0, 9, 0xa, 0x192 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
    },
    {
        { 1, 0, 9, 0xa, 0x192 },
        { 1, 0, 9, 0xa, 0x192 },
        { 1, 0, 9, 0xa, 0x192 },
        { 1, 0, 9, 0xa, 0x192 },
    },
    {
        { -1, 0, 0xe, 0xf, 0x195 },
        { -1, 0, 0xe, 0xf, 0 },
        { -1, 0, 0xe, 0xf, 0x1f5 },
        { -1, 0, 0xe, 0xf, 0x1f5 },
    },
    {
        { 1, 0, 0xe, 0xf, 0x195 },
        { 1, 0, 0xe, 0xf, 0x192 },
        { 1, 0, 0xe, 0xf, 0x192 },
        { 1, 0, 0xe, 0xf, 0x192 },
    },
    {
        { -1, 0, 0xd, 0xd, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
    },
    {
        { 3, 0, 0, 0, 0x144 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
        { 0, 0, 0, 0, 0 },
    },
};
// the strings of the code (in order of use)
static char s_str_data_S[] = "/data/%s";
static char s_str_lost[] = "lost";
static char s_str_stUp[] = "stUp";
static char s_str_gameClear[] = "gameClear";
static char s_str_Clear[] = "Clear";
static char s_str_Miss[] = "Miss";
static char s_str_bounus_N[] = "bounus %d";
static char s_str_sprite_N_NCBR[] = "SlimeTouch/sprite/%03d.NCBR";
static char s_str_sprite_N_NCLR[] = "SlimeTouch/sprite/%03d.NCLR";

// the touch panel set up with the system's calibration
ARM void slimeTouchInitTouchPanel()
{
    TPCalibrateParam calibrate;
    TP_Init();
    TP_GetUserInfo(&calibrate);
    TP_SetCalibrateParam(&calibrate);
    s_unk_024 = 0;
    s_unk_064 = 0;
    s_unk_06c = 0;
    s_touchPos.x = s_settings_unk_0c;
    s_touchPos.y = s_settings_unk_04;
    s_unk_010.x = s_settings_unk_0a;
    s_unk_010.y = s_settings_unk_0e;
}

// the touch panel read: this frame's touches (auto sampling) or one sample, the new press
ARM void slimeTouchReadTouchPanel()
{
    int touched = 0;
    s_unk_024 = 0;
    if (s_unk_03c != 0) {
        u16 count = 0;
        u16 last = TP_GetLatestIndexInAuto();
        u16 i = (last - 4) & 0xf;
        while (i != last) {
            TPData data;
            TP_GetCalibratedPoint(&data, &s_tpSamples[i]);
            if (data.touch != 0 && data.validity == 0) {
                s_unk_024 = 1;
                s_touches[count].touched = 1;
                s_touchPos.x = data.x;
                s_touches[count].x = s_touchPos.x;
                s_touchPos.y = data.y;
                s_touches[count].y = s_touchPos.y;
                touched = 1;
                count++;
            }
            i = (i + 1) & 0xf;
        }
        s_touchCount = count;
    } else {
        TPData data;
        do {
            TP_RequestSamplingAsync();
        } while (TP_GetCalibratedResult(&data) != 0);
        s_unk_024 = data.validity == 0 ? 1 : 0;
        if (data.touch == 1 && data.validity == 0) {
            touched = 1;
            s_touchPos.x = data.x;
            s_touchPos.y = data.y;
        }
    }
    s_unk_010.x = s_touchPos.x;
    s_unk_010.y = s_touchPos.y + 0xc0;
    s_unk_064 = touched & (touched ^ s_unk_06c);
    s_unk_06c = touched;
}

ARM void unkfunc_dqv_ov002_02128268()
{
}

ARM void slimeTouchFadeStart(int a, int b, int c)
{
    s_fade.color = b;
    s_settings_unk_14 = a;
    s_fadeState = 1;
    s_unk_060 = 0;
    s_settings_unk_1c = c;
}

// the fade a step on: its level into s_fade.alpha (DQV reads the time again before the
// byte store: s_fade is an object of its own, the store cannot touch s_unk_060)
extern "C" ARM void slimeTouchFadeUpdate(int n)
{
    if (s_settings_unk_1c <= s_unk_060) {
        s_unk_060 = s_settings_unk_1c;
        if (s_fadeState == 1) {
            s_fadeState = 2;
        }
    }
    int level = s_unk_060 * 31 / s_settings_unk_1c;
    if (s_settings_unk_14 == 0) {
        level = 31 - level;
    }
    s_fade.alpha = level;
    s_unk_060 += n;
}

// 1 when no fade runs (SlimeRace's 0x02128150)
ARM int slimeTouchFadeIsDone()
{
    int done = FALSE;
    if (s_fadeState == 0 || s_fadeState == 3) {
        done = TRUE;
    }
    return done;
}

// a 2D projection over the screen (256x192; SlimeRace's 0x02128170)
ARM void slimeTouchSetOrtho2D()
{
    G3i_OrthoW_(0, 192 * FX32_ONE, 0, 256 * FX32_ONE, -256 * FX32_ONE, 256 * FX32_ONE, FX32_ONE, TRUE, NULL);
    G3_StoreMtx(0);
    G3_MtxMode(1);
}

// draws the fade's quad (mode 0: the game's own projection; SlimeRace's 0x021281d0)
ARM void slimeTouchFadeDraw(int mode)
{
    unsigned char alpha;
    if (s_fadeState == 0) {
        return;
    }
    alpha = s_fade.alpha;
    if (alpha != 0) {
        unkfunc_02068ec8(5);
        if (mode == 0) {
            slimeTouchSetEffectOrtho();
        } else {
            slimeTouchSetOrtho2D();
        }
        REG_GFX_FIFO_TEXTURE_PARAM = 0;
        G3_Identity();
        REG_GFX_FIFO_VERTEX_COLOR = s_fade.color;
        G3_PolygonAttr(0, 0, 0xc0, 0x3f, alpha, 0);
        int w = s_fade.w;
        int h = s_fade.h;
        func_02068f00(s_fade.x, s_fade.y, s_fade.z, w, h, 0, 0, w, h);
    }
    if (s_fadeState == 2) {
        if (s_settings_unk_14 == 0) {
            s_fadeState = 0;
        } else if (s_settings_unk_14 == 1) {
            s_fadeState = 3;
        }
    }
}

ARM void slimeTouchSetWork(SlimeTouchWork* work)
{
    s_work = work;
}

ARM SlimeTouchWork* slimeTouchGetWork()
{
    return s_work;
}

ARM int unkfunc_dqv_ov002_021284a4()
{
    return s_unk_e39c[slimeTouchGetWork()->param.unk_00];
}

// the debug buttons drawn (mode 1, while s_settings_unk_40), 2 toggles them
ARM void slimeTouchDrawDebugButtons(int mode)
{
    if (mode == 0) {
        return;
    }
    if (mode == 1) {
        if (s_settings_unk_40 == 0) {
            return;
        }
        if (s_unk_084[0] == 0) {
            s_unk_084[0] = slimeTouchLoadSheetGroup(900, 0);
            s_unk_084[1] = slimeTouchLoadSheetGroup(901, 0);
            s_unk_07c[0] = slimeTouchNewSprite(s_unk_084[0]);
            s_unk_07c[1] = slimeTouchNewSprite(s_unk_084[1]);
        }
        SlimeTouchSprite* sprite;
        if (unkfunc_dqv_ov002_02128f34()) {
            sprite = s_unk_07c[0];
            sprite->z = 0;
            sprite->y = 0;
            slimeTouchDrawSpriteQuad(sprite, -1);
            sprite = s_unk_07c[1];
            sprite->x = 0;
            sprite->z = 0;
            sprite->y = 0x80;
            slimeTouchDrawSpriteQuad(sprite, -1);
            return;
        }
        sprite = s_unk_07c[1];
        sprite->x = 0;
        sprite->z = 0;
        sprite->y = -0x41;
        slimeTouchDrawSpriteQuad(sprite, -1);
        for (int i = 0; i < 15; i++) {
            int x = s_buttons[i].unk_00;
            int y = s_buttons[i].unk_02;
            sprite = s_unk_07c[1];
            sprite->x = x;
            sprite->y = y - 0x41 + s_buttons[i].unk_0a;
            sprite->z = s_buttons[i].unk_08;
            slimeTouchDrawSpritePart(sprite, x, y, x + s_buttons[i].unk_04, y + s_buttons[i].unk_06);
        }
    } else if (mode == 2) {
        s_settings_unk_40 ^= 1;
    }
}

// the game set up: heap, touch, caches, random numbers, the board, the
// effects, the 3D lights and clear colour, the keys and the music
ARM void slimeTouchInit()
{
    slimeTouchInitAllocator();
    slimeTouchInitTouchPanel();
    slimeTouchResetVramCache();
    func_ov002_02128d7c();
    unkfunc_dqv_ov002_0212e168();
    s_unk_00c = 0;
    s_settings_unk_34 = FX32_ONE;
    s_unk_014 = 0;
    slimeTouchDrawDebugButtons(0);
    slimeTouchNewGame();
    unkfunc_dqv_ov002_02128268();
    if (s_unk_050 == 0) {
        s_unk_050 = 1;
        func_ov002_0212cb9c();
    }
    unkfunc_dqv_ov002_02128fc4();
    *(vu16*)HW_PLTT = 0;
    *(vu16*)HW_DB_PLTT = 0;
    func_0206ae58(0, 0, -FX32_ONE, 0);
    func_0206ae94(0, 0x7fff);
    G3X_SetClearColor(0, 31, 0x7fff, 0, FALSE);
    slimeTouchReadKeys();
    int bgm = 31;
    if (slimeTouchGetWork()->param.unk_04 > 99) {
        bgm = 28;
    }
    SoundManager::play(bgm, 15);
}

// the board's camera: the 256x192 screen as an orthographic view, tilted
// by s_settings_unk_08 (its angle)
ARM void slimeTouchSetCamera()
{
    MTX_OrthoW(96 * FX32_ONE, -96 * FX32_ONE, -128 * FX32_ONE, 128 * FX32_ONE, -1024 * FX32_ONE, 1024 * FX32_ONE, FX32_ONE, &data_0210cf28.projMtx);
    unsigned short angle = s_settings_unk_08;
    data_0210cf28.flag &= ~0x50;
    func_02061fe8(&data_0210cf28.cameraMtx, FX_SinIdx(angle), FX_CosIdx(angle));
    if (unkfunc_dqv_ov002_02128f34()) {
        data_0210cf28.cameraMtx.m[3][1] = -96 * FX32_ONE;
    } else {
        data_0210cf28.cameraMtx.m[3][1] = 96 * FX32_ONE;
    }
}

ARM int unkfunc_dqv_ov002_021287f4()
{
    unkfunc_dqv_ov002_02128c04();
    return 0;
}

// the touch, when the screen is touched
ARM int slimeTouchGetTouch(int* x, int* y)
{
    if (unkfunc_dqv_ov002_02128f34() == 0) {
        slimeTouchReadTouchPanel();
        if (s_unk_064 != 0) {
            *x = s_touchPos.x;
            *y = s_touchPos.y;
            return 1;
        }
    }
    return 0;
}

// the game's step: the task's states 1-11 (set up, the stage, its end), the board drawn; 1 when done
ARM int slimeTouchTaskUpdate(SlimeTouchTask* task)
{
    OS_GetTick();
    if (task->step == 1) {
        slimeTouchInit();
        task->step = 3;
        OS_GetTick();
        return 0;
    }
    if (task->step == 2) {
        slimeTouchInit();
        task->step = 5;
        OS_GetTick();
    }
    slimeTouchReadKeys();
    if (unkfunc_dqv_ov002_021287f4()) {
        return 1;
    }
    slimeTouchSetCamera();
    if (s_unk_00c == 0) {
        int player = unkfunc_dqv_ov002_02128fd8();
        if (task->step == 3) {
            slimeTouchFadeStart(0, 0, 0x3c000);
            task->step = 4;
        } else if (task->step == 4) {
            slimeTouchFadeUpdate(s_settings_unk_34);
            if (slimeTouchFadeIsDone()) {
                task->step = 5;
            }
        } else if (task->step == 5) {
            unkfunc_dqv_ov002_02129e04(player, 14, 23)->unk_74 = 1;
            task->step = 6;
        } else if (task->step == 6) {
            unkfunc_dqv_ov002_02129924(s_settings_unk_34, 14, 15);
            SlimeTouchPiece* piece = slimeTouchGetPiece(player, 14);
            if (piece->unk_74 == 0) {
                task->step = 7;
                slimeTouchUnloadPieceModel(piece);
                SoundManager::playSe(300, 0);
            }
        } else if (task->step == 7) {
            unkfunc_dqv_ov002_021298f8(s_settings_unk_34);
            int x;
            int y;
            if (slimeTouchGetTouch(&x, &y)) {
                unkfunc_dqv_ov002_0212990c(x, y);
            }
            unkfunc_dqv_ov002_02129924(s_settings_unk_34, 0, 17);
            unkfunc_dqv_ov002_021291e0(s_settings_unk_34);
            s_unk_014 += s_settings_unk_34;
            switch (unkfunc_dqv_ov002_02129acc(player)) {
                case 3:
                    task->step = 10;
                    SoundManager::stop(15);
                    break;
                case 2:
                    task->step = 8;
                    SoundManager::stop(15);
                    break;
            }
        } else if (task->step == 8) {
            if (slimeTouchIsBonusPaused(player, s_settings_unk_34)) {
                unkfunc_dqv_ov002_02129e04(player, 15, 24)->unk_74 = 1;
                task->step = 9;
            }
        } else if (task->step == 9) {
            unkfunc_dqv_ov002_02129924(s_settings_unk_34, 15, 16);
            SlimeTouchPiece* piece = slimeTouchGetPiece(player, 15);
            if (piece->unk_74 == 0) {
                task->step = 10;
                slimeTouchUnloadPieceModel(piece);
            }
        } else if (task->step == 10) {
            slimeTouchFadeStart(1, 0, 0x3c000);
            task->step = 11;
        } else if (task->step == 11) {
            slimeTouchFadeUpdate(s_settings_unk_34);
            if (slimeTouchFadeIsDone()) {
                int player = unkfunc_dqv_ov002_02128fd8();
                SlimeTouchGame* game = slimeTouchGetGame(player);
                slimeTouchGetWork()->param.unk_0c = game->unk_848;
                slimeTouchGetWork()->param.unk_10 = game->stage;
                int cleared = 0;
                if (unkfunc_dqv_ov002_02129acc(player) == 3) {
                    cleared = 1;
                }
                slimeTouchGetWork()->param.unk_14 = cleared;
                for (int i = 0; i < 17; i++) {
                    slimeTouchGetWork()->param.unk_18[i] = game->unk_884[i];
                }
                return 1;
            }
        }
    }
    if (task->step > 1) {
        if (s_unk_054 == 0) {
            s_unk_054 = 1;
        } else {
            slimeTouchDrawDebugButtons(1);
            unkfunc_dqv_ov002_02129574(task->step);
            slimeTouchSetBoardRotation();
            slimeTouchDrawEffects(unkfunc_dqv_ov002_02128f34());
            slimeTouchFadeDraw(0);
            unkfunc_dqv_ov002_02128f54();
        }
    }
    if (!unkfunc_dqv_ov002_02128f34()) {
        s_unk_058--;
    }
    return 0;
}

ARM int unkfunc_dqv_ov002_02128c04()
{
    return 0;
}

// the allocator over the game's heap
ARM void slimeTouchInitAllocator()
{
    void* heap = *slimeTouchHeap();
    func_02068a44(&s_allocatorBody, (int)heap, 32);
    s_allocator = &s_allocatorBody;
    func_0207e968(heap, 1);
}

ARM NNSFndAllocator* slimeTouchGetAllocator()
{
    return s_allocator;
}

// the game's heap: takes
ARM void* slimeTouchAlloc(unsigned int size)
{
    return func_02068a1c(s_allocator, size);
}

// and gives back
ARM void slimeTouchFree(void* p)
{
    func_02068a30(s_allocator, p);
}

// loads /data/<name>; returns the block (from the game's heap) and its size
ARM void* slimeTouchLoadFile(const char* name, unsigned int* size)
{
    FSFile file;
    char path[128];
    void* buf;
    unsigned int len;
    sprintf(path, s_str_data_S, name);
    func_02060e04(&file);
    if (func_020610e4(&file, path)) {
        len = file.endRomOffset - file.startRomOffset;
        buf = slimeTouchAlloc(len);
        if (buf != NULL) {
            if (len != func_02061270(&file, buf, len)) {
                slimeTouchFree(buf);
                buf = NULL;
            }
        }
        func_0206112c(&file);
        if (size != NULL) {
            *size = len;
        }
    }
    return buf;
}

// a model file loaded: the file, and its first model
ARM void slimeTouchLoadModel(const char* name, void** file, NNSG3dResMdl** mdl)
{
    void* res = slimeTouchLoadFile(name, NULL);
    if (file != NULL) {
        *file = res;
    }
    if (mdl != NULL) {
        func_020827d0(res);
        *mdl = NNS_G3dGetMdlByIdx(func_0206e8c0(res), 0);
    }
}

// seeds both random contexts from the low entropy data (s_rand32 one step
// on, s_rand16 from its high word); returns the seed (nothing uses it, but
// DQV keeps it in r0/r1 to the end). SlimeRace's slimeRaceSeedRandom.
extern "C" ARM unsigned long long func_ov002_02128d7c()
{
    unsigned int entropy[8];
    unsigned long long digest[2];
    unsigned long long seed;
    OS_GetLowEntropyData(entropy);
    MATH_CalcMD5(digest, entropy, sizeof(entropy));
    seed = digest[0] ^ digest[1];
    seed ^= (seed << 32) | (seed >> 32);
    s_rand32.x = seed;
    s_rand32.mul = (1566083941ULL << 32) + 1812433253ULL;
    s_rand32.add = 2531011;
    s_rand32.x = s_rand32.mul * s_rand32.x + s_rand32.add;
    s_rand16.x = (unsigned int)(s_rand32.x >> 32);
    s_rand16.mul = 1566083941;
    s_rand16.add = 2531011;
    return seed;
}

#if 0  // 2026-11-12: superseded, the PC build compiles the matched C of func_ov002_02128d7c now
// (was under #ifdef DQ5_PC while the function was DQV's asm)
// the seed func_ov002_02128d7c gives s_rand32: the MD5 of the low entropy
// data, its four words folded by xor into both halves
static unsigned long long slimeTouchPcEntropySeed()
{
    unsigned int digest[4];
    unsigned int entropy[8];
    unsigned long long seed;
    OS_GetLowEntropyData(entropy);
    MATH_CalcMD5(digest, entropy, sizeof(entropy));
    seed = ((unsigned long long)(digest[1] ^ digest[3]) << 32) | (digest[0] ^ digest[2]);
    seed ^= (seed << 32) | (seed >> 32);
    return seed;
}

// 0x02128D7C: seeds both random contexts from the low entropy data
// (s_rand32 one step on, s_rand16 from its high word)
extern "C" void func_ov002_02128d7c()
{
    s_rand32.x = slimeTouchPcEntropySeed();
    s_rand32.mul = (1566083941ULL << 32) + 1812433253ULL;
    s_rand32.add = 2531011;
    s_rand32.x = s_rand32.mul * s_rand32.x + s_rand32.add;
    s_rand16.x = (unsigned int)(s_rand32.x >> 32);
    s_rand16.mul = 1566083941;
    s_rand16.add = 2531011;
}
#endif


static inline unsigned int Rand32(MATHRandContext32* context, unsigned int max)
{
    context->x = context->mul * context->x + context->add;
    if (max == 0) {
        return (unsigned int)(context->x >> 32);
    }
    return (unsigned int)(((context->x >> 32) * max) >> 32);
}

// a number in [lo, hi]
ARM int slimeTouchRand(int lo, int hi)
{
    int range = hi - lo;
    if (range == 0) {
        return lo;
    }
    return lo + Rand32(&s_rand32, range + 1);
}

// an index by weights (SlimeRace's 0x0212866c)
ARM int slimeTouchRandWeighted(const int* weights, int count)
{
    int total = 0;
    int i;
    int r;
    for (i = 0; i < count; i++) {
        total += weights[i];
    }
    if (total > 0) {
        r = Rand32(&s_rand32, total);
        for (i = 0; i < count; i++) {
            r -= weights[i];
            if (r < 0) {
                return i;
            }
        }
    }
    return 0;
}

ARM int unkfunc_dqv_ov002_02128f34()
{
    return ((REG_POWER_CNT & 0x8000) >> 15) == 0;
}

ARM void unkfunc_dqv_ov002_02128f54()
{
    s_unk_02c = 1;
}

// DEMOReadKey
ARM void slimeTouchReadKeys()
{
    unsigned short data = PAD_Read();
    s_keys.trigger = data & (data ^ s_keys.press);
    s_keys.release = s_keys.press & (data ^ s_keys.press);
    s_keys.press = data;
}

ARM void unkfunc_dqv_ov002_02128fc4()
{
}

ARM int unkfunc_dqv_ov002_02128fc8()
{
    return s_settings_unk_7c;
}

ARM int unkfunc_dqv_ov002_02128fd8()
{
    return 0;
}

// a player's state (one player: every number gets the same)
ARM SlimeTouchGame* slimeTouchGetGame(int player)
{
    switch (player) {
    case 0:
        return &s_game;
    }
    return &s_game;
}

// a piece of a player's board (0-16; else the first)
ARM SlimeTouchPiece* slimeTouchGetPiece(int player, int index)
{
    if (index >= 0 && index < 17) {
        SlimeTouchGame* game = slimeTouchGetGame(player);
        if (game != NULL) {
            return &game->pieces[index];
        }
    }
    return s_game.pieces;
}

// the bonus kind (1-3) of the object on pieces 8-11 (index < 0: the current one)
ARM int unkfunc_dqv_ov002_02129030(int player, int index)
{
    int kind = 0;
    if (index < 0) {
        index = slimeTouchGetGame(player)->unk_840;
    }
    if (index >= 0 && index < 4) {
        switch (slimeTouchGetPiece(player, index + 8)->object) {
        case 0x1a:
            kind = 1;
            break;
        case 0x1b:
            kind = 2;
            break;
        case 0x1c:
            kind = 3;
            break;
        default:
            kind = 0;
            break;
        }
    }
    if (kind == 0) {
        // DQV calls it and drops the result (perhaps a print compiled out)
        slimeTouchGetGame(player);
    }
    return kind;
}

ARM int slimeTouchGetPieceIndex(SlimeTouchPiece* piece)
{
    return piece - s_game.pieces;
}

// a new game (the inline function above, for player 0)
extern "C" ARM void slimeTouchNewGame()
{
    slimeTouchResetPlayer(0);
}

ARM void unkfunc_dqv_ov002_021291e0(int n)
{
    SlimeTouchGame* game = slimeTouchGetGame(0);
    game->unk_8d0 -= n;
}

// a step for the angle a (b: its side), *out (DQV returns the alpha, 1-31)
extern "C" ARM int func_ov002_02129200(int a, int b, int* out)
{
    int angle = a * 255;
    angle /= 0xf0000;
    u16 idx = (angle << 8) - angle;
    s16 sin = FX_SinIdx(idx);
    s16 cos = FX_CosIdx(idx);
    int abs = sin;
    if (abs < 0) {
        abs = -abs;
    }
    int v = (s16)abs * 63 >> 12;
    if (v < 1) {
        v = 1;
    } else if (v > 31) {
        v = 31;
    }
    int step = (31 - v) * 4;
    if (cos < 0) {
        step *= -1;
    }
    if (b == 0) {
        step *= -1;
    }
    *out = step;
    return v;
}

ARM void unkfunc_dqv_ov002_021292ac(int player)
{
    SlimeTouchGame* game = slimeTouchGetGame(player);
    if (game->unk_86c == 0) {
        game->unk_86c = 1;
        game->unk_84c = -0x40;
    }
}

// the stage mark drawn at the step of angle x (b: its side): unk declared before scale, and alpha
// before unk in the fade-in branch (the order gives DQV's callee-saved registers)
extern "C" ARM void func_ov002_021292d4(int x, int b, int c, int d, int e)
{
    int offset;
    int alpha = func_ov002_02129200(x, b, &offset);
    int unk = -1;
    int scale = FX32_ONE;
    if (b == 0) {
        offset = 0;
        if (x < 0x10000) {
            int t = FX_Divide(x, 0x10000);
            alpha = t * 31 >> 12;
            unk = (FX32_ONE - t) * 0x50 >> 12;
        } else if (x <= 0x72000) {
            alpha = 31;
        } else {
            scale = FX32_ONE - FX_Divide(x - 0x72000, 0x6000);
            alpha = scale * 31 >> 12;
        }
    }
    if (alpha > 0 && scale > 0) {
        slimeTouchDrawStageMark(c + offset, d, e, b, alpha, unk, scale);
    }
}

// the stage's effect still runs its animation 2
ARM int unkfunc_dqv_ov002_02129398(SlimeTouchGame* game)
{
    return slimeTouchIsEffectPlaying(game->unk_8cc, 2);
}

// the stage number drawn (shown: the next one; 1000 or more: the game cleared)
ARM void slimeTouchDrawStageNumber(int player)
{
    SlimeTouchGame* game = slimeTouchGetGame(player);
    int stage = game->stage;
    int show = 1;
    int bgm = 0;
    if (game->unk_8d4 > 0x78000) {
        s_unk_044 = 1;
        game->unk_8d4 = 0x78000;
    } else {
        if (game->unk_860 >= 5) {
            stage = stage * 1000;
            bgm = 28;
        } else {
            if (stage >= 1000) {
                stage = game->stage = stage / 1000;
                bgm = 31;
            }
            stage++;
        }
        if (s_unk_044 == 1) {
            game->unk_8d4 = 0x78000;
            s_unk_044 = 0;
            game->unk_8c8 = bgm;
        }
        show = 0;
    }
    if (stage > 99 && stage < 1000) {
        return;
    }
    int x = s_settings_unk_68;
    int y = s_settings_unk_60;
    SlimeTouchPiece* piece = slimeTouchGetPiece(player, 12);
    if (show == 0) {
        x = s_settings_unk_24;
        if (piece->object == 0x15) {
            unkfunc_dqv_ov002_021292ac(player);
        }
    }
    if (game->unk_86c == 1) {
        game->unk_8d4 = 0x78000;
        return;
    }
    if (unkfunc_dqv_ov002_02129398(game)) {
        return;
    }
    if (game->unk_8c8 != 0) {
        SoundManager::play(game->unk_8c8, 15);
        game->unk_8c8 = 0;
        game->unk_8d8 = 0xc000;
        game->unk_8d4 = 0x78000;
    }
    if (stage >= 1000) {
        x -= 6;
    } else if (stage >= 10) {
        x += s_settings_unk_5c;
    }
    func_ov002_021292d4(game->unk_8d4, show, x, y, stage);
}

ARM void unkfunc_dqv_ov002_02129534(int kind)
{
    SlimeTouchGame* game = slimeTouchGetGame(0);
    if (kind == 7 && game->unk_864 == 0) {
        if (game->unk_8d4 == 0) {
            unkfunc_dqv_ov002_021292ac(0);
        } else {
            slimeTouchDrawStageNumber(0);
        }
    }
}

ARM void unkfunc_dqv_ov002_02129574(int kind)
{
    if (unkfunc_dqv_ov002_02128f34() != 0) {
        SlimeTouchGame* game = slimeTouchGetGame(0);
        int stage = game->stage;
        int n = game->unk_848;
        if (stage > 99) {
            stage /= 1000;
        }
        slimeTouchDrawNumber2(stage);
        slimeTouchDrawNumber(n, 0, 0, 0, 0);
    } else {
        unkfunc_dqv_ov002_02129534(kind);
    }
}

ARM void slimeTouchPushMessage(int a, int b)
{
    int i;
    for (i = 7; i >= 1; i--) {
        s_messages[i] = s_messages[i - 1];
    }
    s_messages[i].unk_00 = a;
    s_messages[i].unk_04 = b;
    s_messages[i].unk_08 = 120;
}

// the stage moved on (or back); past 99 the game is won, or (wrap) starts again
ARM int slimeTouchChangeStage(int player, int delta, int wrap)
{
    SlimeTouchGame* game = slimeTouchGetGame(player);
    int stage = game->stage + delta;
    if (stage < 1000) {
        if (stage < 1) {
            if (wrap == 0) {
                stage = 1;
            } else {
                stage = 99;
            }
        } else if (stage > 99) {
            if (wrap != 0) {
                stage = 1;
            } else {
                game->unk_868 = 1;
                game->unk_84c = 0;
                game->unk_850 = 0;
                stage = 99;
            }
        }
        game->stage = stage;
    }
    return stage;
}

ARM int unkfunc_dqv_ov002_021296c8(int player, int object, int* bonus, int* out)
{
    SlimeTouchGame* game = slimeTouchGetGame(player);
    int stage = game->stage;
    int result = 0;
    int score = unkfunc_dqv_ov002_0212dd3c(object, 3);
    int extra = -1;
    int chain = -1;
    if (object >= 4) {
        int i = object - 4;
        if (i >= 0 && i < 17) {
            game->unk_884[i]++;
            if (game->unk_884[i] > 99) {
                game->unk_884[i] = 99;
            }
        }
    } else {
        int want = unkfunc_dqv_ov002_02129030(player, -1);
        if (want != 0) {
            if (object == want) {
                result = 2;
                game->unk_840++;
                game->unk_858++;
                if (game->unk_840 >= 4) {
                    game->unk_844++;
                    result = 3;
                    chain = unkfunc_dqv_ov002_0212b3e8(player);
                    game->unk_850 = game->unk_84c;
                    game->unk_84c = 0;
                    if (game->unk_840 <= game->unk_858) {
                        game->unk_858 = 0;
                        extra = unkfunc_dqv_ov002_0212de90(stage, 9);
                        game->unk_85c++;
                    }
                    int cleared = game->unk_844;
                    if (unkfunc_dqv_ov002_0212de90(stage, 1) <= cleared) {
                        result = 4;
                        if (cleared <= game->unk_85c) {
                            game->unk_85c = 0;
                            game->unk_860++;
                        }
                        game->unk_8d4 = 0xf0000;
                    }
                }
            } else {
                game->unk_860 = game->unk_85c = game->unk_858 = 0;
                score *= -1;
                result = 1;
            }
        }
    }
    int total = game->unk_848 + score;
    if (extra > 0) {
        total += extra;
    }
    if (chain > 0) {
        total += chain;
    }
    if (total < -999999) {
        total = -999999;
    } else if (total > 999999) {
        total = 999999;
    }
    game->unk_848 = total;
    if (out != NULL) {
        *out = score;
    }
    if (bonus != NULL) {
        *bonus = extra;
    }
    return result;
}

ARM int unkfunc_dqv_ov002_021298b0(int player, int n)
{
    int result = 0;
    if (n < 4) {
        int kind = unkfunc_dqv_ov002_02129030(player, -1);
        if (kind != 0) {
            if (n != kind) {
                result = 2;
            } else {
                result = 1;
                // DQV calls it and drops the result (perhaps a print compiled out)
                slimeTouchGetGame(player);
            }
        }
    }
    return result;
}

ARM void unkfunc_dqv_ov002_021298f8(int a)
{
    func_ov002_0212a238(0, a);
}

ARM void unkfunc_dqv_ov002_0212990c(int a, int b)
{
    slimeTouchHitPieces(0, a, b);
}

ARM void unkfunc_dqv_ov002_02129924(int a, int b, int c)
{
    slimeTouchStepPieces(0, a, b, c);
}

// the board's rotations (s_settings_unk_28, unk_78), with a half turn when 0x02128f34 says so
ARM void slimeTouchSetBoardRotation()
{
    MtxFx33 flip;
    func_02061b88(&flip);
    if (unkfunc_dqv_ov002_02128f34()) {
        func_02061c88(&flip, data_02090d20[0], data_02090d20[1]);
    }
    MtxFx33 rotA;
    func_02061b88(&rotA);
    u16 a = s_settings_unk_28;
    func_02061c6c(&rotA, FX_SinIdx(a), FX_CosIdx(a));
    MTX_Concat33(&rotA, &rotA, &flip);      // (DQV's: into flip, which nothing reads after)
    MtxFx33 rotB;
    func_02061b88(&rotB);
    u16 b = s_settings_unk_78;
    func_02061c6c(&rotB, FX_SinIdx(b), FX_CosIdx(b));
    MTX_Concat33(&rotB, &rotB, &flip);
    MtxFx33 still;
    func_02061b88(&still);
    if (unkfunc_dqv_ov002_02128f34()) {
        slimeTouchDrawPieces(0, &still, 12, 13);
        slimeTouchDrawPieces(0, &still, 13, 14);
        slimeTouchDrawPieces(0, &still, 16, 17);
    } else {
        slimeTouchDrawPieces(0, &rotA, 0, 8);
        slimeTouchDrawPieces(0, &rotB, 8, 12);
        slimeTouchDrawPieces(0, &still, 14, 15);
        slimeTouchDrawPieces(0, &still, 15, 16);
    }
}

ARM int unkfunc_dqv_ov002_02129acc(int player)
{
    SlimeTouchGame* game = slimeTouchGetGame(player);
    if (game->unk_854 == 2) {
        return 2;
    }
    if (game->unk_868 != 0) {
        return 3;
    }
    return 1;
}

// the board's pieces emptied (keep: their state kept)
ARM void slimeTouchClearPieces(int player, int keep)
{
    for (int i = 0; i < 17; i++) {
        SlimeTouchPiece* piece = slimeTouchGetPiece(player, i);
        piece->object = 0;
        if (keep == 0) {
            piece->renderObj = NULL;
            for (int j = 0; j < 4; j++) {
                piece->unk_04[j] = 0;
                piece->unk_14[j] = 0;
            }
            piece->unk_24 = -1;
            piece->unk_28 = 0;
            piece->unk_2c = 0;
            piece->sprite = NULL;
        }
    }
}

// how many of the pieces in *mask (none: the first 8) hold an object; *mask: which
ARM int unkfunc_dqv_ov002_02129b6c(int player, unsigned int* mask)
{
    unsigned int want = 0xff;
    if (mask != NULL && *mask != 0) {
        want = *mask;
    }
    int count = 0;
    unsigned int found = 0;
    for (int i = 0; i < 17; i++) {
        if (want & (1 << i)) {
            if (slimeTouchGetPiece(player, i)->object != 0) {
                found |= 1 << i;
                count++;
            }
        }
    }
    if (mask != NULL) {
        *mask = found;
    }
    return count;
}

static inline unsigned short Rand16(MATHRandContext16* context, unsigned short max)
{
    context->x = context->mul * context->x + context->add;
    if (max == 0) {
        return (unsigned short)(context->x >> 16);
    }
    return (unsigned short)(((context->x >> 16) * max) >> 16);
}

// the index-th set bit of mask (index < 0: a random one)
ARM int unkfunc_dqv_ov002_02129bd8(unsigned int mask, int index)
{
    int i;
    if (mask != 0) {
        if (index < 0) {
            int count = 0;
            for (i = 0; i < 32; i++) {
                if (mask & (1 << i)) {
                    count++;
                }
            }
            index = Rand16(&s_rand16, count);
        }
        int n = 0;
        for (i = 0; i < 32; i++) {
            if (mask & (1 << i)) {
                if (index == n) {
                    return i;
                }
                n++;
            }
        }
    }
    return 0;
}

ARM int unkfunc_dqv_ov002_02129c88(int object, int kind)
{
    int result = 0;
    switch (kind) {
    case 1:
        result = unkfunc_dqv_ov002_0212e058(object, 1);
        break;
    case 8:
        break;
    case 9:
        result = 1;
        break;
    }
    return result;
}

// a piece set up with an object, at its look's place
ARM void unkfunc_dqv_ov002_02129cc0(SlimeTouchPiece* piece, int object, SlimeTouchPieceLook* look, int kind)
{
    slimeTouchSetPieceObject(piece, object, unkfunc_dqv_ov002_02129c88(object, kind));
    piece->pos.x = look->unk_00;
    piece->pos.y = look->unk_04;
    piece->pos.z = look->unk_08;
    piece->unk_40 = 0;
    piece->unk_44 = 0x7fffffff;
    piece->object = object;
    piece->unk_4c = unkfunc_dqv_ov002_0212dd3c(object, 2);
    piece->unk_50 = 31;
    piece->unk_54 = 0;
    piece->unk_58 = kind;
    piece->unk_5c = 0;
    piece->unk_60 = 0;
    piece->unk_64 = 0;
    piece->unk_68 = 0;
    piece->unk_6c = -1;
    piece->unk_70 = 0;
    piece->unk_74 = 1;
    piece->unk_78 = 0x7fff;
    piece->unk_7a = 0;
}

// pieces 8-11 set up for a stage (none past 99)
ARM void unkfunc_dqv_ov002_02129d74(int player, int stage)
{
    for (int i = 8; i < 12; i++) {
        SlimeTouchPiece* piece = slimeTouchGetPiece(player, i);
        if (stage > 99) {
            piece->object = 0;
            piece->unk_74 = 0;
        } else {
            int object = unkfunc_dqv_ov002_0212e038(stage);
            if (object != 0) {
                unkfunc_dqv_ov002_02129cc0(piece, object, &s_pieceLooks[i], s_pieceLooks[i].unk_0c);
                piece->unk_44 = (i - 8) << 14;
                piece->unk_7a = 0x4000;
            }
        }
    }
}

ARM SlimeTouchPiece* unkfunc_dqv_ov002_02129e04(int player, int index, int a)
{
    SlimeTouchPiece* piece = slimeTouchGetPiece(player, index);
    unkfunc_dqv_ov002_02129cc0(piece, a, &s_pieceLooks[index], s_pieceLooks[index].unk_0c);
    return piece;
}

ARM void unkfunc_dqv_ov002_02129e40(int a)
{
    unkfunc_dqv_ov002_02129e04(a, 0xc, 0x15);
}

ARM void unkfunc_dqv_ov002_02129e54(int a)
{
    unkfunc_dqv_ov002_02129e04(a, 0xd, 0x16);
}

// the stage's four numbers: random in [lo, hi] (the stage's values 12 and 13), sorted, all different
ARM void slimeTouchRollStageNumbers(SlimeTouchGame* game)
{
    game->unk_870 = 0;
    for (int i = 0; i < 4; i++) {
        game->unk_874[i] = 0;
    }
    int stage = game->stage;
    int lo = unkfunc_dqv_ov002_0212de90(stage, 12);
    int hi = unkfunc_dqv_ov002_0212de90(stage, 13);
    if (lo * hi == 0) {
        return;
    }
    int range = hi - lo;
    if (range < 3) {
        return;
    }
    for (int i = 0; i < 4; i++) {
        game->unk_874[i] = lo + Rand32(&s_rand32, range + 1);
    }
    for (int i = 0; i < 3; i++) {
        for (int j = i + 1; j < 4; j++) {
            int b = game->unk_874[j];
            int a = game->unk_874[i];
            if (a > b) {
                game->unk_874[i] = b;
                game->unk_874[j] = a;
            } else if (a == b) {
                game->unk_874[j] = b + 1;
                if (hi < game->unk_874[j]) {
                    game->unk_874[j] = game->unk_874[i];
                    if (i == 0) {
                        game->unk_874[i] = lo;
                    } else {
                        game->unk_874[i] = game->unk_874[i - 1] + 1;
                        if (game->unk_874[i] == game->unk_874[j]) {
                            game->unk_874[i] = lo;
                            i = -1;
                            break;
                        }
                    }
                }
            }
        }
    }
}

ARM int unkfunc_dqv_ov002_02129fd4(fx32 x)
{
    int effect = slimeTouchStartEffect(2, (x >> FX32_SHIFT) + 0x16, 0xb0, FX32_ONE, 0x20);
    SoundManager::playSe(0x217, 0);
    return effect;
}

// the bonus row's time; when it is up the next stage starts: 1 once it has
ARM int slimeTouchUpdateBonusTime(int player, int dt)
{
    SlimeTouchGame* game = slimeTouchGetGame(player);
    if (game->unk_8d4 != 0) {
        if (game->unk_8d8 > 0) {
            game->unk_8d8 -= dt;
        } else if (game->unk_86c != 1) {
            game->unk_8d4 -= dt;
        }
        if (game->unk_8d4 > 0) {
            return 0;
        }
        if (game->unk_860 >= 5) {
            game->unk_860 = 0;
            game->stage *= 1000;
        } else {
            slimeTouchChangeStage(player, 1, 0);
        }
        game->unk_8d0 = 0;
        game->unk_8d4 = 0;
        game->unk_844 = 0;
    }
    if (unkfunc_dqv_ov002_02129acc(player) == 3) {
        game->unk_840 = 4;
        return 0;
    }
    if (game->unk_86c == 1) {
        return 0;
    }
    unkfunc_dqv_ov002_02129d74(player, game->stage);
    game->unk_840 = 0;
    game->unk_8d0 = 0x1e000;
    game->unk_84c = game->unk_850;
    game->unk_86c = 3;
    slimeTouchRollStageNumbers(game);
    return 1;
}

// whether pieces 8-11 are all set and of a kind
ARM int slimeTouchIsRowComplete(int player, int kind)
{
    if (slimeTouchGetGame(player)->unk_840 < 4) {
        return 0;
    }
    for (int i = 8; i < 12; i++) {
        SlimeTouchPiece* piece = slimeTouchGetPiece(player, i);
        if (piece->object == 0) {
            return 0;
        }
        if (kind != piece->unk_58) {
            return 0;
        }
    }
    return 1;
}

ARM void unkfunc_dqv_ov002_0212a188(int player, int a)
{
    SlimeTouchGame* game = slimeTouchGetGame(player);
    int state = game->unk_864;
    if (state == 0) {
        if (slimeTouchUpdateBonusTime(player, a) != 0) {
            game->unk_864 = 1;
        }
    } else if (state == 1) {
        if (slimeTouchIsRowComplete(player, 12) != 0) {
            for (int i = 8; i < 12; i++) {
                SlimeTouchPiece* piece = slimeTouchGetPiece(player, i);
                piece->unk_58 = 13;
                slimeTouchSetPieceObject(piece, piece->object, 5);
            }
            game->unk_864 = 2;
        }
    } else {
        if (slimeTouchIsRowComplete(player, 14) != 0) {
            game->unk_864 = 0;
        }
    }
}

// what a piece holds: an index of g_slimeTouchObjects (1-3 the bonus ones,
// 4-20 the ordinary ones); only the empty value has a name so far. The spawn
// below holds it as the enum: DQV keeps its 'none, so pick one' test, which
// mwcc folds away for an int.
enum SlimeTouchObjectId {
    SLIME_TOUCH_OBJECT_NONE = 0
};

// the bonus timer, the piece 12 swap, and the new objects of a turn
extern "C" ARM void func_ov002_0212a238(int player, int a)
{
    unkfunc_dqv_ov002_0212a188(player, a);
    SlimeTouchGame* game = slimeTouchGetGame(player);
    int stage = game->stage;
    if (game->unk_86c == 3 && game->unk_8d0 <= 0) {
        game->unk_86c = 0;
        SlimeTouchPiece* piece = slimeTouchGetPiece(player, 12);
        int old;
        int anim = 21;
        if (stage > 99) {
            anim = 29;
        }
        old = piece->object;
        unkfunc_dqv_ov002_02129e04(player, 12, anim);
        int alpha = 31;
        int fade = 0;
        if (old != anim) {
            unkfunc_dqv_ov002_02129fd4(piece->pos.x);
            alpha = 1;
            fade = 1;
        }
        piece->unk_50 = alpha;
        piece->unk_54 = fade;
    }
    if (game->unk_840 < 4 && game->unk_8d4 == 0 && game->unk_8d0 <= 0) {
        game->unk_8d0 = unkfunc_dqv_ov002_0212dfe8(stage);
        int count = unkfunc_dqv_ov002_0212de90(stage, 3);
        int max = unkfunc_dqv_ov002_0212de90(stage, 2);
        for (int i = 0; i < count; i++) {
            unsigned int mask = 0;
            if (max <= unkfunc_dqv_ov002_02129b6c(player, &mask)) {
                break;
            }
            SlimeTouchObjectId object = SLIME_TOUCH_OBJECT_NONE;
            if (object == SLIME_TOUCH_OBJECT_NONE) {
                game->unk_870++;
                for (int j = 0; j < 4; j++) {
                    if (game->unk_870 == game->unk_874[j]) {
                        object = (SlimeTouchObjectId)unkfunc_dqv_ov002_02129030(player, j);
                        break;
                    }
                }
                if (object == SLIME_TOUCH_OBJECT_NONE) {
                    object = (SlimeTouchObjectId)unkfunc_dqv_ov002_0212e018(stage);
                }
            }
            if (object != SLIME_TOUCH_OBJECT_NONE) {
                int index = unkfunc_dqv_ov002_02129bd8(mask ^ 0xff, -1);
                if (index >= 0) {
                    SlimeTouchPiece* piece = slimeTouchGetPiece(player, index);
                    unkfunc_dqv_ov002_02129cc0(piece, object, &s_pieceLooks[index], s_pieceLooks[index].unk_0c);
                    piece->unk_44 = 0x7fffffff;
                }
            }
        }
    }
}

// a piece's place in whole pixels (0x0212a418 passes 0 for unused)
ARM void slimeTouchGetPiecePixelPos(SlimeTouchPiece* piece, int* x, int* y, int unused)
{
    *x = piece->pos.x >> FX32_SHIFT;
    *y = piece->pos.y >> FX32_SHIFT;
}

// whether a point touches a piece
ARM int slimeTouchIsPieceTouched(int x, int y, SlimeTouchPiece* piece)
{
    int result = 0;
    int px;
    int py;
    slimeTouchGetPiecePixelPos(piece, &px, &py, 0);
    px -= x;
    px = px < 0 ? -px : px;
    py -= y;
    if (px < 12 && py < 17 && py >= -3) {
        result = 1;
    }
    return result;
}

ARM void unkfunc_dqv_ov002_0212a484(SlimeTouchPiece* piece, int a, int anim, int se, int b, int c)
{
    slimeTouchSetPieceObject(piece, piece->object, a);
    int x = piece->unk_60;
    int y = piece->unk_64;
    if (anim >= 0) {
        slimeTouchStartEffect(anim, x, y, FX32_ONE, 0x10);
    }
    if (se != 0) {
        SoundManager::playSe(se, 0);
    }
    if (b != 0) {
        piece->unk_24 = c;
        piece->unk_28 = b;
    }
}

// starts a piece's move a (0-5): the row of s_unk_e934 by a and the piece's
// state, the animation by the object or the row, the sound and the speed
// (the object read through a pointer in the call keeps DQV's second load; the
// row's first two fields go into locals before the speed, which is a zero
// default and an if; the animation index is taken before the counter steps)
extern "C" ARM void func_ov002_0212a4fc(SlimeTouchPiece* piece, int a)
{
    int kind;
    if (a == 4) {
        kind = 0;
    } else if (piece->object >= 4 && piece->object <= 0x14) {
        a = 5;
        kind = 0;
    } else if (a == 0) {
        int object = unkfunc_dqv_ov002_02129030(unkfunc_dqv_ov002_02128fd8(), -1);
        kind = 0;
        if (object == piece->object) {
            kind = 1;
        }
    } else if (piece->unk_6c >= 0) {
        kind = 3;
    } else {
        kind = 1;
        switch (piece->unk_68) {
            case 1:
                kind = 0;
                break;
            case 3:
            case 4:
                kind = 2;
                break;
        }
    }
    SlimeTouchMove* row = &s_unk_e934[a][kind];
    int anim;
    int* object = &piece->object;
    fx32 speed;
    int p0;
    int p1;
    if (piece->object >= 4) {
        int column = 5;
        if (a == 4) {
            column = 3;
        }
        anim = unkfunc_dqv_ov002_0212e058(*object, column);
    } else {
        int index = piece->unk_70 & 1;
        piece->unk_70++;
        anim = row->anim[index];
    }
    p0 = row->unk_00;
    p1 = row->unk_04;
    speed = 0;
    if (a != 2) {
        speed = s_settings_unk_2c << FX32_SHIFT;
    }
    unkfunc_dqv_ov002_0212a484(piece, anim, p0, p1, row->se, speed);
}

// a touch at (x, y): the touchable pieces it hits react
ARM void slimeTouchHitPieces(int player, int x, int y)
{
    for (int i = 0; i < 17; i++) {
        SlimeTouchPiece* piece = slimeTouchGetPiece(player, i);
        // states 1-3 are the touchable ones
        if (piece->object != 0 && piece->unk_4c > 0 && (unsigned int)(piece->unk_58 - 1) <= 2
            && slimeTouchIsPieceTouched(x, y, piece)) {
            piece->unk_60 = x;
            piece->unk_64 = y;
            if (--piece->unk_4c > 0) {
                if (piece->unk_58 == 2) {
                    int time = piece->unk_44;
                    int longer = time + unkfunc_dqv_ov002_0212dd3c(piece->object, 6);
                    if (longer < time) {
                        longer = 0x7fffffff;
                    }
                    piece->unk_44 = longer;
                }
                // DQV calls it and drops the result (perhaps a print compiled out)
                slimeTouchGetGame(player);
                func_ov002_0212a4fc(piece, 0);
            } else {
                piece->unk_4c = 0;
                piece->unk_58 = 5;
            }
        }
    }
}

ARM int unkfunc_dqv_ov002_0212a704(int player)
{
    SlimeTouchGame* game = slimeTouchGetGame(player);
    int n = game->unk_84c;
    int k;
    if (n < 0) {
        k = 0x199;
    } else {
        k = unkfunc_dqv_ov002_0212de90(game->stage, 7);
    }
    return k * n;
}

ARM void unkfunc_dqv_ov002_0212a738(int player, int state)
{
    SlimeTouchPiece* piece = slimeTouchGetPiece(player, 16);
    if (state != piece->unk_74) {
        piece->unk_74 ^= 1;
        piece->unk_40 = 0;
        for (int i = 0; i < 4; i++) {
            piece->unk_14[i] = 0;
        }
    }
}

// the first 8 pieces holding an object (but one) sent off
ARM void slimeTouchSendOffPieces(int player, SlimeTouchPiece* except)
{
    unsigned int mask = 0xff;
    if (except != NULL) {
        mask = (1 << slimeTouchGetPieceIndex(except)) ^ 0xff;
    }
    for (int i = 0; i < 8; i++) {
        if (mask & (1 << i)) {
            SlimeTouchPiece* piece = slimeTouchGetPiece(player, i);
            if (piece->object != 0) {
                func_ov002_0212a4fc(piece, 4);
                piece->unk_58 = 7;
                piece->unk_40 = 0;
                piece->unk_44 = 0x7fffffff;
                piece->unk_5c = 0;
            }
        }
    }
}

// a piece's turn: object 0x1D bobs by its phase (unk_40), the others turn by a * b / 4
ARM void slimeTouchTurnPiece(SlimeTouchPiece* piece, int a, int b)
{
    if (piece->object == 0x1d) {
        piece->pos.y = 0x8a000 - (FX32_ONE - FX_CosIdx((u16)(piece->unk_40 >> 2))) * s_settings_unk_64;
        return;
    }
    piece->unk_7a += (short)((short)FX_Mul(b, a) / 4);
}

ARM void unkfunc_dqv_ov002_0212a894(SlimeTouchPiece* piece, int a, int player)
{
    SlimeTouchGame* game = slimeTouchGetGame(player);
    if (game->unk_86c == 3) {
        return;
    }
    if (piece->unk_54 != 0) {
        int alpha = piece->unk_50 + piece->unk_54;
        if (alpha > 31) {
            alpha = 31;
        } else if (alpha < 1) {
            alpha = 1;
        }
        if (alpha == piece->unk_50) {
            piece->unk_54 = 0;
        } else {
            piece->unk_50 = alpha;
        }
    }
    fx32* coord = &piece->pos.z;
    if (piece->unk_58 == 15) {
        coord = &piece->pos.x;
    }
    fx32 v = *coord;
    int speed = unkfunc_dqv_ov002_0212a704(player);
    v += FX_Mul(speed, a);
    if (v >= 0xb2000) {
        piece->unk_78 = 31;
        v = 0xb2000;
        if (game->unk_854 != 3 && game->stage > 99) {
            game->unk_864 = 0;
            game->unk_8d4 = 0xf0000;
            game->unk_8cc = unkfunc_dqv_ov002_02129fd4(piece->pos.x);
            piece->unk_50 = 30;
            piece->unk_54 = -1;
            game->unk_854 = 3;
            slimeTouchSendOffPieces(player, NULL);
        } else if (game->unk_854 != 3) {
            game->unk_854 = 2;
        }
        slimeTouchTurnPiece(piece, a, speed);
    } else if (v > 0x6a000) {
        piece->unk_78 = 0x7fff;
        if (game->unk_84c > 0 && (piece->unk_40 & 0x8000)) {
            piece->unk_78 = 31;
        }
        game->unk_854 = 1;
        unkfunc_dqv_ov002_0212a738(player, 1);
        slimeTouchTurnPiece(piece, a, speed);
    } else {
        if (v < 0x22000) {
            piece->unk_7a = 0;
            game->unk_84c = 0;
            game->unk_86c = 2;
            v = 0x22000;
        } else {
            slimeTouchTurnPiece(piece, a, speed);
        }
        piece->unk_78 = 0x7fff;
        game->unk_854 = 0;
        unkfunc_dqv_ov002_0212a738(player, 0);
    }
    *coord = v;
    if (piece->object == 0x1d) {
        piece->unk_78 = 0x7fff;
    }
}

ARM void unkfunc_dqv_ov002_0212aa70(SlimeTouchPiece* piece, int a, int b)
{
    if (piece->unk_58 == 0xf) {
        unkfunc_dqv_ov002_0212a894(piece, a, b);
    }
}

// a piece's timer: when it runs out the piece moves on to its next state. The state is
// handled through a pointer: DQV reads unk_58 afresh for the switch after the limit's read
// of it (mwcc folds two reads of the same expression, not a read through another one)
extern "C" ARM void slimeTouchUpdatePieceTimer(SlimeTouchPiece* piece, int dt)
{
    int* state = &piece->unk_58;
    piece->unk_40 += dt;
    if (piece->unk_40 < 0) {
        piece->unk_40 = 0x7fffffff;
    }
    int limit = piece->unk_44;
    if (piece->unk_58 == 1) {
        limit /= 2;
    }
    if (limit <= 0) {
        limit = 0x7fffffff;
    }
    if (limit > piece->unk_40) {
        return;
    }
    int object = piece->object;
    switch (*state) {
    case 1:
    case 3:
        piece->unk_40 = limit;
        return;
    case 2:
        piece->unk_40 = 0x3fffffff;
        piece->unk_44 = 0x7fffffff;
        *state = 3;
        slimeTouchSetPieceObject(piece, object, unkfunc_dqv_ov002_0212e058(piece->object, 3));
        return;
    case 8:
        piece->unk_40 = 0;
        *state = 9;
        slimeTouchSetPieceObject(piece, object, 1);
        return;
    default:
        piece->unk_40 = 0;
        return;
    }
}

ARM void unkfunc_dqv_ov002_0212ab70(int player, int kind)
{
    if (kind != 0 && kind != 1) {
        SlimeTouchGame* game = slimeTouchGetGame(player);
        SlimeTouchPiece* piece = slimeTouchGetPiece(player, game->unk_840 + 7);
        piece->unk_58 = 0xb;
        slimeTouchSetPieceObject(piece, piece->object, 3);
    }
}

// a piece played out: its result, the message (and a bonus's)
ARM void slimeTouchResolvePiece(int player, SlimeTouchPiece* piece)
{
    char* text = NULL;
    int bonus = -1;
    if (piece->unk_4c > 0) {
        switch (unkfunc_dqv_ov002_021298b0(player, piece->object)) {
            case 0:
                break;
            case 1:
                text = s_str_lost;
                break;
            case 2:
                break;
        }
    } else {
        int result = unkfunc_dqv_ov002_021296c8(player, piece->object, &bonus, &piece->unk_5c);
        piece->unk_68 = result;
        piece->unk_6c = bonus;
        func_ov002_0212a4fc(piece, 3);
        piece->unk_58 = 7;
        piece->unk_40 = 0;
        piece->unk_44 = 0x7fffffff;
        switch (result) {
            case 3:
            case 4:
                slimeTouchSendOffPieces(player, piece);
                break;
        }
        switch (result) {
            case 4:
                text = s_str_stUp;
                if (unkfunc_dqv_ov002_02129acc(player) == 3) {
                    text = s_str_gameClear;
                }
                break;
            case 3:
                text = s_str_Clear;
                break;
            case 1:
                text = s_str_Miss;
                break;
            case 0:
            case 2:
                break;
        }
        unkfunc_dqv_ov002_0212ab70(player, result);
    }
    if (text == NULL) {
        return;
    }
    if (bonus >= 0) {
        int n = slimeTouchGetPieceIndex(piece);
        sprintf(s_bonusText, s_str_bounus_N, bonus);
        slimeTouchPushMessage((int)s_bonusText, -(n + 1));
    }
    slimeTouchPushMessage((int)text, slimeTouchGetPieceIndex(piece));
}

ARM int unkfunc_dqv_ov002_0212ad18(int value, SlimeTouchPiece* piece, int player)
{
    switch (piece->unk_58) {
    case 0x10:
        if (slimeTouchGetGame(player)->unk_854 == 0) {
            value /= 2;
        } else {
            value *= 2;
        }
        break;
    case 0x11:
    case 0x12:
    case 0x13:
        value /= 2;
        break;
    }
    return value;
}

// a piece's countdown (unk_24) by dt: when it runs out, the sound, then the next sound and
// time by the piece's kind. DQV: time is declared before se and set after it (-1 comes out
// as se - 1), case 4 comes first, and in case 3 both arms give sound 0x1F5 (the compare on
// unk_6c survives: two ids that are equal in this build)
extern "C" ARM void func_ov002_0212ad74(SlimeTouchPiece* piece, int dt)
{
    if (piece->unk_24 < 0) {
        return;
    }
    piece->unk_24 -= dt;
    if (piece->unk_24 > 0) {
        return;
    }
    piece->unk_24 = -1;
    if (piece->unk_28 != 0) {
        SoundManager::playSe(piece->unk_28, 0);
    }
    int time;
    int se = 0;
    time = -1;
    switch (piece->unk_68) {
        case 4:
            time = 0xe000;
            se = 0x199;
            break;
        case 3:
            time = 0x14000;
            se = 0x1f5;
            if (piece->unk_6c == 0) {
                se = 0x1f5;
            }
            break;
    }
    if (se != 0 && se != piece->unk_28) {
        piece->unk_28 = se;
        piece->unk_24 = time;
    }
}

struct SlimeTouchAnmRes {
    unsigned int anmHeader;                     // 0x00
    unsigned short numFrame;                    // 0x04
};

// steps a piece's animation by dt: the sprite's frame (the frame count read
// before the sum, DQV's order) or the four model animations
extern "C" ARM void func_ov002_0212ae08(SlimeTouchPiece* piece, int dt)
{
    if (piece->unk_74 != 1) {
        return;
    }
    SlimeTouchSprite* sprite = piece->sprite;
    int done = 0;
    if (sprite != NULL) {
        if (sprite->anim != 0) {
            int count = sprite->frameCount;
            int frame = piece->unk_14[0] + dt / 2;
            if (count <= frame >> FX32_SHIFT) {
                frame = (count - 1) << FX32_SHIFT;
                done = 1;
            }
            piece->unk_14[0] = frame;
        }
    } else {
        for (int i = 0; i < 4; i++) {
            if (piece->unk_04[i] != NULL) {
                piece->unk_14[i] += dt;
                int end = ((SlimeTouchAnmRes*)((NNSG3dAnmObj*)piece->unk_04[i])->resAnm)->numFrame << FX32_SHIFT;
                if (piece->unk_58 == 19) {
                    end = 0x2d000;
                }
                if (end <= piece->unk_14[i]) {
                    piece->unk_14[i] = 0;
                    done = 1;
                }
            }
        }
    }
    if (done != 1) {
        return;
    }
    int object = piece->object;
    switch (piece->unk_58) {
    case 17:
    case 18:
        piece->unk_74 = 0;
        break;
    case 1:
        piece->unk_40 = 0;
        piece->unk_44 = unkfunc_dqv_ov002_0212de34(piece->object);
        piece->unk_58 = 2;
    case 2: {
        int anim = unkfunc_dqv_ov002_0212e058(piece->object, 2);
        if (anim != piece->unk_2c) {
            slimeTouchSetPieceObject(piece, object, anim);
        }
        break;
    }
    case 3:
        piece->unk_40 = 0;
        piece->unk_58 = 4;
        break;
    case 6:
        func_ov002_0212a4fc(piece, 2);
        piece->unk_58 = 7;
        piece->unk_40 = 0;
        piece->unk_44 = 0x7fffffff;
        break;
    case 7:
        if (piece->unk_24 <= 0) {
            piece->object = 0;
            piece->unk_74 = 0;
        }
        break;
    case 9:
        piece->unk_58 = 10;
        slimeTouchSetPieceObject(piece, object, 2);
        break;
    case 11:
        piece->unk_58 = 12;
        slimeTouchSetPieceObject(piece, object, 4);
        break;
    case 13:
        piece->unk_58 = 14;
        slimeTouchSetPieceObject(piece, object, 0);
        break;
    }
}

// the pieces from..to-1 holding an object stepped (dt: the time passed)
ARM void slimeTouchStepPieces(int player, int dt, int from, int to)
{
    for (int i = from; i < to; i++) {
        SlimeTouchPiece* piece = slimeTouchGetPiece(player, i);
        if (piece->object != 0) {
            int t = unkfunc_dqv_ov002_0212ad18(dt, piece, player);
            if (piece->unk_58 == 5) {
                slimeTouchResolvePiece(player, piece);
            }
            func_ov002_0212ad74(piece, t);
            func_ov002_0212ae08(piece, t);
            unkfunc_dqv_ov002_0212aa70(piece, t, player);
            slimeTouchUpdatePieceTimer(piece, t);
            if (piece->unk_58 == 4) {
                slimeTouchResolvePiece(player, piece);
                piece->object = 0;
                piece->unk_74 = 0;
            }
        }
    }
}

// a piece's model drawn: turned, scaled and at its place
ARM void slimeTouchDrawPieceModel(SlimeTouchPiece* piece, const MtxFx33* rot, VecFx32* scale)
{
    func_0206ae30(scale);
    func_02067940(rot, &data_0210cf28.prmBaseRot);
    data_0210cf28.flag &= ~0xa4;
    VecFx32 trans = piece->pos;
    func_0206ae08((dss::Fix32Vector3*)&trans);
    func_0206adcc();
    G3d_Render(piece->renderObj);
    for (int i = 0; i < 4; i++) {
        if (piece->unk_04[i] != NULL) {
            *piece->unk_04[i] = piece->unk_14[i];
        }
    }
}

ARM fx32 unkfunc_dqv_ov002_0212b188(int i)
{
    fx32 result = FX32_ONE;
    if (i >= 0 && i < 8) {
        result = s_settings_unk_54;
    } else if (i >= 8 && i < 12) {
        result = s_settings_unk_50;
    }
    return result;
}

// a lifted piece's shadow: lower and fainter the higher it is
ARM void slimeTouchDrawPieceShadow(SlimeTouchPiece* piece)
{
    int x;
    int sprite = piece->unk_5c;
    if (piece->unk_58 != 7 || sprite == 0) {
        return;
    }
    x = piece->pos.x >> FX32_SHIFT;
    int y = (piece->pos.y >> FX32_SHIFT) - 32;
    int height = (piece->unk_40 >> FX32_SHIFT) - s_settings_unk_4c;
    if (height < 0) {
        height = 0;
    }
    int lift = s_settings_unk_30 + height * s_settings_unk_58 / s_settings_unk_48;
    int alpha = 31 - height * s_settings_unk_10 / s_settings_unk_20;
    if (alpha < 1) {
        alpha = 1;
    }
    slimeTouchDrawNumberRight(x + 8, y - lift, sprite, alpha);
}

// the pieces from..to-1 shown on the board drawn, each with its shadow
ARM void slimeTouchDrawPieces(int player, const MtxFx33* rot, int from, int to)
{
    VecFx32 scale;
    for (int i = from; i < to; i++) {
        SlimeTouchPiece* piece = slimeTouchGetPiece(player, i);
        if (piece->object != 0 && piece->unk_74 == 1) {
            if (piece->sprite != NULL) {
                slimeTouchDrawPieceSprite(piece);
            } else {
                fx32 s = unkfunc_dqv_ov002_0212b188(i);
                scale.x = s;
                scale.y = s;
                scale.z = s;
                slimeTouchDrawPieceModel(piece, rot, &scale);
            }
            slimeTouchDrawPieceShadow(piece);
        }
    }
}

// the bonus time: 1 while it does not count
ARM int slimeTouchIsBonusPaused(int player, int dt)
{
    if (unkfunc_dqv_ov002_02129acc(player) == 3) {
        return 1;
    }
    if (s_settings_unk_44 < 0) {
        s_settings_unk_44 = 0x1e000;
        return 1;
    }
    if (dt != 0 && s_settings_unk_44 == 0x1e000) {
        slimeTouchStartEffect(0, 200, 0xa4, FX32_ONE, 0x20);
        SoundManager::playSe(0x205, 0);
        slimeTouchGetPiece(player, 12)->unk_74 = 0;
        slimeTouchGetPiece(player, 16)->unk_74 = 0;
        SlimeTouchPiece* piece = slimeTouchGetPiece(player, 13);
        piece->pos.x = 228 * FX32_ONE;
        piece->pos.y = 166 * FX32_ONE;
        piece->pos.z = FX32_ONE;
        piece->unk_7a = 0x4000;
    }
    s_settings_unk_44 -= dt;
    return 0;
}

ARM int unkfunc_dqv_ov002_0212b3e8(int player)
{
    SlimeTouchPiece* piece = slimeTouchGetPiece(player, 12);
    int dist = (178 * FX32_ONE - piece->pos.x) >> FX32_SHIFT;
    SlimeTouchGame* game = slimeTouchGetGame(player);
    return dist / 10 * game->stage;
}

// the models and their animations loaded (the files not loaded yet)
ARM void slimeTouchLoadModels()
{
    int i;
    int j;
    for (i = 0; i < 9; i++) {
        for (j = 0; j < 4; j++) {
            if (g_slimeTouchAnimFiles[i][j].path != NULL && g_slimeTouchAnimFiles[i][j].anim == NULL) {
                g_slimeTouchAnimFiles[i][j].anim = func_0206e910(slimeTouchLoadFile(g_slimeTouchAnimFiles[i][j].path, NULL), 0);
            }
        }
    }
    unsigned int k;
    SlimeTouchModel* model = s_models;
    for (k = 0; k < 7; k++, model++) {
        if (s_models[k].path != NULL && s_models[k].mdl == NULL) {
            switch (k) {  // the game over and ase models: their file only
            case 1:
            case 2:
                slimeTouchLoadModel(s_models[k].path, &model->file, NULL);
                break;
            default:
                slimeTouchLoadModel(s_models[k].path, &model->file, &model->mdl);
                break;
            }
        }
    }
}

ARM void slimeTouchUnloadPieceModel(SlimeTouchPiece* piece)
{
    int i = unkfunc_dqv_ov002_0212dd3c(piece->object, 7);
    if (s_models[i].file != NULL) {
        func_0208294c(s_models[i].file);
    }
    s_models[i].mdl = NULL;
    piece->object = 0;
}

ARM void slimeTouchUnloadModels()
{
    for (unsigned int i = 0; i < 7; i++) {
        if (s_models[i].file != NULL) {
            func_0208294c(s_models[i].file);
            s_models[i].mdl = NULL;
        }
    }
}

// a piece's model and its animation set a (4 slots); 1: an animation was set
ARM int slimeTouchSetPieceModel(SlimeTouchPiece* piece, int object, int a)
{
    int result = 0;
    NNSFndAllocator* allocator = slimeTouchGetAllocator();
    if (allocator != NULL) {
        int i = unkfunc_dqv_ov002_0212dd3c(object, 7);
        NNSG3dResMdl* mdl = s_models[i].mdl;
        if (mdl == NULL) {
            void* file = s_models[i].file;
            if (file != NULL) {
                slimeTouchSetupResource(file);
                mdl = NNS_G3dGetMdlByIdx(func_0206e8c0(file), 0);
                s_models[i].mdl = mdl;
            }
        }
        if (mdl != NULL) {
            if (piece->renderObj == NULL) {
                piece->renderObj = func_0206e3d8(allocator);
            }
            func_0206a34c(piece->renderObj, mdl);
            SlimeTouchAnimFile* anims = &s_models[i].anims[a * 4];
            for (int j = 0; j < 4; j++) {
                if (piece->unk_04[j] != NULL) {
                    func_0206e418(allocator, (NNSG3dAnmObj*)piece->unk_04[j]);
                    piece->unk_04[j] = NULL;
                    piece->unk_14[j] = 0;
                }
                void* anim = anims[j].anim;
                if (anim != NULL) {
                    NNSG3dAnmObj* obj = func_0206e3f4(allocator, anim, mdl);
                    func_0206a2bc(obj, anim, mdl, NULL);
                    func_0206a4c0(piece->renderObj, obj);
                    piece->unk_04[j] = (int*)obj;
                    result = 1;
                }
            }
        }
    }
    return result;
}

// a piece takes an object: its model (7) or its sprite (8)
ARM int slimeTouchSetPieceObject(SlimeTouchPiece* piece, int object, int a)
{
    int result = 0;
    if (unkfunc_dqv_ov002_0212dd3c(object, 7) == 0) {
        if (unkfunc_dqv_ov002_0212dd3c(object, 8) != 0) {
            result = unkfunc_dqv_ov002_0212b8cc(piece, object, a);
        }
    } else {
        result = slimeTouchSetPieceModel(piece, object, a);
    }
    if (result != 0) {
        for (int i = 0; i < 4; i++) {
            piece->unk_14[i] = 0;
        }
        piece->unk_24 = -1;
        piece->unk_2c = a;
    }
    return result;
}

// the sprite sheets loaded (the stage's in s_texFiles[5])
ARM void slimeTouchLoadSheets()
{
    if (s_unk_01c == 0) {
        s_unk_01c = 1;
        slimeTouchLoadScreenSheets();
    }
    int fileNo = s_texFiles[5].fileNo;
    if (s_texFiles[5].handle != -1) {
        if (fileNo != 0) {
            slimeTouchFreeSheetGroup(fileNo);
        }
        s_texFiles[5].handle = -1;
    }
    s_texFiles[5].fileNo = unkfunc_dqv_ov002_021284a4();
    unsigned int i;
    SlimeTouchTexFile* file = s_texFiles;
    for (i = 0; i < 24; i++, file++) {
        int no = file->fileNo;
        if (file->handle == -1 && no != 0) {
            file->handle = slimeTouchLoadSheetGroup(no, file->unk_08);
        }
    }
}

// a 2D piece's sprite moved to the piece and drawn
ARM void slimeTouchDrawPieceSprite(SlimeTouchPiece* piece)
{
    SlimeTouchSprite* sprite = piece->sprite;
    if (sprite == NULL) {
        return;
    }
    int x = piece->pos.x >> FX32_SHIFT;
    s_unk_08c.x = x;
    int y = piece->pos.y >> FX32_SHIFT;
    s_unk_08c.y = y;
    int z = piece->pos.z >> FX32_SHIFT;
    s_unk_08c.z = z;
    sprite->x = x;
    piece->sprite->y = y;
    piece->sprite->z = z;
    piece->sprite->alpha = piece->unk_50;
    sprite = piece->sprite;
    int frame = piece->unk_40;
    if (sprite->anim != 0) {
        frame = piece->unk_14[0];
    }
    sprite->frame = frame >> FX32_SHIFT;
    // DQV calls it and drops the result (perhaps a print compiled out)
    slimeTouchGetPieceIndex(piece);
    piece->sprite->color = piece->unk_78;
    piece->sprite->angle = piece->unk_7a;
    slimeTouchDrawSpriteQuad(piece->sprite, -1);
}

ARM int unkfunc_dqv_ov002_0212b8cc(SlimeTouchPiece* piece, int object, int a)
{
    int result = 0;
    if (piece->sprite != NULL) {
        slimeTouchDeleteSprite(piece->sprite);
        piece->sprite = NULL;
    }
    int i = unkfunc_dqv_ov002_0212dd3c(object, 8);
    if (s_texFiles[i].handle != -1) {
        piece->sprite = slimeTouchNewSprite(s_texFiles[i].handle);
        if (piece->sprite != NULL) {
            switch (s_texFiles[i].fileNo) {
                case 0x65: case 0x66: case 0x67: case 0x68: case 0x69:
                case 0x6a: case 0x6b: case 0x6c: case 0x6d: case 0x6e:
                case 0x6f: case 0x70: case 0x71: case 0x72: case 0x73:
                case 0x74: case 0x75: case 0x76: case 0x77: case 0x78:
                    slimeTouchSetSpriteAnim(piece->sprite, a, 0);
                    break;
                default:
                    piece->sprite->unk_14 = 2;
                    piece->sprite->frame = 0;
                    break;
            }
            result = 1;
        }
    }
    return result;
}


// a size in tiles as a GX_TEXSIZE_S* / GX_TEXSIZE_T* value
static inline int SlimeTouch_TexSize(int tiles)
{
    switch (tiles) {
    case 1:
        return 0;
    case 2:
        return 1;
    case 4:
        return 2;
    case 8:
        return 3;
    case 16:
        return 4;
    case 32:
        return 5;
    }
    return 0;
}

// a texture's parameters from its character data
static inline void SlimeTouch_SetTexParam(SlimeTouchTexParam* param, const NNSG2dCharacterData* character)
{
    if (character->mapingType == 0) {
        param->sizeS = SlimeTouch_TexSize(character->W);
        param->sizeT = SlimeTouch_TexSize(character->H);
    } else {
        param->sizeS = character->W;
        param->sizeT = character->H;
    }
    param->format = character->pixelFmt;
    param->repeat = 0;
    param->pltt0 = 1;
    param->mapping = character->mapingType;
}

// a sprite sheet's character data and palette loaded into a free texture slot
ARM int slimeTouchLoadSheet(int charNo, int plttNo, int unk)
{
    unsigned int size;
    NNSG2dCharacterData* character;
    NNSG2dPaletteData* palette;
    char path[64];
    void* file;
    SlimeTouchTexture* tex = NULL;
    int index = -1;
    SlimeTouchTexture* found = NULL;
    int i;
    for (i = 0; i < 48; i++) {
        int fileNo = s_textures[i].fileNo;
        if (plttNo == fileNo) {
            return i;
        }
        if (charNo == fileNo) {
            found = &s_textures[i];
        }
        if (fileNo == 0) {
            index = i;
            s_textures[i].fileNo = charNo;
            tex = &s_textures[i];
            break;
        }
    }
    if (found == NULL) {
        sprintf(path, s_str_sprite_N_NCBR, charNo);
        file = slimeTouchLoadFile(path, &size);
        if (file != NULL) {
            slimeTouchGetCharacterData(file, (void**)&character);
            SlimeTouch_SetTexParam(&tex->param, character);
            tex->width = 8 << tex->param.sizeS;
            tex->height = 8 << tex->param.sizeT;
            tex->texKey = slimeTouchAllocTexVram(character->szByte);
            tex->texData = NULL;
            slimeTouchLoadTexVram(tex->texKey, character->pRawData, 0);
            slimeTouchFree(file);
        }
    } else {
        *tex = *found;
    }
    sprintf(path, s_str_sprite_N_NCLR, plttNo);
    file = slimeTouchLoadFile(path, &size);
    if (file != NULL) {
        slimeTouchGetPaletteData(file, (void**)&palette);
        tex->plttKey = slimeTouchAllocPlttVram(palette->szByte);
        tex->texData = NULL;
        slimeTouchLoadPlttVram(tex->plttKey, palette->pRawData, 0);
        slimeTouchFree(file);
    }
    return index;
}

// sheets 5-72 come in fours
ARM int slimeTouchLoadSheetGroup(int fileNo, int unk)
{
    int index = slimeTouchLoadSheet(fileNo, fileNo, unk);
    if (fileNo >= 5 && fileNo < 73) {
        slimeTouchLoadSheet(fileNo + 1, fileNo + 1, unk);
        slimeTouchLoadSheet(fileNo + 2, fileNo + 2, unk);
        slimeTouchLoadSheet(fileNo + 3, fileNo + 3, unk);
    }
    return index;
}

// the texture slots of a file freed (-1: every one)
ARM void slimeTouchFreeSheet(int fileNo)
{
    int i;
    SlimeTouchTexture* tex = s_textures;
    for (i = 0; i < 48; i++, tex++) {
        if (tex->fileNo != 0 && (tex->fileNo == fileNo || fileNo == -1)) {
            if (tex->texData != NULL) {
                slimeTouchFree(tex->texData);
            } else {
                func_02072d44(tex->texKey);
            }
            if (tex->plttData != NULL) {
                slimeTouchFree(tex->plttData);
            } else {
                func_020730c8(tex->plttKey);
            }
            tex->fileNo = 0;
        }
    }
}

ARM void slimeTouchFreeSheetGroup(int index)
{
    slimeTouchFreeSheet(index);
    if (index >= 5 && index < 0x49) {
        slimeTouchFreeSheet(index + 1);
        slimeTouchFreeSheet(index + 2);
        slimeTouchFreeSheet(index + 3);
    }
}

ARM void slimeTouchInitSprite(SlimeTouchSprite* sprite)
{
    sprite->x = 0;
    sprite->y = 0;
    sprite->z = 1;
    sprite->alpha = 31;
    sprite->unk_14 = 0;
    sprite->frame = 0;
    sprite->color = 0x7fff;
    sprite->angle = 0;
    sprite->scale = FX32_ONE;
    sprite->unk_24 = FX32_ONE;
    sprite->anim = 0;
    sprite->frameCount = 0;
}

ARM SlimeTouchSprite* slimeTouchNewSprite(int texture)
{
    SlimeTouchSprite* sprite = (SlimeTouchSprite*)slimeTouchAlloc(sizeof(SlimeTouchSprite));
    slimeTouchInitSprite(sprite);
    sprite->texture = texture;
    return sprite;
}

ARM void slimeTouchDeleteSprite(void* p)
{
    slimeTouchFree(p);
}

ARM void slimeTouchSetSpriteAnim(SlimeTouchSprite* sprite, int anim, int frame)
{
    sprite->anim = anim;
    sprite->frame = frame;
    sprite->frameCount = slimeTouchGetAnimFrameCount(anim);
}

// the 2D projection's material, set up for the quads
ARM void slimeTouchSet2DMaterial()
{
    G3_MaterialColorDiffAmb(0x7fff, 0, TRUE);
    G3_MaterialColorSpecEmi(0, 0, FALSE);
    G3_PolygonAttr(0, 0, 0xc0, 0, 31, 0);
    slimeTouchSetEffectOrtho();
    unkfunc_02068ec8(10);
    G3_PushMtx();
    G3_Identity();
}

ARM void unkfunc_dqv_ov002_0212bed4()
{
    G3_PopMtx(1);
}

// a texture slot made the current texture (its data sent to VRAM first if
// kept in main memory)
ARM void slimeTouchBindTexture(int index)
{
    SlimeTouchTexture* tex = &s_textures[index];
    unsigned int texAddr = (tex->texKey & 0xffff) << 3;
    unsigned int plttAddr = (tex->plttKey & 0xffff) << 3;
    if (tex->texData != NULL) {
        texAddr = slimeTouchCacheTexVram(tex->texData, ((tex->texKey & 0x7fff0000) >> 16) << 4, 1) & 0xffff;
        texAddr <<= 3;
    }
    if (tex->plttData != NULL) {
        plttAddr = slimeTouchCachePlttVram(tex->plttData, ((tex->plttKey & 0xffff0000) >> 16) << 3, 1) & 0xffff;
        plttAddr <<= 3;
    }
    G3_TexImageParam((GXTexFmt)tex->param.format, GX_TEXGEN_TEXCOORD, (GXTexSizeS)tex->param.sizeS, (GXTexSizeT)tex->param.sizeT, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE, (GXTexPlttColor0)tex->param.pltt0, texAddr);
    REG_GFX_FIFO_TEXTURE_PALETTE = plttAddr >> (4 - (tex->param.format == 2));
}

// a quad drawn in two halves, the top moved up by split and the bottom down
ARM void slimeTouchDrawSplitQuad(int x, int y, int z, int w, int h, int u0, int v0, int u1, int v1, int split)
{
    int half = h / 2;
    int vMid = v0 + (v1 - v0) / 2;
    func_02068f00(x, (short)(y - split), z, w, half, u0, v0, u1, vMid);
    G3_Identity();
    func_02068f00(x, (short)(split + (y + half)), z, w, half, u0, vMid, u1, v1);
}

// a sprite's cell drawn (split >= 0: in two halves that far apart)
ARM void slimeTouchDrawSpriteCell(SlimeTouchSprite* sprite, int split)
{
    slimeTouchSet2DMaterial();
    slimeTouchBindTexture(sprite->texture);
    int w = s_cellWidths[sprite->unk_14];
    int h = s_cellHeights[sprite->unk_14];
    int sh = h * sprite->unk_24;
    int u = w * sprite->frame;
    int sw = w * sprite->scale;
    G3_MaterialColorDiffAmb(sprite->color, 0, TRUE);
    G3_PolygonAttr(0, 0, 0xc0, 0, sprite->alpha, 0);
    sh >>= FX32_SHIFT;
    sw >>= FX32_SHIFT;
    if (split < 0) {
        func_02068f00((short)sprite->x, (short)(sprite->y + h / 2 - sh / 2), sprite->z, sw, sh, u, 0, u + w, h);
    } else {
        slimeTouchDrawSplitQuad((short)sprite->x, (short)sprite->y, sprite->z, sw, sh, u, 0, u + w, h, split);
    }
    unkfunc_dqv_ov002_0212bed4();
}

// a turning sprite: a 24x32 cell of a 0, 1, 2, 1 cycle, turned by its angle
ARM void slimeTouchDrawTurningSprite(SlimeTouchSprite* sprite)
{
    slimeTouchSet2DMaterial();
    slimeTouchBindTexture(sprite->texture + sprite->unk_14);
    int cell = sprite->frame / 8 % 4;
    if (cell == 3) {
        cell = 1;
    }
    int half = s_unk_004;
    G3_Translate((sprite->x + half) << FX32_SHIFT, (sprite->y + half) << FX32_SHIFT, 0);
    cell *= 24;
    G3_RotZ(FX_SinIdx(sprite->angle), FX_CosIdx(sprite->angle));
    func_02068f00((short)-half, (short)-half, sprite->z, 24, 32, cell, 0, cell + 24, 32);
    unkfunc_dqv_ov002_0212bed4();
}

// draws a sprite on the 2D projection (SlimeRace's draws it in 3D)
ARM void slimeTouchDrawSprite2D(SlimeTouchSprite* sprite)
{
    SlimeTouchAnim* anim = slimeTouchGetAnim(sprite->anim);
    slimeTouchSetEffectOrtho();
    slimeTouchBindTexture(sprite->texture);
    slimeTouchDrawAnimFrame2D(anim, sprite->frame, sprite->x, sprite->y, sprite->z, sprite->scale);
}

// a part (u0, v0)-(u1, v1) of a sprite's texture, drawn at its place
ARM void slimeTouchDrawSpritePart(SlimeTouchSprite* sprite, int u0, int v0, int u1, int v1)
{
    slimeTouchSet2DMaterial();
    slimeTouchBindTexture(sprite->texture);
    func_02068f00((short)sprite->x, (short)sprite->y, sprite->z, u1 - u0, v1 - v0, u0, v0, u1, v1);
    unkfunc_dqv_ov002_0212bed4();
}

// the screen's own sprite sheets loaded
ARM void slimeTouchLoadScreenSheets()
{
    s_unk_0e4[0] = slimeTouchLoadSheetGroup(0x3e6, 1);
    s_unk_0e4[1] = slimeTouchLoadSheetGroup(0x3e7, 0);
    s_unk_0e4[2] = slimeTouchLoadSheetGroup(0x3e5, 0);
    s_unk_0e4[3] = slimeTouchLoadSheetGroup(0x3e4, 0);
    s_unk_0e4[4] = slimeTouchLoadSheetGroup(0x3e3, 0);
    s_unk_0e4[5] = slimeTouchLoadSheetGroup(0xd3, 0);
    s_unk_0e4[6] = slimeTouchLoadSheetGroup(0xd4, 0);
    s_unk_0e4[7] = slimeTouchLoadSheetGroup(0xd5, 0);
    s_unk_0e4[8] = slimeTouchLoadSheetGroup(0xcc, 0);
}

// a sprite drawn: animated ones by their animation, sheets 5-72 turning, the rest as
// one quad (split >= 0: in two halves that far apart)
ARM void slimeTouchDrawSpriteQuad(SlimeTouchSprite* sprite, int split)
{
    SlimeTouchTexture* tex = &s_textures[sprite->texture];
    if (sprite->anim != 0) {
        slimeTouchDrawSprite2D(sprite);
        return;
    }
    if (tex->fileNo >= 5 && tex->fileNo < 73) {
        slimeTouchDrawTurningSprite(sprite);
        return;
    }
    slimeTouchSet2DMaterial();
    slimeTouchBindTexture(sprite->texture);
    int w = tex->width;
    int h = tex->height;
    G3_MaterialColorDiffAmb(sprite->color, 0, TRUE);
    G3_PolygonAttr(0, 0, 0xc0, 0, sprite->alpha, 0);
    int ox = s_settings_unk_06;
    int oy = ox;
    if (tex->fileNo == 2) {
        ox = s_settings_unk_02;
        oy = ox;
    } else if (tex->fileNo == 100) {
        ox = 0;
        oy = ox;
    }
    G3_Translate((sprite->x + ox) << FX32_SHIFT, (sprite->y + oy) << FX32_SHIFT, 0);
    fx32 sin = FX_SinIdx(sprite->angle);
    fx32 cos = FX_CosIdx(sprite->angle);
    if (tex->fileNo == 2) {
        G3_RotZ(sin, cos);
    } else if (tex->fileNo == 100) {
        ox = s_settings_unk_00;
    } else {
        G3_RotX(sin, cos);
    }
    G3_Translate(-((sprite->x + ox) << FX32_SHIFT), -((sprite->y + oy) << FX32_SHIFT), 0);
    if (sprite->texture == s_unk_0e4[6]) {
        h = 0x26;
    }
    if (split < 0) {
        int sh = (h * sprite->unk_24) >> FX32_SHIFT;
        func_02068f00((short)sprite->x, (short)(sprite->y + h / 2 - sh / 2), sprite->z, w, sh, 0, 0, w, h);
    } else {
        slimeTouchDrawSplitQuad((short)sprite->x, (short)sprite->y, sprite->z, w, h, 0, 0, w, h, split);
    }
    unkfunc_dqv_ov002_0212bed4();
}

// a number drawn right to left from x, a minus sign after a negative one
ARM void slimeTouchDrawNumberRight(int x, int y, int n, int alpha)
{
    SlimeTouchSprite sprite;
    BOOL negative;
    sprite.x = x;
    sprite.y = y;
    sprite.z = 30;
    sprite.unk_14 = 2;
    sprite.texture = s_unk_0e4[n < 0 ? 3 : 2];
    sprite.alpha = alpha;
    sprite.color = 0x7fff;
    sprite.scale = FX32_ONE;
    sprite.unk_24 = FX32_ONE;
    negative = FALSE;
    if (n < 0) {
        n = -n;
        negative = TRUE;
    }
    do {
        sprite.frame = n % 10;
        n /= 10;
        slimeTouchDrawSpriteCell(&sprite, -1);
        sprite.x -= 8;
    } while (n != 0);
    if (negative) {
        sprite.frame = 10;
        slimeTouchDrawSpriteCell(&sprite, -1);
    }
}

// a number (0-99) drawn with the digits of the first sheet
ARM void slimeTouchDrawNumber2(int n)
{
    SlimeTouchSprite sprite;
    sprite.x = 0x70;
    sprite.y = 0x54;
    sprite.z = 1;
    sprite.unk_14 = 1;
    sprite.texture = s_unk_0e4[0];
    sprite.alpha = 31;
    sprite.color = 0x233f;
    sprite.scale = FX32_ONE;
    sprite.unk_24 = FX32_ONE;
    if (n < 10) {
        sprite.x = 0x75;
    } else {
        sprite.frame = n / 10;
        sprite.x = 0x6b;
        slimeTouchDrawSpriteCell(&sprite, -1);
        sprite.x = 0x7c;
    }
    sprite.frame = n % 10;
    slimeTouchDrawSpriteCell(&sprite, -1);
}

// a number drawn digit by digit from the right (kind 0: the score, 1-2: a counter, else at (x, y) in color); a minus sign after
extern "C" ARM void slimeTouchDrawNumber(int n, int kind, int x, int y, u16 color)
{
    SlimeTouchSprite sprite;
    int negative = n < 0;
    sprite.y = 0x77;
    sprite.z = 30;
    sprite.unk_14 = 0;
    sprite.texture = s_unk_0e4[1];
    sprite.alpha = 31;
    sprite.scale = FX32_ONE;
    sprite.unk_24 = FX32_ONE;
    int step = 8;
    if (kind == 0) {
        sprite.x = 0xc0;
        if (n >= 0) {
            sprite.color = 0x7fe0;
        } else {
            n *= -1;
            sprite.color = 0x1f;
        }
        step = 12;
    } else if (kind == 1 || kind == 2) {
        sprite.color = 0x7fff;
        if (n < 0) {
            n *= -1;
            sprite.color = 0x1f;
        }
        sprite.unk_14 = 3;
        sprite.texture = s_unk_0e4[4];
        sprite.x = s_settings_unk_6c;
        sprite.y = s_settings_unk_74;
        if (kind == 2) {
            sprite.y = s_settings_unk_80;
        }
        step = 20;
    } else {
        sprite.scale = FX32_ONE;
        sprite.unk_24 = FX32_ONE;
        sprite.color = color;
        sprite.x = x;
        sprite.y = y;
    }
    do {
        sprite.frame = n % 10;
        n /= 10;
        slimeTouchDrawSpriteCell(&sprite, -1);
        sprite.x -= step * sprite.scale >> FX32_SHIFT;
    } while (n != 0);
    if (negative) {
        sprite.frame = 10;
        slimeTouchDrawSpriteCell(&sprite, -1);
    }
}

// a number drawn at (x, y): its frame, then 1000 or more as a sign, else one or two digits
ARM void slimeTouchDrawStageMark(int x, int y, int z, int d, int alpha, int unk, int scale)
{
    if (d != 0) {
        return;
    }
    SlimeTouchSprite sprite;
    slimeTouchInitSprite(&sprite);
    sprite.z = 30;
    sprite.x = x;
    sprite.y = y;
    sprite.texture = s_unk_0e4[6];
    sprite.alpha = alpha;
    sprite.unk_24 = scale;
    slimeTouchDrawSpriteQuad(&sprite, unk);
    sprite.x += 0x52;
    if (z >= 1000) {
        sprite.texture = s_unk_0e4[8];
        sprite.unk_14 = 5;
        sprite.x += 2;
        sprite.y += 2;
        sprite.scale = FX32_ONE;
        slimeTouchDrawSpriteCell(&sprite, unk);
        sprite.x += 0x20;
        sprite.y -= 2;
    } else {
        sprite.texture = s_unk_0e4[5];
        sprite.unk_14 = 4;
        if (z >= 10) {
            sprite.frame = z / 10;
            slimeTouchDrawSpriteCell(&sprite, unk);
            sprite.x += 0x19;
        }
        sprite.frame = z % 10;
        slimeTouchDrawSpriteCell(&sprite, unk);
        sprite.x += 0x1a;
    }
    if (d == 0) {
        return;
    }
    sprite.texture = s_unk_0e4[7];
    slimeTouchDrawSpriteQuad(&sprite, -1);
}

// every texture slot freed (SlimeRace's 0x02128cc0)
ARM void slimeTouchFreeAllTextures()
{
    int i;
    SlimeTouchTexture* tex = s_textures;
    for (i = 0; i < 48; i++, tex++) {
        if (tex->texData != NULL) {
            slimeTouchFree(tex->texData);
        } else if (tex->texKey != 0) {
            func_02072d44(tex->texKey);
        }
        if (tex->plttData != NULL) {
            slimeTouchFree(tex->plttData);
        } else if (tex->plttKey != 0) {
            func_020730c8(tex->plttKey);
        }
        memset(tex, 0, sizeof(SlimeTouchTexture));
    }
}

void* slimeTouchParseAnimFile(void* file);

// 0x0212CB9C: the effects cleared, the effects' animations loaded (each
// with its sprite sheet, 0: none). The clear is in place, as slimeTouchStart's
// (SlimeTouchEntry.cpp): `__builtin__clear`, its source form not known.
extern "C" ARM void func_ov002_0212cb9c()
{
    unsigned int i;
#ifdef DQ5_PC
    memset(s_effects, 0, sizeof(s_effects));
#else
    __builtin__clear(s_effects, sizeof(s_effects));
#endif
    for (i = 0; i < 28; i++) {
        s_anims[i] = (SlimeTouchAnim*)slimeTouchParseAnimFile(slimeTouchLoadFile(s_effectFiles[i].path, NULL));
        if (s_effectFiles[i].id != 0) {
            s_anims[i]->texture = slimeTouchLoadSheetGroup(s_effectFiles[i].id, 1);
        } else {
            s_anims[i]->texture = 0;
        }
    }
}

ARM SlimeTouchAnim* slimeTouchGetAnim(int anim)
{
    return s_anims[anim];
}

ARM short slimeTouchGetAnimFrameCount(int anim)
{
    return s_anims[anim]->frameCount;
}

// draws frame of an animation on the 2D projection
ARM void slimeTouchDrawAnim2D(int anim, int frame, int x, int y, int z, fx32 scale)
{
    slimeTouchSetEffectOrtho();
    slimeTouchBindTexture(s_anims[anim]->texture);
    slimeTouchDrawAnimFrame2D(s_anims[anim], frame, x, y, z, scale);
}

// draws frame of an animation in the 3D view
ARM void slimeTouchDrawAnim3D(int anim, int frame, int x, int y, int z, fx32 scale)
{
    slimeTouchBindTexture(s_anims[anim]->texture);
    slimeTouchDrawAnimFrame3D(s_anims[anim], frame, x, y, z, scale);
}

// starts an effect in a free slot (2D, at depth 100); returns the slot, or -1
ARM int slimeTouchStartEffect(int anim, int x, int y, int scale, int flags)
{
    unsigned int i;
    int index = -1;
    SlimeTouchEffect* effect = s_effects;
    for (i = 0; i < 32; i++, effect++) {
        if (effect->flags == 0) {
            index = i;
            break;
        }
    }
    if (index != -1) {
        effect = &s_effects[index];
        effect->flags |= (signed char)flags | 2;
        effect->anim = anim;
        effect->x = x;
        effect->y = y;
        effect->z = 100;
        effect->scale = scale;
        effect->frame = 0;
    }
    return index;
}

// draws and steps the effects of a layer (0 or 1); returns how many ran
// (SlimeRace's slimeRaceDrawEffects)
ARM int slimeTouchDrawEffects(int layer)
{
    unsigned int i;
    int count = 0;
    int flags;
    int mask = layer ? 0x20 : 0x10;
    SlimeTouchEffect* effect = s_effects;
    for (i = 0; i < 32; i++, effect++) {
        flags = effect->flags;
        if (!(flags & mask)) {
            continue;
        }
        if (!(flags & 8)) {
            if (flags & 0x80) {
                slimeTouchDrawAnim3D(effect->anim, effect->frame, effect->x, effect->y, effect->z, effect->scale);
            } else {
                slimeTouchDrawAnim2D(effect->anim, effect->frame, effect->x, effect->y, effect->z, effect->scale);
            }
        }
        if (!(flags & 4)) {
            effect->frame++;
        }
        if (effect->frame == s_anims[effect->anim]->frameCount) {
            if (flags & 1) {
                effect->frame = 0;
            } else if (flags & 0x40) {
                effect->frame = s_anims[effect->anim]->frameCount;
            } else {
                effect->flags = 0;
            }
        }
        count++;
    }
    return count;
}

// whether an effect slot still plays an animation
ARM int slimeTouchIsEffectPlaying(int effect, int anim)
{
    SlimeTouchEffect* e = &s_effects[effect];
    int result = 0;
    if (e->anim != (signed char)anim) {
        return result;
    }
    if (e->flags != 0) {
        result = 1;
    }
    return result;
}

// one part's quad (the four corners picked first, then shifted to fx16 texels,
// as in SlimeRace's slimeRaceDrawPartQuad)
extern "C" ARM void slimeTouchDrawPartQuad(const SlimeTouchPart* part, const SlimeTouchCell* cell, int polygonID)
{
    fx16 u0;
    fx16 u1;
    fx16 v0;
    fx16 v1;
    G3_PolygonAttr(0, 0, 0xc0, polygonID, part->alpha, 0);
    u0 = part->flipH ? cell->u1 : cell->u0;
    u1 = part->flipH ? cell->u0 : cell->u1;
    v0 = part->flipV ? cell->v1 : cell->v0;
    v1 = part->flipV ? cell->v0 : cell->v1;
    u0 <<= 4;
    u1 <<= 4;
    v0 <<= 4;
    v1 <<= 4;
    G3_Begin(1);
    REG_GFX_FIFO_VERTEX_TEXCOORD = (unsigned short)u0 | ((unsigned short)v0 << 16);
    G3_Vtx(-0x800, -0x800, 0);
    REG_GFX_FIFO_VERTEX_TEXCOORD = (unsigned short)u0 | ((unsigned short)v1 << 16);
    G3_Vtx(-0x800, 0x800, 0);
    REG_GFX_FIFO_VERTEX_TEXCOORD = (unsigned short)u1 | ((unsigned short)v1 << 16);
    G3_Vtx(0x800, 0x800, 0);
    REG_GFX_FIFO_VERTEX_TEXCOORD = (unsigned short)u1 | ((unsigned short)v0 << 16);
    G3_Vtx(0x800, -0x800, 0);
    G3_End();
}

ARM void slimeTouchDrawAnimFrame2D(const SlimeTouchAnim* anim, int frame, int x, int y, int z, fx32 scale)
{
    const SlimeTouchFrame* f;
    const SlimeTouchPart* part;
    int i;
    if (frame < 0) {
        frame = 0;
    } else if (frame >= anim->frameCount) {
        frame = anim->frameCount - 1;
    }
    f = &anim->frames[frame];
    part = &anim->parts[f->first];
    G3_PushMtx();
    G3_Color(0x7fff);
    for (i = 0; i < f->count; i++, part++) {
        const SlimeTouchCell* cell = &anim->cells[part->cell];
        G3_Identity();
        G3_Translate(x << 12, y << 12, (i + 1) << 12);
        G3_Scale(scale, scale, FX32_ONE);
        G3_Translate(part->x << 8, part->y << 8, z << 12);
        if (part->rot != 0) {
            u16 idx = FX_RAD_TO_IDX(part->rot);
            G3_RotZ(FX_SinIdx(idx), FX_CosIdx(idx));
        }
        G3_Scale(part->sx * (cell->u1 - cell->u0), part->sy * (cell->v1 - cell->v0), FX32_ONE);
        slimeTouchDrawPartQuad(part, cell, i & 0x3f);
    }
    G3_PopMtx(1);
}

ARM void slimeTouchDrawAnimFrame3D(const SlimeTouchAnim* anim, int frame, int x, int y, int z, fx32 scale)
{
    VecFx32 pos;
    MtxFx44 proj;
    fx32 px;
    fx32 py;
    fx32 pz;
    const SlimeTouchFrame* f;
    const SlimeTouchPart* part;
    int i;
    if (frame < 0) {
        frame = 0;
    } else if (frame >= anim->frameCount) {
        frame = anim->frameCount - 1;
    }
    f = &anim->frames[frame];
    part = &anim->parts[f->first];
    pos.x = x;
    pos.y = y;
    pos.z = z;
    slimeTouchWorldToScreen(&pos, &px, &py, &pz);
    MTX_OrthoW(0, 192 * FX32_ONE, 0, 256 * FX32_ONE, 0, 0x1100, FX32_ONE, &proj);
    G3_MtxMode(0);
    G3_LoadMtx44(&proj);
    G3_MtxMode(1);
    G3_PushMtx();
    G3_Color(0x7fff);
    for (i = 0; i < f->count; i++, part++) {
        const SlimeTouchCell* cell = &anim->cells[part->cell];
        G3_Identity();
        G3_Translate(px, py, pz + i);
        G3_Scale(scale, scale, FX32_ONE);
        G3_Translate(part->x << 8, part->y << 8, 0);
        if (part->rot != 0) {
            u16 idx = FX_RAD_TO_IDX(part->rot);
            G3_RotZ(FX_SinIdx(idx), FX_CosIdx(idx));
        }
        G3_Scale(part->sx * (cell->u1 - cell->u0), part->sy * (cell->v1 - cell->v0), FX32_ONE);
        slimeTouchDrawPartQuad(part, cell, i & 0x3f);
    }
    G3_PopMtx(1);
}

// a bssa file's animation: its chunks' places (SlimeRace's 0x0212952c)
ARM void* slimeTouchParseAnimFile(void* file)
{
    SlimeTouchChunk* chunk = (SlimeTouchChunk*)file;
    SlimeTouchAnim* anim = NULL;
    while (chunk->tag != 0) {
        switch (chunk->tag) {
        case SLIME_TAG('S', 'H', 'D', '0'):
            anim = (SlimeTouchAnim*)(chunk + 1);
            break;
        case SLIME_TAG('S', 'F', 'R', '0'):
            anim->frames = (SlimeTouchFrame*)(chunk + 1);
            break;
        case SLIME_TAG('S', 'P', 'T', '0'):
            anim->cells = (SlimeTouchCell*)(chunk + 1);
            break;
        case SLIME_TAG('S', 'P', 'R', '0'):
            anim->parts = (SlimeTouchPart*)(chunk + 1);
            break;
        }
        chunk = (SlimeTouchChunk*)((char*)chunk + chunk->size) + 1;
    }
    return anim;
}

// the VRAM caches emptied without giving anything back
ARM void slimeTouchResetVramCache()
{
    s_texCacheCount = 0;
    s_plttCacheCount = 0;
}

// the VRAM taken this frame given back (SlimeRace's 0x021295e0)
ARM void slimeTouchFreeVramCache()
{
    int i;
    for (i = 0; i < s_texCacheCount; i++) {
        slimeTouchFreeTexVram(s_texCache[i].key);
    }
    s_texCacheCount = 0;
    for (i = 0; i < s_plttCacheCount; i++) {
        slimeTouchFreePlttVram(s_plttCache[i].key);
    }
    s_plttCacheCount = 0;
}

// sends a texture to VRAM: now, or queued (queue != 0)
ARM int slimeTouchLoadTexVram(unsigned int texKey, const void* data, int queue)
{
    unsigned int addr = (texKey & 0xffff) << 3;
    unsigned int size = ((texKey & 0x7fff0000) >> 16) << 4;
    if (queue) {
        return func_02072884(0, addr, (void*)data, size);
    }
    DC_PurgeRange(data, size);
    GX_BeginLoadTex();
    GX_LoadTex(data, addr, size);
    GX_EndLoadTex();
    return 1;
}

ARM int slimeTouchLoadPlttVram(unsigned int plttKey, const void* data, int queue)
{
    unsigned int addr = (plttKey & 0xffff) << 3;
    unsigned int size = ((plttKey & 0xffff0000) >> 16) << 3;
    if (queue) {
        return func_02072884(1, addr, (void*)data, size);
    }
    DC_PurgeRange(data, size);
    GX_BeginLoadTexPltt();
    GX_LoadTexPltt(data, addr, size);
    GX_EndLoadTexPltt();
    return 1;
}

ARM unsigned int slimeTouchAllocTexVram(unsigned int size)
{
    return func_02072cb4(size, 0, 1);
}

ARM void slimeTouchFreeTexVram(unsigned int texKey)
{
    func_02072d44(texKey);
}

ARM unsigned int slimeTouchAllocPlttVram(unsigned int size)
{
    return func_02072ffc(size, 0, 1);
}

ARM void slimeTouchFreePlttVram(unsigned int plttKey)
{
    func_020730c8(plttKey);
}

// VRAM for a texture kept in main memory (taken once per frame)
ARM unsigned int slimeTouchCacheTexVram(void* data, unsigned int size, int load)
{
    unsigned int key;
    int i;
    for (i = 0; i < s_texCacheCount; i++) {
        if (s_texCache[i].data == data) {
            return s_texCache[i].key;
        }
    }
    key = func_02072cb4(size, 0, 1);
    s_texCache[s_texCacheCount].data = data;
    s_texCache[s_texCacheCount].key = key;
    s_texCacheCount++;
    if (load) {
        slimeTouchLoadTexVram(key, data, 1);
    }
    return key;
}

ARM unsigned int slimeTouchCachePlttVram(void* data, unsigned int size, int load)
{
    unsigned int key;
    int i;
    for (i = 0; i < s_plttCacheCount; i++) {
        if (s_plttCache[i].data == data) {
            return s_plttCache[i].key;
        }
    }
    key = func_02072ffc(size, 0, 1);
    s_plttCache[s_plttCacheCount].data = data;
    s_plttCache[s_plttCacheCount].key = key;
    s_plttCacheCount++;
    if (load) {
        slimeTouchLoadPlttVram(key, data, 1);
    }
    return key;
}

// a texture file's palettes queued for VRAM (NNS_G3dPlttLoad, queued)
ARM void slimeTouchQueuePlttLoad(NNSG3dResTex* tex, BOOL execBeginEnd)
{
    func_02072884(1, (tex->plttInfo.vramKey & 0xffff) << 3, (unsigned char*)tex + tex->plttInfo.ofsPlttData, tex->plttInfo.sizePltt << 3);
    tex->plttInfo.flag |= 1;
}

// and its textures (NNS_G3dTexLoad, queued)
ARM void slimeTouchQueueTexLoad(NNSG3dResTex* tex, BOOL execBeginEnd)
{
    unsigned int size = tex->texInfo.sizeTex << 3;
    if (size != 0) {
        func_02072884(0, (tex->texInfo.vramKey & 0xffff) << 3, (unsigned char*)tex + tex->texInfo.ofsTex, size);
        tex->texInfo.flag |= 1;
    }
    size = tex->tex4x4Info.sizeTex << 3;
    if (size != 0) {
        unsigned char* data = (unsigned char*)tex + tex->tex4x4Info.ofsTex;
        unsigned char* plttIdx = (unsigned char*)tex + tex->tex4x4Info.ofsTexPlttIdx;
        unsigned int addr = (tex->tex4x4Info.vramKey & 0xffff) << 3;
        func_02072884(0, addr, data, size);
        func_02072884(0, ((addr & 0x1ffff) >> 1) + 0x20000 + ((addr & 0x40000) >> 2), plttIdx, size >> 1);
        tex->tex4x4Info.flag |= 1;
    }
}

#define G3D_SIGNATURE(a, b, c, d) ((a) | ((b) << 8) | ((c) << 16) | ((d) << 24))

// a resource's textures and palettes given VRAM and queued to load (NNS_G3dResDefaultSetup)
ARM int slimeTouchSetupResource(void* res)
{
    switch (*(unsigned int*)res) {
    case G3D_SIGNATURE('B', 'M', 'D', '0'):
    case G3D_SIGNATURE('B', 'T', 'X', '0'): {
        NNSG3dResTex* tex;
        BOOL statusTex = TRUE;
        unsigned int szTex;
        unsigned int szTex4x4;
        unsigned int szPltt;
        BOOL statusTex4x4 = TRUE;
        BOOL statusPltt = TRUE;
        tex = func_0206e8d0(res);
        if (tex != NULL) {
            szTex = func_0206a600(tex);
            szTex4x4 = func_0206a60c(tex);
            szPltt = func_0206a71c(tex);
            unsigned int keyTex;
            unsigned int keyTex4x4;
            unsigned int keyPltt;
            if (szTex != 0) {
                keyTex = (*data_020c403c)(szTex, FALSE, 0);
                if (keyTex == 0) {
                    statusTex = FALSE;
                }
            } else {
                keyTex = 0;
            }
            if (szTex4x4 != 0) {
                keyTex4x4 = (*data_020c403c)(szTex4x4, TRUE, 0);
                if (keyTex4x4 == 0) {
                    statusTex4x4 = FALSE;
                }
            } else {
                keyTex4x4 = 0;
            }
            if (szPltt != 0) {
                keyPltt = (*data_020c4044)(szPltt, tex->tex4x4Info.flag & 0x8000, 0);
                if (keyPltt == 0) {
                    statusPltt = FALSE;
                }
            } else {
                keyPltt = 0;
            }
            if (!statusTex || !statusTex4x4 || !statusPltt) {
                (*data_020c4048)(keyPltt);
                (*data_020c4040)(keyTex4x4);
                (*data_020c4040)(keyTex);
                return FALSE;
            }
            func_0206a618(tex, keyTex, keyTex4x4);
            func_0206a728(tex, keyPltt);
            slimeTouchQueueTexLoad(tex, TRUE);
            slimeTouchQueuePlttLoad(tex, TRUE);
        }
        if (*(unsigned int*)res == G3D_SIGNATURE('B', 'M', 'D', '0')) {
            NNSG3dResMdlSet* mdlSet = func_0206e8c0(res);
            if (tex != NULL) {
                func_0206abb4(mdlSet, tex);
            }
        }
        return TRUE;
    }
    case G3D_SIGNATURE('B', 'C', 'A', '0'):
    case G3D_SIGNATURE('B', 'V', 'A', '0'):
    case G3D_SIGNATURE('B', 'M', 'A', '0'):
    case G3D_SIGNATURE('B', 'T', 'P', '0'):
    case G3D_SIGNATURE('B', 'T', 'A', '0'):
        return TRUE;
    default:
        return FALSE;
    }
}

// a 2D projection over the screen for the effects (256x192, depth +-1024)
ARM void slimeTouchSetEffectOrtho()
{
    G3i_OrthoW_(0, 192 * FX32_ONE, 0, 256 * FX32_ONE, -1024 * FX32_ONE, 1024 * FX32_ONE, FX32_ONE, TRUE, NULL);
    G3_StoreMtx(0);
    G3_MtxMode(1);
}

// a point in the world to the screen (pixels, fx32; -1 off the screen)
extern "C" ARM int slimeTouchWorldToScreen(const VecFx32* pos, fx32* outX, fx32* outY, fx32* outZ)
{
    VecFx32 vec;
    const MtxFx44* m = &data_0210cf28.projMtx;
    fx32 w;
    fx32 x;
    fx32 y;
    fx32 z;
    s64 inv;
    int result;
    int x1;
    int y1;
    int x2;
    int y2;
    int width;
    int height;
    func_020626a0(pos, &data_0210cf28.cameraMtx, &vec);
    w = (fx32)(((fx64)vec.x * m->m[0][3] + (fx64)vec.y * m->m[1][3] + (fx64)vec.z * m->m[2][3]) >> FX32_SHIFT);
    w += m->m[3][3];
    FX_InvAsync(w);
    x = (fx32)(((fx64)vec.x * m->m[0][0] + (fx64)vec.y * m->m[1][0] + (fx64)vec.z * m->m[2][0]) >> FX32_SHIFT);
    x += m->m[3][0];
    y = (fx32)(((fx64)vec.x * m->m[0][1] + (fx64)vec.y * m->m[1][1] + (fx64)vec.z * m->m[2][1]) >> FX32_SHIFT);
    y += m->m[3][1];
    z = (fx32)(((fx64)vec.x * m->m[0][2] + (fx64)vec.y * m->m[1][2] + (fx64)vec.z * m->m[2][2]) >> FX32_SHIFT);
    z += m->m[3][2];
    inv = FX_GetDivResultFx64c();
    x = (Mul32x64c(x, inv) + FX32_ONE) / 2;
    y = (Mul32x64c(y, inv) + FX32_ONE) / 2;
    z = (Mul32x64c(z, inv) + FX32_ONE) / 2;
    result = 0;
    if (x < 0 || y < 0 || x > FX32_ONE || y > FX32_ONE) {
        result = -1;
    }
    func_0206b294(&x1, &y1, &x2, &y2);
    width = x2 - x1;
    height = y2 - y1;
    *outX = x * width + 0x800 + (x1 << FX32_SHIFT);
    *outY = ((191 - y1) << FX32_SHIFT) - (y * height + 0x800);
    *outZ = -z;
    return result;
}

// NitroSystem G2D: the character data's pointer made absolute
ARM void slimeTouchUnpackCharacter(NNSG2dCharacterData* character)
{
    character->pRawData = (char*)character->pRawData + (unsigned int)character;
}

// NNS_G2dGetUnpackedCharacterData
ARM int slimeTouchGetCharacterData(void* file, void** character)
{
    char* block = (char*)func_02068a5c(file, 0x43484152);       // CHAR
    if (block == NULL) {
        *character = NULL;
        return 0;
    }
    slimeTouchUnpackCharacter((NNSG2dCharacterData*)(block + 8));
    *character = block + 8;
    return 1;
}

ARM void slimeTouchUnpackPalette(NNSG2dPaletteData* palette)
{
    palette->pRawData = (char*)palette->pRawData + (unsigned int)palette;
}

// NNS_G2dGetUnpackedPaletteData
ARM int slimeTouchGetPaletteData(void* file, void** palette)
{
    char* block = (char*)func_02068a5c(file, 0x504c5454);       // PLTT
    if (block == NULL) {
        *palette = NULL;
        return 0;
    }
    slimeTouchUnpackPalette((NNSG2dPaletteData*)(block + 8));
    *palette = block + 8;
    return 1;
}

// SlimeTouchTouch's inline constructor (st_head.cpp), for the .init's __cxa_vec_ctor
