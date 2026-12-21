#include "ov003/fld/FLDObject.hpp"
#include "ov003/fld/Coll.hpp"
#include "main/dss/VramManager.hpp"
#include "nitro/fx/fx_division.h"
#include "main/sound/SoundManager.hpp"
#include "nitro/fs.hpp"
#include "nitro/g3.hpp"
#include "nnsys/fnd.hpp"
#include "printf.h"
#include "mem.h"
#include "nitro/pad.h"
#include "nitro/fx/fx_trig.h"

// a terrain kind (TIKEI): name, then two weights
struct SlimeRaceTerrain {
    const char* name;                           // 0x00
    int unk_04;                                 // 0x04
    int unk_08;                                 // 0x08
};

// an effect file (bssa) and its id
struct SlimeRaceEffectFile {
    const char* path;                           // 0x00
    int id;                                     // 0x04
};

// a run type (RUN_TYPE): how a slime runs
struct SlimeRaceRunType {
    const char* name;                           // 0x00
    int unk_04[16];                             // 0x04
};

// an action (ACTION)
struct SlimeRaceAction {
    const char* name;                           // 0x00
    int unk_04[10];                             // 0x04
};


// the race's settings, passed to the step (.data 0x0213093c)
struct SlimeRaceConfig {
    int fadeStep;                               // 0x00
    int unk_04;                                 // 0x04
    int unk_08;                                 // 0x08
    int unk_0c;                                 // 0x0C
    int unk_10;                                 // 0x10
    int unk_14;                                 // 0x14
    int unk_18;                                 // 0x18
    int unk_1c;                                 // 0x1C
};

// the race's state and camera settings (.data 0x0213095c)
struct SlimeRaceState {
    int state;                                  // 0x00 (5 when the race is over)
    int unk_04;                                 // 0x04
    int fadeDir;                                // 0x08 (0 in, 1 out)
    int unk_0c;                                 // 0x0C (the camera's height)
    int unk_10;                                 // 0x10 (the camera's distance on the second screen)
    int fadeDuration;                           // 0x14
    VecFx32 camUp;                              // 0x18
};

// the fade's quad and the actions' stamina costs (.data 0x02130980)
struct SlimeRaceFade {
    short x;                                    // 0x00
    short y;                                    // 0x02
    short w;                                    // 0x04
    short h;                                    // 0x06
    char unk_08[2];                             // 0x08
    unsigned char z;                            // 0x0A
    unsigned char alpha;                        // 0x0B
    char unk_0c[14];                            // 0x0C
    unsigned short color;                       // 0x1A
    int staminaCost[2][4];                      // 0x1C (an action's cost by kind; repeated)
};

// an event: an action that may follow another, from a power up
struct SlimeRaceEvent {
    int action;                                 // 0x00
    int power;                                  // 0x04
    int weights[5];                             // 0x08
};

// NitroSystem G2D's unpacked character and palette data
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

// key state, as NitroSDK's DEMO library keeps it
struct SlimeRaceKeys {
    unsigned short trigger;                     // 0x00
    unsigned short release;                     // 0x02
    unsigned short press;                       // 0x04
};

// NitroSDK's random number contexts
struct MATHRandContext32 {
    unsigned long long x;                       // 0x00
    unsigned long long mul;                     // 0x08
    unsigned long long add;                     // 0x10
};

struct MATHRandContext16 {
    unsigned int x;                             // 0x00
    unsigned int mul;                           // 0x04
    unsigned int add;                           // 0x08
};

// a texture slot: a sprite sheet (NCBR) and its palette (NCLR) in VRAM
struct SlimeRaceTexParam {
    int sizeS;                                  // 0x00 (GX_TEXSIZE_S*)
    int sizeT;                                  // 0x04
    int format;                                 // 0x08
    int repeat;                                 // 0x0C
    int pltt0;                                  // 0x10 (color 0 transparent)
    int mapping;                                // 0x14 (the character data's mapping type)
};

struct SlimeRaceTexture {
    int fileNo;                                 // 0x00 (0 free)
    SlimeRaceTexParam param;                    // 0x04
    unsigned int texKey;                        // 0x1C
    unsigned int plttKey;                       // 0x20
    short width;                                // 0x24
    short height;                               // 0x26
    void* texData;                              // 0x28 (kept in main memory, else in VRAM)
    void* plttData;                             // 0x2C
};

struct SlimeRaceUnk8 {
    int unk_00;                                 // 0x00
    int unk_04;                                 // 0x04
    SlimeRaceUnk8();
};

// an animation (bssa): cells of the sheet, frames, and each frame's parts
struct SlimeRaceCell {
    short u0;                                   // 0x00
    short v0;                                   // 0x02
    short u1;                                   // 0x04
    short v1;                                   // 0x06
};

struct SlimeRaceFrame {
    short count;                                // 0x00 (parts)
    short first;                                // 0x02
};

struct SlimeRacePart {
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

struct SlimeRaceAnim {
    short unk_00;                               // 0x00
    short frameCount;                           // 0x02
    short unk_04;                               // 0x04
    short texture;                              // 0x06
    SlimeRaceCell* cells;                       // 0x08
    SlimeRaceFrame* frames;                     // 0x0C
    SlimeRacePart* parts;                       // 0x10
};

// a sprite: an animation drawn in 3D
struct SlimeRaceSprite {
    int x;                                      // 0x00
    int y;                                      // 0x04
    int z;                                      // 0x08
    int alpha;                                  // 0x0C
    int texture;                                // 0x10
    int unk_14;                                 // 0x14
    int frame;                                  // 0x18
    short unk_1c;                               // 0x1C
    short unk_1e;                               // 0x1E
    int scale;                                  // 0x20
    int unk_24;                                 // 0x24
    int anim;                                   // 0x28
    int frameCount;                             // 0x2C
};

// an effect: an animation played once or looped
struct SlimeRaceEffect {
    int x;                                      // 0x00
    int y;                                      // 0x04
    int z;                                      // 0x08
    int scale;                                  // 0x0C
    short frame;                                // 0x10
    signed char anim;                           // 0x12
    signed char flags;                          // 0x13 (1 loop, 4 hold frame, 8 hidden, 0x10/0x20 layer, 0x40 stop at end, 0x80 3D)
};

// an animation file: chunks of a tag, a size and the data
struct SlimeRaceChunk {
    unsigned int tag;                           // 0x00
    unsigned int size;                          // 0x04
};

// VRAM taken for data kept in main memory, freed at the end of each frame
struct SlimeRaceVramCache {
    unsigned int key;                           // 0x00
    void* data;                                 // 0x04
};

// a slime in the race
struct SlimeRaceSlime {
    int power;                                  // 0x00 (60-100)
    int unk_04;                                 // 0x04
    int runType;                                // 0x08 (1-8)
    int stretch;                                // 0x0C (of the course: 7 at the line)
    int action;                                 // 0x10
    int count;                                  // 0x14 (times the action plays)
    fx32 time;                                  // 0x18
    fx32 x;                                     // 0x1C
    fx32 y;                                     // 0x20
    fx32 z;                                     // 0x24
    SlimeRaceSprite* sprite;                    // 0x28
    SlimeRaceSprite* shadow;                    // 0x2C
    int rank;                                   // 0x30 (0 running)
    int dir;                                    // 0x34 (1 forward, -1 back)
    int turn;                                   // 0x38
    int unk_3c;                                 // 0x3C
};

// the start animation
struct SlimeRaceIntro {
    fx32 time;                                  // 0x00
    int state;                                  // 0x04 (1 playing, 2 done)
};

// Dragon Quest V: the slime race (overlay 3; DQV's own). Built like a
// NitroSDK sample: its own heap, key reading, random numbers, file loading
// and a fade, the course (maps, collision, two field objects) and the slimes.
#include "ov003/SlimeRace.hpp"

extern "C" {
    unsigned long long OS_GetTick(void);                                     // OS_GetTick
    void OS_GetLowEntropyData(unsigned int buffer[8]);
    void MATH_CalcMD5(void* digest, const void* data, unsigned int size);      // MATH_CalcMD5
    void func_02068f00(int x, int y, int z, int w, int h, int u0, int v0, int u1, int v1);    // draws a textured quad
    void func_0207e968(void* heap, int groupId);                                // NNS_FndSetGroupIDForExpHeap
}

void unkfunc_02068ec8(int attr);

// FX_RAD_TO_IDX: fx32 radians to a sine table index
#define FX_RAD_TO_IDX(rad) ((u16)((0x28BE60DB9391LL * (rad) + 0x80000000000LL) >> 44))

#ifdef DQ5_PC
void* operator new(unsigned int, void* p);  // (size_t: unsigned int here)
#else
void* operator new(unsigned long, void* p);
#endif

void slimeRaceResetVramCache();

void unkfunc_dqv_ov003_0212a030();

void unkfunc_dqv_ov003_0212b1a0();

int slimeRaceFrame(SlimeRaceConfig* config);

void slimeRaceSetEffectOrtho();

int slimeRaceGetCharacterData(void* file, void** character);

int slimeRaceGetPaletteData(void* file, void** palette);

unsigned int slimeRaceAllocTexVram(unsigned int size);

unsigned int slimeRaceAllocPlttVram(unsigned int size);

int slimeRaceLoadTexVram(unsigned int texKey, const void* data, int queue);

int slimeRaceLoadPlttVram(unsigned int plttKey, const void* data, int queue);

void slimeRaceFreeTexVram(unsigned int texKey);

void slimeRaceFreePlttVram(unsigned int plttKey);

unsigned int slimeRaceCacheTexVram(void* data, unsigned int size, int load);

unsigned int slimeRaceCachePlttVram(void* data, unsigned int size, int load);

// the action picker's table for the start of a run
struct SlimeRacePick {
    int weights[5];                             // 0x00
    int actions[5];                             // 0x14
};

// how often terrain and events chose a slime's action
struct SlimeRaceActionCounts {
    int terrain[6];                             // 0x00
    int event[6];                               // 0x18
};

// the odds of each pair of lanes and the bets on them
struct SlimeRaceOddsBets {
    int odds[15];                               // 0x00
    int bets[15];                               // 0x3C
};

// the race's functions and helpers the asm below calls
extern "C" void _s32_div_f();
extern "C" void _Z16slimeRaceGetWorkv();
extern "C" void _Z17slimeRaceLoadFilePKcPj();
extern "C" void _Z13slimeRaceRandii();
extern "C" void _Z21slimeRaceRandWeightedPKii();
extern "C" void _Z26unkfunc_dqv_ov003_02128714v();
extern "C" void _Z23slimeRaceLoadSheetGroupii();
extern "C" void _Z22slimeRaceSetSpriteAnimP15SlimeRaceSpriteii();
extern "C" void _Z19slimeRaceDrawSpriteP15SlimeRaceSprite();
extern "C" void _Z21slimeRaceResetEffectsv();
extern "C" void _Z26slimeRaceGetAnimFrameCounti();
extern "C" void _Z20slimeRaceDrawEffectsi();
extern "C" void _Z22slimeRaceParseAnimFilePv();
extern "C" void _Z19slimeRaceLoadCoursei();
extern "C" void _Z23slimeRaceNewSlimeSpriteii();
extern "C" void _Z18slimeRaceSetCameraii();
extern "C" void _Z17slimeRaceGetSlimei();
extern "C" void _Z19slimeRaceResetIntrov();
extern "C" void _Z26unkfunc_dqv_ov003_02129f74v();
extern "C" void _Z21slimeRaceSetSubCamerav();
extern "C" void _Z19slimeRaceNextActionP14SlimeRaceSlimeiPi();
extern "C" void _Z26unkfunc_dqv_ov003_0212a6a8i();
extern "C" void _Z21slimeRaceSpendStaminaP14SlimeRaceSlimei();
extern "C" void _Z18slimeRaceCheckLineP14SlimeRaceSlimeiii();
extern "C" void _Z26unkfunc_dqv_ov003_0212b0b8v();
extern "C" void _Z22slimeRaceActionEffectsP14SlimeRaceSlime();
extern "C" void _Z17slimeRaceSetStatei();
extern "C" void _Z16slimeRaceGetOddsv();
extern "C" void _Z16slimeRaceGetBetsv();
extern "C" void _Z21slimeRaceRunTypeFieldii();
extern "C" void _Z20slimeRaceActionFieldii();
extern "C" void _Z26unkfunc_dqv_ov003_0212b594v();
extern "C" void _ZN9fld_ov0039FLDObject4drawEv();

// the race's functions and helpers the asm below calls
extern "C" void _Z13slimeRaceFreePv();
extern "C" void _Z20slimeRaceLoadTexVramjPKvi();
extern "C" void _Z21slimeRaceLoadPlttVramjPKvi();
extern "C" void _Z21slimeRaceAllocTexVramj();
extern "C" void _Z22slimeRaceAllocPlttVramj();
extern "C" void _Z25slimeRaceGetCharacterDataPvPS_();
extern "C" void _Z23slimeRaceGetPaletteDataPvPS_();

// the race's statics (mwcc sorts the ones defined before the first function
// by size: this order gives DQV's layout; the unused ones are DQV's too)
static int s_finishCount;
static int s_unused_070;
static NNSFndAllocator s_allocatorBody;
static int s_heapMade;
static int s_unused_038;
static int s_slimeCount;
static SlimeRaceSlime s_slimes[6];
static int s_unk_54;
void* data_ov003_02131ab4;
static int s_unused_010;
static void* s_gateMap;
static SlimeRacePick s_pick;
static int s_frameStarted;
static fx32 s_rankZ[6];
static int s_unused_030;
static short s_unused_000;
static fx32 s_fovyCos;
static int s_fadeTime;
static void* s_courseMap;
static void* s_courseModel;
static void* s_heap;
static int s_unused_008;
static int s_unused_044;
static int s_ranks[6];
static int s_finishTimes[6];
static SlimeRaceIntro s_intro;
static int s_unused_03c;
static short s_texCacheCount;
static SlimeRaceKeys s_keys;
static MATHRandContext16 s_rand16;
static SlimeRaceWork* s_work;
static SlimeRaceUnk8 s_unk8[8];
static NNSFndAllocator* s_allocator;
static SlimeRaceEffect s_effects[32];
static SlimeRaceTexture s_textures[48];
static VecFx32 s_camPos;
static int s_unused_060;
unsigned int data_ov003_02131a9c;
static VecFx32 s_camTarget;
static int s_unused_0bc[3];
static void* s_courseColl;
static int s_unused_04c;
static SlimeRaceOddsBets s_oddsBets;
static fld_ov003::FLDObject s_course;
static SlimeRaceVramCache s_texCache[32];
static SlimeRaceActionCounts s_actionCounts;
static SlimeRaceVramCache s_plttCache[16];
static fx32 s_fovySin;

// each slime's (power - 58)^2. The array is a function's static, not a file's:
// only then does mwcc know that a store through the odds pointer cannot change
// it (the race setup reads s_weights[i] once per row, before the inner loop,
// and lets its clear sink below the other stores). It is made here, where the
// accessor is defined, and so sorts with the file's statics (.bss +0xfc).
static inline int* slimeRaceWeights()
{
    static int s_weights[6];
    return s_weights;
}

static short s_plttCacheCount;
static int s_fadeState;                         // 0 none, 1 running, 2 done, 3 held
static short s_unused_002;
static int s_raceTime;
static fld_ov003::FLDObject s_gate;
static int s_paused;
static int s_unused_174[9];
static SlimeRaceAnim* s_anims[23];
static MATHRandContext32 s_rand32;
static int s_unused_084;
static int s_unused_098[3];
static void* s_gateModel;
static int s_unused_064;

// the race's heap: made from main's memory on first use
ARM void** slimeRaceHeap()
{
    if (s_heapMade == 0) {
        s_heapMade = 1;
        s_heap = func_020685e0(data_ov003_02131ab4, data_ov003_02131a9c, 0);
    }
    return &s_heap;
}

static char s_none[] = "-";

// .data 0x02130924
struct SlimeRaceUnk924 {
    int unk_00;                                 // 0x00
    unsigned short tilt;                        // 0x04 (the other screen's view)
    unsigned short unk_06;                      // 0x06
    int unk_08;                                 // 0x08
    int unk_0c;                                 // 0x0C
    int unk_10;                                 // 0x10
    int unk_14;                                 // 0x14
};
static SlimeRaceUnk924 s_unk924 = {
    0, 0x3e00, 0, 0x200016, 16, 1, 31,
};


static SlimeRaceConfig s_config = {
    4096, 1, 88842, 168, 128, 21504, 96, 1075838976,
};

static SlimeRaceState s_state = {
    8, 1, -1, 120832, 46039, 245760, {0, FX32_ONE, 0},
};
static SlimeRaceFade s_fade = {
    0, 0, 256, 192, {0, 0}, 255, 31, {0}, 0,
    {
        {0, 1, 2, 3},
        {0, 2, 4, 6},
    },
};



static int data_ov003_021309bc[19] = {
    0, 6, 7, 8, 9, 10, 0, 0,
    11, 12, 14, 16, 13, 15, 17, 18,
    19, 20, 21,
};

// the tables' names, each its own array (shortest first, as DQV lays them out)
static char s_terrainName6[] = "\x8c\x8a";  // 穴
static char s_actionName10[] = "\x90\x51\x82\xe9";  // 寝る
static char s_actionName11[] = "\x93\x5d\x93\x7c";  // 転倒
static char s_terrainName3[] = "\x8d\xbb\x97\x98";  // 砂利
static char s_terrainName5[] = "\x8d\xbb\x8e\x52";  // 砂山
static char s_terrainName4[] = "\x90\x85\x97\xad\x82\xe8";  // 水溜り
static char s_runTypeName6[] = "\x8b\xcf\x93\x99\x8c\x5e";  // 均等型
static char s_actionName5[] = "\x83\x5f\x83\x62\x83\x56\x83\x85";  // ダッシュ
static char s_actionName12[] = "\x96\xda\x82\xf0\x89\xf1\x82\xb7";  // 目を回す
static char s_terrainName0[] = "TIKEI_null";
static char s_terrainName1[] = "\x8e\xc5\x81\x69\x8a\xee\x96\x7b\x81\x6a";  // 芝（基本）
static char s_actionName13[] = "\x96\xda\x82\xf0\x8a\x6f\x82\xdc\x82\xb7";  // 目を覚ます
static char s_runTypeName5[] = "\x88\xea\x82\xa9\x94\xaa\x82\xa9\x8c\x5e";  // 一か八か型
static char s_runTypeName8[] = "\x92\xc7\x82\xa2\x8d\x9e\x82\xdd\x8c\x5e";  // 追い込み型
static char s_actionName17[] = "\x8c\xe3\x82\xeb\x82\xf0\x8c\xfc\x82\xad";  // 後ろを向く
static char s_actionName0[] = "ACTION_null";
static char s_actionName1[] = "\x83\x41\x83\x43\x83\x68\x83\x8a\x83\x93\x83\x4f";  // アイドリング
static char s_runTypeName0[] = "RUN_TYPE_null";
static char s_actionName2[] = "\x83\x57\x83\x83\x83\x93\x83\x76\x81\x69\x8f\xac\x81\x6a";  // ジャンプ（小）
static char s_actionName3[] = "\x83\x57\x83\x83\x83\x93\x83\x76\x81\x69\x92\x86\x81\x6a";  // ジャンプ（中）
static char s_actionName4[] = "\x83\x57\x83\x83\x83\x93\x83\x76\x81\x69\x91\xe5\x81\x6a";  // ジャンプ（大）
static char s_actionName8[] = "\x91\xa7\x82\xf0\x82\xc2\x82\xad\x81\x69\x91\xe5\x81\x6a";  // 息をつく（大）
static char s_actionName9[] = "\x91\xa7\x82\xf0\x82\xc2\x82\xad\x81\x69\x8f\xac\x81\x6a";  // 息をつく（小）
static char s_terrainName2[] = "\x83\x5f\x81\x5b\x83\x67\x81\x69\x8a\xee\x96\x7b\x81\x6a";  // ダート（基本）
static char s_runTypeName4[] = "\x8e\x9e\x81\x58\x83\x5f\x83\x62\x83\x56\x83\x85\x8c\x5e";  // 時々ダッシュ型
static char s_runTypeName7[] = "\x90\xe6\x8d\x73\x93\xa6\x82\xb0\x90\xd8\x82\xe8\x8c\x5e";  // 先行逃げ切り型
static char s_actionName18[] = "\x88\xda\x93\xae\x81\x69\x8c\xe3\x82\xeb\x8c\xfc\x82\xab\x81\x6a";  // 移動（後ろ向き）
static char s_runTypeName1[] = "\x88\xc0\x92\xe8\x92\x86\x83\x57\x83\x83\x83\x93\x83\x76\x8c\x5e";  // 安定中ジャンプ型
static char s_runTypeName2[] = "\x96\x60\x8c\xaf\x91\xe5\x83\x57\x83\x83\x83\x93\x83\x76\x8c\x5e";  // 冒険大ジャンプ型
static char s_runTypeName3[] = "\x98\x41\x91\xb1\x8f\xac\x83\x57\x83\x83\x83\x93\x83\x76\x8c\x5e";  // 連続小ジャンプ型
static char s_actionName14[] = "\x8a\xec\x82\xd4\x81\x69\x83\x57\x83\x83\x83\x93\x83\x76\x81\x6a";  // 喜ぶ（ジャンプ）
static char s_actionName16[] = "\x8a\xec\x82\xd4\x81\x69\x93\x7c\x82\xea\x82\xe9\x81\x41\x8d\x95\x96\xda\x81\x6a";  // 喜ぶ（倒れる、黒目）
static char s_effectPath2[] = "SlimeRace/bssa/iki1.bssa";
static char s_effectPath3[] = "SlimeRace/bssa/iki2.bssa";
static char s_actionName15[] = "\x8a\xec\x82\xd4\x81\x69\x97\x68\x82\xea\x82\xe9\x81\x41\x83\x6a\x83\x52\x83\x6a\x83\x52\x8a\xe1\x81\x6a";  // 喜ぶ（揺れる、ニコニコ眼）
static char s_effectPath6[] = "SlimeRace/bssa/slm_001.bssa";
static char s_effectPath7[] = "SlimeRace/bssa/slm_002.bssa";
static char s_effectPath8[] = "SlimeRace/bssa/slm_003.bssa";
static char s_effectPath9[] = "SlimeRace/bssa/slm_004.bssa";
static char s_effectPath10[] = "SlimeRace/bssa/slm_005.bssa";
static char s_effectPath11[] = "SlimeRace/bssa/slm_006.bssa";
static char s_effectPath12[] = "SlimeRace/bssa/slm_007.bssa";
static char s_effectPath13[] = "SlimeRace/bssa/slm_008.bssa";
static char s_effectPath14[] = "SlimeRace/bssa/slm_009.bssa";
static char s_effectPath15[] = "SlimeRace/bssa/slm_010.bssa";
static char s_effectPath16[] = "SlimeRace/bssa/slm_011.bssa";
static char s_effectPath17[] = "SlimeRace/bssa/slm_012.bssa";
static char s_effectPath18[] = "SlimeRace/bssa/slm_013.bssa";
static char s_effectPath19[] = "SlimeRace/bssa/slm_014.bssa";
static char s_effectPath20[] = "SlimeRace/bssa/slm_015.bssa";
static char s_effectPath21[] = "SlimeRace/bssa/slm_016.bssa";
static char s_effectPath22[] = "SlimeRace/bssa/star_001.bssa";
static char s_effectPath4[] = "SlimeRace/bssa/race_start.bssa";
static char s_effectPath5[] = "SlimeRace/bssa/mizusibuki.bssa";
static char s_effectPath0[] = "SlimeRace/bssa/dash_kemuri.bssa";
static char s_effectPath1[] = "SlimeRace/bssa/tubure_kemuri.bssa";
static SlimeRaceTerrain s_terrains[7] = {
    {s_terrainName0, 0, 11},
    {s_terrainName1, 100, 0},
    {s_terrainName2, 95, 5},
    {s_terrainName3, 90, 10},
    {s_terrainName4, 85, 15},
    {s_terrainName5, 75, 25},
    {s_terrainName6, 50, 50},
};

// pairs of the six lanes
static int s_lanePairs[15][2] = {
    0, 1, 0, 2, 0, 3, 0, 4, 0, 5,
    1, 2, 1, 3, 1, 4, 1, 5, 2, 3,
    2, 4, 2, 5, 3, 4, 3, 5, 4, 5,
};

static SlimeRaceEffectFile s_effectFiles[23] = {
    {s_effectPath0, 410},
    {s_effectPath1, 412},
    {s_effectPath2, 411},
    {s_effectPath3, 411},
    {s_effectPath4, 413},
    {s_effectPath5, 414},
    {s_effectPath6, 0},
    {s_effectPath7, 0},
    {s_effectPath8, 0},
    {s_effectPath9, 0},
    {s_effectPath10, 0},
    {s_effectPath11, 0},
    {s_effectPath12, 0},
    {s_effectPath13, 0},
    {s_effectPath14, 0},
    {s_effectPath15, 0},
    {s_effectPath16, 0},
    {s_effectPath17, 0},
    {s_effectPath18, 0},
    {s_effectPath19, 0},
    {s_effectPath20, 0},
    {s_effectPath21, 0},
    {s_effectPath22, 0},
};

static int data_ov003_02130b8c[11][5] = {
    0, 10, 0, 0, 0,
    2, 11, 12, 512, 0,
    3, 12, 3, 512, 0,
    1, 16, 3, 0, 0,
    5, 10, -1, 0, 0,
    5, 7, 9, 0, 0,
    5, 8, 16, 0, 0,
    5, 9, 25, 0, 0,
    5, 15, 48, 0, 0,
    5, 16, 4, 0, 0,
    5, 16, 42, 0, 1,
};

static int data_ov003_02130c68[24][3] = {
    0, -1, 1,
    101, -1, 0,
    102, -1, 0,
    103, -1, 0,
    2, -1, 1,
    0, -1, 1,
    104, -1, 1,
    105, -1, 1,
    106, -1, 1,
    107, -1, 1,
    108, -1, 1,
    109, -1, 1,
    110, -1, 1,
    111, -1, 1,
    112, -1, 1,
    113, -1, 1,
    114, -1, 1,
    115, -1, 1,
    116, -1, 1,
    117, -1, 1,
    118, -1, 1,
    119, -1, 1,
    120, -1, 1,
    100, -1, 1,
};

static SlimeRaceEvent s_events[16] = {
    {0, 0, {0, 9, 8, 10, 11}},
    {3, 80, {82, 6, 2, 0, 10}},
    {3, 60, {72, 9, 4, 0, 15}},
    {3, 40, {62, 12, 6, 0, 20}},
    {3, 20, {52, 15, 8, 0, 25}},
    {3, 0, {40, 20, 10, 0, 30}},
    {2, 80, {89, 3, 3, 0, 5}},
    {2, 60, {80, 6, 6, 1, 7}},
    {2, 40, {74, 8, 8, 2, 8}},
    {2, 20, {68, 10, 10, 3, 9}},
    {2, 0, {62, 12, 12, 4, 10}},
    {1, 80, {100, 0, 0, 0, 0}},
    {1, 60, {96, 0, 2, 2, 0}},
    {1, 40, {92, 0, 4, 4, 0}},
    {1, 20, {86, 0, 8, 6, 0}},
    {1, 0, {80, 0, 12, 8, 0}},
};

static SlimeRaceRunType s_runTypes[9] = {
    {s_runTypeName0, 2, 3, 4, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {s_runTypeName1, 20, 80, 0, 0, 20, 80, 0, 0, 20, 60, 20, 0, 0, 60, 20, 20},
    {s_runTypeName2, 10, 25, 65, 0, 10, 30, 60, 0, 40, 40, 0, 20, 40, 0, 60, 0},
    {s_runTypeName3, 100, 0, 0, 0, 80, 0, 0, 20, 40, 20, 40, 0, 80, 0, 0, 20},
    {s_runTypeName4, 60, 40, 0, 0, 15, 55, 0, 30, 50, 10, 0, 40, 0, 20, 60, 20},
    {s_runTypeName5, 10, 10, 80, 0, 10, 90, 0, 0, 70, 15, 15, 0, 0, 0, 100, 0},
    {s_runTypeName6, 34, 33, 33, 0, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25, 25},
    {s_runTypeName7, 0, 0, 100, 0, 0, 0, 80, 20, 70, 30, 0, 0, 100, 0, 0, 0},
    {s_runTypeName8, 100, 0, 0, 0, 100, 0, 0, 0, 30, 30, 40, 0, 0, 0, 80, 20},
};

static SlimeRaceAction s_actions[19] = {
    {s_actionName0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {s_actionName1, 0, 0, 0, 53248, 1, 1, 1, 1, 1, 1},
    {s_actionName2, 1, 164, 0, 36864, 1, 1, 1, 1, 1, 1},
    {s_actionName3, 2, 287, 24576, 65536, 1, 1, 1, 1, 1, 1},
    {s_actionName4, 3, 410, 40960, 102400, 1, 1, 1, 1, 1, 1},
    {s_actionName5, 3, 328, 0, 24576, 1, 1, 1, 1, 1, 1},
    {s_none, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1},
    {s_none, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1},
    {s_actionName8, 0, 0, 0, 0, 0, 1, 3, 0, 2, 5},
    {s_actionName9, 0, 0, 0, 0, 1, 1, 2, 2, 2, 3},
    {s_actionName10, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2},
    {s_actionName11, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1},
    {s_actionName12, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1},
    {s_actionName13, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1},
    {s_actionName14, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1},
    {s_actionName15, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1},
    {s_actionName16, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1},
    {s_actionName17, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1},
    {s_actionName18, 0, 164, 4096, 40960, 1, 1, 1, 1, 1, 1},
};

ARM void unkfunc_dqv_ov003_021280a4()
{
}

// starts a fade: dir 0 in, 1 out
ARM void slimeRaceFadeStart(int dir, unsigned short color, int duration)
{
    s_fade.color = color;
    s_state.fadeDir = dir;
    s_fadeState = 1;
    s_fadeTime = 0;
    s_state.fadeDuration = duration;
}

// advances the fade by step; the quad's alpha follows it
ARM void slimeRaceFadeUpdate(int step)
{
    int alpha;
    if (s_state.fadeDuration <= s_fadeTime) {
        s_fadeTime = s_state.fadeDuration;
        if (s_fadeState == 1) {
            s_fadeState = 2;
        }
    }
    alpha = s_fadeTime * 31 / s_state.fadeDuration;
    if (s_state.fadeDir == 0) {
        alpha = 31 - alpha;
    }
    s_fade.alpha = alpha;
    s_fadeTime += step;
}

ARM int slimeRaceFadeIsDone()
{
    int done = FALSE;
    if (s_fadeState == 0 || s_fadeState == 3) {
        done = TRUE;
    }
    return done;
}

// a 2D projection over the screen (256x192)
ARM void slimeRaceSetOrtho2D()
{
    G3i_OrthoW_(0, 192 * FX32_ONE, 0, 256 * FX32_ONE, -256 * FX32_ONE, 256 * FX32_ONE, FX32_ONE, TRUE, NULL);
    G3_StoreMtx(0);
    G3_MtxMode(1);
}

// draws the fade's quad (mode 0: the race's own projection)
ARM void slimeRaceFadeDraw(int mode)
{
    unsigned char alpha;
    if (s_fadeState == 0) {
        return;
    }
    alpha = s_fade.alpha;
    if (alpha != 0) {
        unkfunc_02068ec8(5);
        if (mode == 0) {
            slimeRaceSetEffectOrtho();
        } else {
            slimeRaceSetOrtho2D();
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
        if (s_state.fadeDir == 0) {
            s_fadeState = 0;
        } else if (s_state.fadeDir == 1) {
            s_fadeState = 3;
        }
    }
}

ARM void slimeRaceSetWork(SlimeRaceWork* work)
{
    s_work = work;
}

ARM SlimeRaceWork* slimeRaceGetWork()
{
    return s_work;
}

void slimeRaceInitAllocator();

unsigned long long slimeRaceSeedRandom();

void slimeRaceReadKeys();

void unkfunc_dqv_ov003_02128734();

ARM void slimeRaceInit()
{
    slimeRaceInitAllocator();
    slimeRaceResetVramCache();
    slimeRaceSeedRandom();
    unkfunc_dqv_ov003_0212a030();
    slimeRaceReadKeys();
    unkfunc_dqv_ov003_021280a4();
    slimeRaceFadeStart(0, 0, 0x3c000);
}

// the race's steps: 1 fading in, 2 running, 3 fading out, 4 over
ARM int slimeRaceStep(int step, SlimeRaceConfig* config)
{
    if (step == 1) {
        slimeRaceFadeUpdate(config->fadeStep);
        if (slimeRaceFadeIsDone()) {
            step = 2;
        }
    } else if (step == 2) {
        slimeRaceReadKeys();
        if (slimeRaceFrame(config)) {
            SoundManager::stop(15);
            slimeRaceFadeStart(1, 0, 0x3c000);
            step = 3;
        }
    } else if (step == 3) {
        slimeRaceFadeUpdate(config->fadeStep);
        if (slimeRaceFadeIsDone()) {
            slimeRaceEndObjects();
            step = 4;
        }
    }
    return step;
}

ARM void unkfunc_dqv_ov003_021283a4(int unused)
{
    if (s_frameStarted == 0) {
        s_frameStarted = 1;
        return;
    }
    unkfunc_dqv_ov003_0212b1a0();
    slimeRaceFadeDraw(1);
    unkfunc_dqv_ov003_02128734();
}

ARM int slimeRaceTaskUpdate(SlimeRaceTask* task)
{
    int over = 0;
    G3_Viewport(0, 0, 255, 191);
    OS_GetTick();
    if (task->step == 0) {
        slimeRaceInit();
        task->step = 1;
        return over;
    }
    task->step = slimeRaceStep(task->step, &s_config);
    if (task->step == 4) {
        over = 1;
    }
    unkfunc_dqv_ov003_021283a4(s_config.fadeStep);
    return over;
}

// the allocator over the race's heap
ARM void slimeRaceInitAllocator()
{
    void* heap = *slimeRaceHeap();
    func_02068a44(&s_allocatorBody, (int)heap, 32);
    s_allocator = &s_allocatorBody;
    func_0207e968(heap, 1);
}

ARM void* slimeRaceAlloc(unsigned int size)
{
    return func_02068a1c(s_allocator, size);
}

ARM void slimeRaceFree(void* block)
{
    func_02068a30(s_allocator, block);
}

// loads /data/<name>; returns the block (from the race's heap) and its size
ARM void* slimeRaceLoadFile(const char* name, unsigned int* size)
{
    FSFile file;
    char path[128];
    void* buf;
    unsigned int len;
    sprintf(path, "/data/%s", name);
    func_02060e04(&file);
    if (func_020610e4(&file, path)) {
        len = file.endRomOffset - file.startRomOffset;
        buf = slimeRaceAlloc(len);
        if (buf != NULL) {
            if (len != func_02061270(&file, buf, len)) {
                slimeRaceFree(buf);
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

// seeds both random contexts from the low entropy data; returns the seed
// (nothing uses it, but DQV keeps it in r0/r1 to the end)
ARM unsigned long long slimeRaceSeedRandom()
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

static inline unsigned int Rand32(MATHRandContext32* context, unsigned int max)
{
    context->x = context->mul * context->x + context->add;
    if (max == 0) {
        return (unsigned int)(context->x >> 32);
    }
    return (unsigned int)(((context->x >> 32) * max) >> 32);
}

// a number in [lo, hi]
ARM int slimeRaceRand(int lo, int hi)
{
    int range = hi - lo;
    if (range == 0) {
        return lo;
    }
    return lo + Rand32(&s_rand32, range + 1);
}

// an index by weights
ARM int slimeRaceRandWeighted(const int* weights, int count)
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

ARM int unkfunc_dqv_ov003_02128714()
{
    return ((REG_POWER_CNT & 0x8000) >> 15) == 0;
}

ARM void unkfunc_dqv_ov003_02128734()
{
    s_unk_54 = 1;
}

// DEMOReadKey
ARM void slimeRaceReadKeys()
{
    unsigned short data = PAD_Read();
    s_keys.trigger = data & (data ^ s_keys.press);
    s_keys.release = s_keys.press & (data ^ s_keys.press);
    s_keys.press = data;
}

extern "C" {
    void G3_RotZ(fx32 s, fx32 c);                                         // G3_RotZ
    void MTX_OrthoW(fx32 t, fx32 b, fx32 l, fx32 r, fx32 n, fx32 f, fx32 scaleW, MtxFx44* mtx);
    void G3_LoadMtx44(const MtxFx44* m);                                       // G3_LoadMtx44
    void func_02072d44(unsigned int texKey);                                    // NNS_GfdFreeTexVram
    void func_020730c8(unsigned int plttKey);                                   // NNS_GfdFreePlttVram
}

void* slimeRaceParseAnimFile(void* file);

int slimeRaceWorldToScreen(const VecFx32* pos, fx32* outX, fx32* outY, fx32* outZ);

void slimeRaceDrawAnimFrame2D(const SlimeRaceAnim* anim, int frame, int x, int y, int z, fx32 scale);

void slimeRaceDrawAnimFrame3D(const SlimeRaceAnim* anim, int frame, int x, int y, int z, fx32 scale);

// a width or height in tiles as GX_TEXSIZE
static inline int TexSize(int tiles)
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

// the sheet and palette paths (named here so they stay in place while the
// loader below is asm)
static char s_ncbrPath[] = "SlimeRace/sprite/%03d.NCBR";
static char s_nclrPath[] = "SlimeRace/sprite/%03d.NCLR";

// loads sprite sheet charNo and palette plttNo into a free slot (a sheet
// already loaded is shared); returns the slot
// (Slime Touch's slimeTouchLoadSheet, the matched twin, gives the shape: the
// slots by index with a fileNo local, a void* for the files, the declarations
// in its order; chr aliases the character data as before)
ARM int slimeRaceLoadSheet(int charNo, int plttNo, int unused)
{
    unsigned int size;
    NNSG2dCharacterData* character;
    NNSG2dPaletteData* palette;
    char path[64];
    void* file;
    NNSG2dCharacterData* chr;
    SlimeRaceTexture* slot = NULL;
    int index = -1;
    SlimeRaceTexture* found = NULL;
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
            slot = &s_textures[i];
            break;
        }
    }
    if (found == NULL) {
        sprintf(path, s_ncbrPath, charNo);
        file = slimeRaceLoadFile(path, &size);
        if (file != NULL) {
            slimeRaceGetCharacterData(file, (void**)&character);
            chr = character;
            if (chr->mapingType == 0) {
                slot->param.sizeS = TexSize(chr->W);
                slot->param.sizeT = TexSize(chr->H);
            } else {
                slot->param.sizeS = chr->W;
                slot->param.sizeT = chr->H;
            }
            slot->param.format = chr->pixelFmt;
            slot->param.repeat = 0;
            slot->param.pltt0 = 1;
            slot->param.mapping = chr->mapingType;
            slot->width = 8 << slot->param.sizeS;
            slot->height = 8 << slot->param.sizeT;
            slot->texKey = slimeRaceAllocTexVram(character->szByte);
            slot->texData = NULL;
            slimeRaceLoadTexVram(slot->texKey, character->pRawData, 0);
            slimeRaceFree(file);
        }
    } else {
        *slot = *found;
    }
    sprintf(path, s_nclrPath, plttNo);
    file = slimeRaceLoadFile(path, &size);
    if (file != NULL) {
        slimeRaceGetPaletteData(file, (void**)&palette);
        slot->plttKey = slimeRaceAllocPlttVram(palette->szByte);
        slot->texData = NULL;
        slimeRaceLoadPlttVram(slot->plttKey, palette->pRawData, 0);
        slimeRaceFree(file);
    }
    return index;
}

// sheets 5-72 come in fours
ARM int slimeRaceLoadSheetGroup(int fileNo, int unk)
{
    int index = slimeRaceLoadSheet(fileNo, fileNo, unk);
    if (fileNo >= 5 && fileNo < 73) {
        slimeRaceLoadSheet(fileNo + 1, fileNo + 1, unk);
        slimeRaceLoadSheet(fileNo + 2, fileNo + 2, unk);
        slimeRaceLoadSheet(fileNo + 3, fileNo + 3, unk);
    }
    return index;
}

ARM void slimeRaceInitSprite(SlimeRaceSprite* sprite)
{
    sprite->x = 0;
    sprite->y = 0;
    sprite->z = 1;
    sprite->alpha = 31;
    sprite->unk_14 = 0;
    sprite->frame = 0;
    sprite->unk_1c = 0x7fff;
    sprite->unk_1e = 0;
    sprite->scale = FX32_ONE;
    sprite->unk_24 = FX32_ONE;
    sprite->anim = 0;
    sprite->frameCount = 0;
}

ARM SlimeRaceSprite* slimeRaceNewSprite(int texture)
{
    SlimeRaceSprite* sprite = (SlimeRaceSprite*)slimeRaceAlloc(sizeof(SlimeRaceSprite));
    slimeRaceInitSprite(sprite);
    sprite->texture = texture;
    return sprite;
}

short slimeRaceGetAnimFrameCount(int anim);

ARM void slimeRaceSetSpriteAnim(SlimeRaceSprite* sprite, int anim, int frame)
{
    sprite->anim = anim;
    sprite->frame = frame;
    sprite->frameCount = slimeRaceGetAnimFrameCount(anim);
}

// TEXIMAGE_PARAM and PLTT_BASE for a slot
ARM void slimeRaceBindTexture(int index)
{
    SlimeRaceTexture* tex = &s_textures[index];
    unsigned int texAddr = (tex->texKey & 0xffff) << 3;
    unsigned int plttAddr = (tex->plttKey & 0xffff) << 3;
    if (tex->texData != NULL) {
        texAddr = slimeRaceCacheTexVram(tex->texData, ((tex->texKey & 0x7fff0000) >> 16) << 4, 1) & 0xffff;
        texAddr <<= 3;
    }
    if (tex->plttData != NULL) {
        plttAddr = slimeRaceCachePlttVram(tex->plttData, ((tex->plttKey & 0xffff0000) >> 16) << 3, 1) & 0xffff;
        plttAddr <<= 3;
    }
    G3_TexImageParam((GXTexFmt)tex->param.format, GX_TEXGEN_TEXCOORD, (GXTexSizeS)tex->param.sizeS, (GXTexSizeT)tex->param.sizeT, GX_TEXREPEAT_NONE, GX_TEXFLIP_NONE, (GXTexPlttColor0)tex->param.pltt0, texAddr);
    REG_GFX_FIFO_TEXTURE_PALETTE = plttAddr >> (4 - (tex->param.format == 2));
}

SlimeRaceAnim* slimeRaceGetAnim(int anim);

ARM void slimeRaceDrawSprite(SlimeRaceSprite* sprite)
{
    SlimeRaceAnim* anim = slimeRaceGetAnim(sprite->anim);
    slimeRaceBindTexture(sprite->texture);
    slimeRaceDrawAnimFrame3D(anim, sprite->frame, sprite->x, sprite->y, sprite->z, sprite->scale);
}

ARM void slimeRaceFreeAllTextures()
{
    int i;
    SlimeRaceTexture* tex = s_textures;
    for (i = 0; i < 48; i++, tex++) {
        if (tex->texData != NULL) {
            slimeRaceFree(tex->texData);
        } else if (tex->texKey != 0) {
            func_02072d44(tex->texKey);
        }
        if (tex->plttData != NULL) {
            slimeRaceFree(tex->plttData);
        } else if (tex->plttKey != 0) {
            func_020730c8(tex->plttKey);
        }
        memset(tex, 0, sizeof(SlimeRaceTexture));
    }
}

// the effects cleared, the effects' animations loaded (each with its sprite
// sheet, 0: none). The clear is in place: `__builtin__clear`, mwcc's own
// routine (what a local `T x = {0}` uses); its source form is not known.
ARM void slimeRaceResetEffects()
{
    unsigned int i;
#ifdef DQ5_PC
    memset(s_effects, 0, sizeof(s_effects));
#else
    __builtin__clear(s_effects, sizeof(s_effects));
#endif
    for (i = 0; i < 23; i++) {
        s_anims[i] = (SlimeRaceAnim*)slimeRaceParseAnimFile(slimeRaceLoadFile(s_effectFiles[i].path, NULL));
        if (s_effectFiles[i].id != 0) {
            s_anims[i]->texture = slimeRaceLoadSheetGroup(s_effectFiles[i].id, 1);
        } else {
            s_anims[i]->texture = 0;
        }
    }
}

ARM SlimeRaceAnim* slimeRaceGetAnim(int anim)
{
    return s_anims[anim];
}

ARM short slimeRaceGetAnimFrameCount(int anim)
{
    return s_anims[anim]->frameCount;
}

// draws frame of an animation on the 2D projection
ARM void slimeRaceDrawAnim2D(int anim, int frame, int x, int y, int z, fx32 scale)
{
    slimeRaceSetEffectOrtho();
    slimeRaceBindTexture(s_anims[anim]->texture);
    slimeRaceDrawAnimFrame2D(s_anims[anim], frame, x, y, z, scale);
}

// draws frame of an animation in the 3D view
ARM void slimeRaceDrawAnim3D(int anim, int frame, int x, int y, int z, fx32 scale)
{
    slimeRaceBindTexture(s_anims[anim]->texture);
    slimeRaceDrawAnimFrame3D(s_anims[anim], frame, x, y, z, scale);
}

// starts an effect in a free slot; returns the slot, or -1
ARM int slimeRaceStartEffect(int anim, int x, int y, int z, int scale, int flags)
{
    unsigned int i;
    int index = -1;
    SlimeRaceEffect* effect = s_effects;
    for (i = 0; i < 32; i++, effect++) {
        if (effect->flags == 0) {
            index = i;
            break;
        }
    }
    if (index != -1) {
        effect = &s_effects[index];
        effect->flags |= (signed char)flags | 0x82;
        effect->anim = anim;
        effect->x = x;
        effect->y = y;
        effect->z = z;
        effect->scale = scale;
        effect->frame = 0;
    }
    return index;
}

// draws and steps the effects of a layer (0 or 1); returns how many ran
ARM int slimeRaceDrawEffects(int layer)
{
    unsigned int i;
    int count = 0;
    int flags;
    int mask = layer ? 0x20 : 0x10;
    SlimeRaceEffect* effect = s_effects;
    for (i = 0; i < 32; i++, effect++) {
        flags = effect->flags;
        if (!(flags & mask)) {
            continue;
        }
        if (!(flags & 8)) {
            if (flags & 0x80) {
                slimeRaceDrawAnim3D(effect->anim, effect->frame, effect->x, effect->y, effect->z, effect->scale);
            } else {
                slimeRaceDrawAnim2D(effect->anim, effect->frame, effect->x, effect->y, effect->z, effect->scale);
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

// one part as a textured quad
// (the four corners picked first, then shifted to fx16 texels: with the shift
// inside the selects mwcc read the flip byte twice and ordered the loads
// differently)
ARM void slimeRaceDrawPartQuad(const SlimeRacePart* part, const SlimeRaceCell* cell, int polygonID)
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

// a frame of an animation at a screen position
ARM void slimeRaceDrawAnimFrame2D(const SlimeRaceAnim* anim, int frame, int x, int y, int z, fx32 scale)
{
    const SlimeRaceFrame* f;
    const SlimeRacePart* part;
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
        const SlimeRaceCell* cell = &anim->cells[part->cell];
        G3_Identity();
        G3_Translate(x << 12, y << 12, (i + 1) << 12);
        G3_Scale(scale, scale, FX32_ONE);
        G3_Translate(part->x << 8, part->y << 8, z << 12);
        if (part->rot != 0) {
            u16 idx = FX_RAD_TO_IDX(part->rot);
            G3_RotZ(FX_SinIdx(idx), FX_CosIdx(idx));
        }
        G3_Scale(part->sx * (cell->u1 - cell->u0), part->sy * (cell->v1 - cell->v0), FX32_ONE);
        slimeRaceDrawPartQuad(part, cell, i & 0x3f);
    }
    G3_PopMtx(1);
}

// a frame of an animation at a place in the 3D view
ARM void slimeRaceDrawAnimFrame3D(const SlimeRaceAnim* anim, int frame, int x, int y, int z, fx32 scale)
{
    VecFx32 pos;
    MtxFx44 proj;
    fx32 px;
    fx32 py;
    fx32 pz;
    const SlimeRaceFrame* f;
    const SlimeRacePart* part;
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
    slimeRaceWorldToScreen(&pos, &px, &py, &pz);
    MTX_OrthoW(0, 192 * FX32_ONE, 0, 256 * FX32_ONE, 0, 0x1100, FX32_ONE, &proj);
    G3_MtxMode(0);
    G3_LoadMtx44(&proj);
    G3_MtxMode(1);
    G3_PushMtx();
    G3_Color(0x7fff);
    for (i = 0; i < f->count; i++, part++) {
        const SlimeRaceCell* cell = &anim->cells[part->cell];
        G3_Identity();
        G3_Translate(px, py, pz + i);
        G3_Scale(scale, scale, FX32_ONE);
        G3_Translate(part->x << 8, part->y << 8, 0);
        if (part->rot != 0) {
            u16 idx = FX_RAD_TO_IDX(part->rot);
            G3_RotZ(FX_SinIdx(idx), FX_CosIdx(idx));
        }
        G3_Scale(part->sx * (cell->u1 - cell->u0), part->sy * (cell->v1 - cell->v0), FX32_ONE);
        slimeRaceDrawPartQuad(part, cell, i & 0x3f);
    }
    G3_PopMtx(1);
}

#define SLIME_TAG(a, b, c, d) ((a) | ((b) << 8) | ((c) << 16) | ((d) << 24))

// finds the header (SHD0) and points it at its cells (SPT0), frames (SFR0)
// and parts (SPR0)
ARM void* slimeRaceParseAnimFile(void* file)
{
    SlimeRaceChunk* chunk = (SlimeRaceChunk*)file;
    SlimeRaceAnim* anim = NULL;
    while (chunk->tag != 0) {
        switch (chunk->tag) {
        case SLIME_TAG('S', 'H', 'D', '0'):
            anim = (SlimeRaceAnim*)(chunk + 1);
            break;
        case SLIME_TAG('S', 'F', 'R', '0'):
            anim->frames = (SlimeRaceFrame*)(chunk + 1);
            break;
        case SLIME_TAG('S', 'P', 'T', '0'):
            anim->cells = (SlimeRaceCell*)(chunk + 1);
            break;
        case SLIME_TAG('S', 'P', 'R', '0'):
            anim->parts = (SlimeRacePart*)(chunk + 1);
            break;
        }
        chunk = (SlimeRaceChunk*)((char*)chunk + chunk->size) + 1;
    }
    return anim;
}

extern "C" {
    void GX_BeginLoadTex();                                                       // GX_BeginLoadTex
    void GX_LoadTex(const void* src, unsigned int dest, unsigned int size);  // GX_LoadTex
    void GX_EndLoadTex();                                                       // GX_EndLoadTex
    void GX_BeginLoadTexPltt();                                                       // GX_BeginLoadTexPltt
    void GX_LoadTexPltt(const void* src, unsigned int dest, unsigned int size);  // GX_LoadTexPltt
    void GX_EndLoadTexPltt();                                                       // GX_EndLoadTexPltt
    unsigned int func_02072cb4(unsigned int size, int is4x4, int opt);         // NNS_GfdAllocTexVram
    unsigned int func_02072ffc(unsigned int size, int is4pltt, int opt);       // NNS_GfdAllocPlttVram
    void DC_PurgeRange(const void* addr, unsigned int count);
}

ARM void slimeRaceResetVramCache()
{
    s_texCacheCount = 0;
    s_plttCacheCount = 0;
}

ARM void slimeRaceFreeVramCache()
{
    int i;
    for (i = 0; i < s_texCacheCount; i++) {
        slimeRaceFreeTexVram(s_texCache[i].key);
    }
    s_texCacheCount = 0;
    for (i = 0; i < s_plttCacheCount; i++) {
        slimeRaceFreePlttVram(s_plttCache[i].key);
    }
    s_plttCacheCount = 0;
}

// sends a texture to VRAM: now, or queued (queue != 0)
ARM int slimeRaceLoadTexVram(unsigned int texKey, const void* data, int queue)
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

ARM int slimeRaceLoadPlttVram(unsigned int plttKey, const void* data, int queue)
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

ARM unsigned int slimeRaceAllocTexVram(unsigned int size)
{
    return func_02072cb4(size, 0, 1);
}

ARM void slimeRaceFreeTexVram(unsigned int texKey)
{
    func_02072d44(texKey);
}

ARM unsigned int slimeRaceAllocPlttVram(unsigned int size)
{
    return func_02072ffc(size, 0, 1);
}

ARM void slimeRaceFreePlttVram(unsigned int plttKey)
{
    func_020730c8(plttKey);
}

// VRAM for a texture kept in main memory (taken once per frame)
ARM unsigned int slimeRaceCacheTexVram(void* data, unsigned int size, int load)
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
        slimeRaceLoadTexVram(key, data, 1);
    }
    return key;
}

ARM unsigned int slimeRaceCachePlttVram(void* data, unsigned int size, int load)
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
        slimeRaceLoadPlttVram(key, data, 1);
    }
    return key;
}

// a 2D projection over the screen for the effects (256x192, depth +-1024)
ARM void slimeRaceSetEffectOrtho()
{
    G3i_OrthoW_(0, 192 * FX32_ONE, 0, 256 * FX32_ONE, -1024 * FX32_ONE, 1024 * FX32_ONE, FX32_ONE, TRUE, NULL);
    G3_StoreMtx(0);
    G3_MtxMode(1);
}

extern "C" {
    void func_020626a0(const VecFx32* vec, const MtxFx43* m, VecFx32* dst);    // MTX_MultVec43
    void func_0206b294(int* x1, int* y1, int* x2, int* y2);                     // NNS_G3dGlbGetViewPort
    void* func_02068a5c(void* file, unsigned int signature);                    // NNS_G2dFindBinaryBlock
}

static inline fx32 Mul32x64c(fx32 v32, s64 v64c)
{
    return (fx32)((v64c * v32 + 0x80000000LL) >> 32);
}

// a place in the 3D view on the screen (x, y in fx32 pixels, z the depth);
// returns -1 when it is outside the view
ARM int slimeRaceWorldToScreen(const VecFx32* pos, fx32* outX, fx32* outY, fx32* outZ)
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
ARM void slimeRaceUnpackCharacter(NNSG2dCharacterData* character)
{
    character->pRawData = (char*)character->pRawData + (unsigned int)character;
}

// NNS_G2dGetUnpackedCharacterData
ARM int slimeRaceGetCharacterData(void* file, void** character)
{
    char* block = (char*)func_02068a5c(file, 0x43484152);       // CHAR
    if (block == NULL) {
        *character = NULL;
        return 0;
    }
    slimeRaceUnpackCharacter((NNSG2dCharacterData*)(block + 8));
    *character = block + 8;
    return 1;
}

ARM void slimeRaceUnpackPalette(NNSG2dPaletteData* palette)
{
    palette->pRawData = (char*)palette->pRawData + (unsigned int)palette;
}

// NNS_G2dGetUnpackedPaletteData
ARM int slimeRaceGetPaletteData(void* file, void** palette)
{
    char* block = (char*)func_02068a5c(file, 0x504c5454);       // PLTT
    if (block == NULL) {
        *palette = NULL;
        return 0;
    }
    slimeRaceUnpackPalette((NNSG2dPaletteData*)(block + 8));
    *palette = block + 8;
    return 1;
}

// course no: its map, model and collision, and a gate (1 for odd courses, else 2)
ARM void slimeRaceLoadCourse(int no)
{
    char path[128];
    unsigned int size;
    int gate;
    sprintf(path, "SlimeRace/map/ev%02d.map", no);
    s_courseMap = slimeRaceLoadFile(path, &size);
    sprintf(path, "SlimeRace/map/ev%02d.nsbmd", no);
    s_courseModel = slimeRaceLoadFile(path, &size);
    sprintf(path, "SlimeRace/map/ev%02d.col", no);
    s_courseColl = slimeRaceLoadFile(path, &size);
    s_course.Setup(s_courseModel, s_courseMap, s_courseColl, (int)*slimeRaceHeap());
    s_course.m_box_test = 1;
    gate = (no & 1) ? 1 : 2;
    sprintf(path, "SlimeRace/map/gate%02d.map", gate);
    s_gateMap = slimeRaceLoadFile(path, &size);
    sprintf(path, "SlimeRace/map/gate%02d.nsbmd", gate);
    s_gateModel = slimeRaceLoadFile(path, &size);
    s_gate.Setup(s_gateModel, s_gateMap, NULL, (int)*slimeRaceHeap());
    s_gate.m_box_test = 1;
}

// a slime's sprite (sheet 401, palette 401 + color)
ARM SlimeRaceSprite* slimeRaceNewSlimeSprite(int color, int unk)
{
    return slimeRaceNewSprite(slimeRaceLoadSheet(401, 401 + color, unk));
}

extern "C" {
    void func_02061fe8(MtxFx43* mtx, fx32 sinVal, fx32 cosVal);                 // MTX_RotX43
}

#define FX_DEG_TO_IDX(deg) ((u16)((0xB60B60B60BLL * (deg) + 0x80000000000LL) >> 44))

// the race camera, following x
ARM void slimeRaceSetCamera(fx32 x, int unused)
{
    u16 idx = FX_DEG_TO_IDX(s_config.unk_14);
    fx32 target;
    fx32 pos;
    s_fovySin = FX_SinIdx(idx);
    s_fovyCos = FX_CosIdx(idx);
    MTX_PerspectiveW(s_fovySin, s_fovyCos, 0x1555, 0xa000, 0xc8000, FX32_ONE, &data_0210cf28.projMtx);
    target = x;
    data_0210cf28.flag &= ~0x50;
    pos = -0x3199;
    if (unkfunc_dqv_ov003_02128714()) {
        pos = 0x80000000;
        target = x - s_state.unk_10;
    }
    // both are kept in [pos, 0x40000]
    if (target > 0x40000) {
        target = 0x40000;
    } else if (target < pos) {
        target = pos;
    }
    if (x > 0x40000) {
        pos = 0x40000;
    } else if (x >= pos) {
        pos = x;
    }
    s_camTarget.z = target;
    s_camPos.y = s_state.unk_0c;
    s_camPos.z = pos + s_config.unk_08;
    data_0210cf28.camPos = s_camPos;
    data_0210cf28.camUp = s_state.camUp;
    data_0210cf28.camTarget = s_camTarget;
    MTX_LookAt(&s_camPos, &s_state.camUp, &s_camTarget, &data_0210cf28.cameraMtx);
    data_0210cf28.flag &= ~0xe8;
}

ARM SlimeRaceSlime* slimeRaceGetSlime(int lane)
{
    if (lane < 0 || lane >= 6) {
        lane = 0;
    }
    return &s_slimes[lane];
}

ARM int slimeRaceGetLane(SlimeRaceSlime* slime)
{
    return slime - s_slimes;
}

ARM void slimeRaceResetIntro()
{
    s_intro.time = 0;
    s_intro.state = 0;
}

ARM void unkfunc_dqv_ov003_02129f1c(fx32 step)
{
    if (s_intro.state != 1) {
        return;
    }
    if (!unkfunc_dqv_ov003_02128714()) {
        return;
    }
    s_intro.time += step;
    if (s_intro.time >= slimeRaceGetAnimFrameCount(4) << FX32_SHIFT) {
        s_intro.state = 2;
    }
}

ARM void unkfunc_dqv_ov003_02129f74()
{
}

// the camera for the other screen: an orthographic view tilted by s_unk924.tilt
ARM void slimeRaceSetSubCamera()
{
    u16 idx;
    MTX_OrthoW(96 * FX32_ONE, -96 * FX32_ONE, -128 * FX32_ONE, 128 * FX32_ONE, -1024 * FX32_ONE, 1024 * FX32_ONE, FX32_ONE, &data_0210cf28.projMtx);
    idx = s_unk924.tilt;
    data_0210cf28.flag &= ~0x50;
    func_02061fe8(&data_0210cf28.cameraMtx, FX_SinIdx(idx), FX_CosIdx(idx));
    if (unkfunc_dqv_ov003_02128714()) {
        data_0210cf28.cameraMtx.m[3][1] = -96 * FX32_ONE;
    } else {
        data_0210cf28.cameraMtx.m[3][1] = 96 * FX32_ONE;
    }
}

int unkfunc_dqv_ov003_0212b594();

int slimeRaceRunTypeField(int no, int type);

// sets the race up: six slimes (five without param 1), their odds per pair
ARM void unkfunc_dqv_ov003_0212a030()
{
    int j;
    int* odds;
    int* p1;
    int* p2;
    int start;
    int spacing;
    int total;
    SlimeRaceSlime* slime;
    int power;
    int runType;
    int odd;
    unkfunc_dqv_ov003_0212b594();
    slimeRaceGetWork()->param.unk_00[4] = 0;
    slimeRaceGetWork()->param.unk_00[5] = 0;
    slimeRaceGetWork()->param.unk_00[6] = 0;
    int* result = &slimeRaceGetWork()->param.unk_00[7];
    for (int i = 0; i < 6; i++) {
        slimeRaceWeights()[i] = 0;
        s_ranks[i] = 0;
        result[i] = -1;
        s_finishTimes[i] = 0;
        slime = slimeRaceGetSlime(i);
        slime->power = 0;
        slime->unk_04 = 0;
        slime->runType = 0;
        slime->stretch = 0;
        slime->action = 0;
        slime->count = 0;
        slime->time = 0;
        slime->x = 0;
        slime->y = 0;
        slime->z = 0;
        slime->sprite = NULL;
        slime->shadow = NULL;
        slime->rank = 0;
        slime->dir = 1;
        slime->turn = 0;
        slime->unk_3c = 0;
    }
    p1 = (int*)slimeRaceGetOdds();
    p2 = (int*)slimeRaceGetBets();
    for (int i = 0; i < 15; i++) {
        *p1++ = 0;
        *p2++ = 0;
    }
    s_raceTime = 0;
    s_slimeCount = 6;
    if (slimeRaceGetWork()->param.unk_00[1] == 0) {
        s_slimeCount = 5;
    }
    start = -0x3333;
    spacing = 0x18f5;
    if (slimeRaceGetWork()->param.unk_00[2] == 1 || slimeRaceGetWork()->param.unk_00[2] == 3) {
        start = -0x34cc;
        spacing = 0x14cc;
    }
    total = 0;
    for (int i = 0; i < s_slimeCount; i++) {
        slime = slimeRaceGetSlime(i);
        power = slimeRaceRand(60, 100);
        runType = slimeRaceRand(1, 8);
        slime->power = power;
        slime->runType = runType;
        int over = power - 58;
        total += slimeRaceWeights()[i] = over * over;
        slime->sprite = slimeRaceNewSlimeSprite(i, 1);
        slime->shadow = slimeRaceNewSlimeSprite(i, 1);
        slime->x = start + i * spacing;
        slime->y = 0;
        slime->z = -0xc000;
        slime->stretch = 1;
    }
    odds = (int*)slimeRaceGetOdds();
    total *= 200;
    for (int i = 0; i < 5; i++) {
        for (j = i + 1; j < 6; j++, odds++) {
            if (slimeRaceWeights()[j] > 0) {
                odd = total / (slimeRaceWeights()[i] + slimeRaceWeights()[j]);
                *odds = odd / 10;
                if (odd % 10 >= 5) {
                    (*odds)++;
                }
                if (*odds < 11) {
                    *odds = 11;
                } else if (*odds > 9999) {
                    *odds = 9999;
                }
            }
        }
    }
    slimeRaceResetEffects();
    slimeRaceLoadCourse(slimeRaceGetWork()->param.unk_00[2] + 1);
    slimeRaceResetIntro();
    slimeRaceSetState(8);
}

// the next action for a phase of the run (0-3), by the slime's run type
ARM int unkfunc_dqv_ov003_0212a328(SlimeRaceSlime* slime, int phase)
{
    int* weights;
    int* actions;
    int count;
    int i;
    int action = 0;
    if (phase >= 0 && phase < 4) {
        weights = (int*)slimeRaceRunTypeField(slime->runType, 1) + phase * 4;
        actions = (int*)slimeRaceRunTypeField(0, 1);
        count = 4;
        if (phase == 0) {
            for (i = 0; i < 3; i++) {
                s_pick.weights[i] = weights[i];
                s_pick.actions[i] = actions[i];
            }
            s_pick.weights[i] = (100 - slime->power) / 2;
            s_pick.actions[i] = 10;
            i++;
            s_pick.weights[i] = 20 - s_pick.weights[i];
            s_pick.actions[i] = 1;
            weights = s_pick.weights;
            actions = s_pick.actions;
            count = 5;
        }
        action = actions[slimeRaceRandWeighted(weights, count)];
    }
    return action;
}

// the terrain under a slime (its collision polygon's id)
ARM u16 slimeRaceGetTerrain(SlimeRaceSlime* slime)
{
    VecFx32 pos;
    pos.x = slime->x;
    pos.y = slime->y;
    pos.z = slime->z;
    return ov003_coll_GetTouchId(s_course.m_coll, &pos, 0x733);
}

int slimeRaceActionField(int no, int type);

int slimeRaceTerrainField(int no, int type);

int slimeRaceEventField(int no, int type);

int unkfunc_dqv_ov003_0212b58c();

// an action the terrain makes the slime take (0 none)
ARM int slimeRaceTerrainAction(SlimeRaceSlime* slime)
{
    int action = 0;
    int terrain = slimeRaceGetTerrain(slime);
    if (terrain != 0) {
        int* weights = (int*)slimeRaceTerrainField(terrain, 1);
        int* actions = (int*)slimeRaceTerrainField(0, 1);
        action = actions[slimeRaceRandWeighted(weights, 2)];
    }
    return action;
}

// an action following the slime's current one, by its power (0 none)
ARM int slimeRaceFollowAction(SlimeRaceSlime* slime)
{
    int action = 0;
    int kind = slimeRaceActionField(slime->action, 1);
    int power = slime->power;
    int i;
    for (i = 1; i < unkfunc_dqv_ov003_0212b58c(); i++) {
        if (kind == slimeRaceEventField(i, 0) && power >= slimeRaceEventField(i, 1)) {
            int* weights = (int*)slimeRaceEventField(i, 2);
            int* actions = (int*)slimeRaceEventField(0, 2);
            action = actions[slimeRaceRandWeighted(weights, 5)];
            break;
        }
    }
    return action;
}

// how long an action lasts
ARM int slimeRaceActionDuration(SlimeRaceSlime* slime, int phase, int action)
{
    int duration = 1;
    switch (phase) {
    case 0:
        if (action == 10) {
            duration = 3;
        }
        break;
    case 1:
    case 2:
    case 3: {
        int kind = slimeRaceActionField(slime->action, 1) - 1;
        if (kind < 0) {
            duration = 1;
        } else {
            int* range = (int*)slimeRaceActionField(action, 7) + kind;
            duration = slimeRaceRand(range[0], range[3]);
        }
        break;
    }
    }
    return duration;
}

ARM int unkfunc_dqv_ov003_0212a5a4(SlimeRaceSlime* slime)
{
    return 0;
}

// the slime's next action and how long it lasts
ARM int slimeRaceNextAction(SlimeRaceSlime* slime, int phase, int* outDuration)
{
    int action = 0;
    int duration = 0;
    int lane = slimeRaceGetLane(slime);
    if (unkfunc_dqv_ov003_0212a5a4(slime)) {
        action = 12;
        duration = 1;
    } else {
        if (phase != 0 && slimeRaceActionField(slime->action, 1) != 0) {
            s_actionCounts.terrain[lane]++;
            action = slimeRaceTerrainAction(slime);
            if (action == 0) {
                action = slimeRaceFollowAction(slime);
            }
            if (action != 0) {
                duration = slimeRaceActionDuration(slime, phase, action);
            }
        }
        if (action != 0 && duration > 0) {
            s_actionCounts.event[lane]++;
        } else {
            action = unkfunc_dqv_ov003_0212a328(slime, phase);
            duration = slimeRaceActionDuration(slime, phase, action);
        }
    }
    if (outDuration != NULL) {
        *outDuration = duration;
    }
    return action;
}

ARM int unkfunc_dqv_ov003_0212a6a8(int kind)
{
    switch (kind) {
    case 1:
        return 0;
    case 4:
        return 1;
    case 5:
        return 2;
    case 6:
        return 3;
    default:
        return 4;
    }
}


// spends the stamina of the last action, sets the next one's cost
ARM void slimeRaceSpendStamina(SlimeRaceSlime* slime, int action)
{
    int power = slime->power - slime->unk_04;
    if (power < 0) {
        power = 0;
    }
    slime->power = power;
    int same = 0;
    if (action == slime->action) {
        same = 1;
    }
    slime->unk_04 = s_fade.staminaCost[same][slimeRaceActionField(action, 1)];
}

// chooses the slime's next action for the stretch of the course it is on
// (DQV reloads slime->stretch for the inner default's call: the call reads it through a
// pointer, which mwcc does not fold with the switch's read of the field)
ARM void unkfunc_dqv_ov003_0212a748(SlimeRaceSlime* slime)
{
    int duration = 1;
    int action = 0;
    int phase;
    switch (slime->action) {
    case 11:
        if ((int)Rand32(&s_rand32, 100) < 25) {
            action = 12;
        }
        break;
    case 10:
        action = 13;
        break;
    default:
        int* stretch = &slime->stretch;
        switch (slime->stretch) {
        case 2:
            action = 2;
            break;
        case 3:
            action = 1;
            break;
        case 7:
            slime->action = 0;
            action = slimeRaceNextAction(slime, 3, NULL);
            break;
        case 8:
            switch (slime->rank) {
            case 1:
                action = 14;
                break;
            case 2:
                action = 15;
                break;
            case 3:
                action = 16;
                break;
            default:
                action = 1;
                break;
            }
            break;
        default:
            phase = unkfunc_dqv_ov003_0212a6a8(*stretch);
            if (phase != 4) {
                action = slimeRaceNextAction(slime, phase, &duration);
                if (phase != 0) {
                    slimeRaceSpendStamina(slime, action);
                }
            }
            break;
        }
        break;
    }
    slime->action = action;
    slime->count = duration;
}

// advances the slime's action when its animation is over
ARM void slimeRaceAdvanceAction(SlimeRaceSlime* slime)
{
    int over = 0;
    if (slime->action == 0) {
        slime->count = 0;
        over = 1;
    } else if (slime->time > slimeRaceGetAnimFrameCount(slimeRaceActionField(slime->action, 8)) << FX32_SHIFT) {
        over = 1;
    }
    if (!over) {
        return;
    }
    slime->time = 0;
    slime->count--;
    slime->unk_3c = 0;
    if (slime->count > 0) {
        return;
    }
    if (slime->turn) {
        slime->turn = 0;
        slime->dir *= -1;
        slime->action = 17;
        slime->count = 1;
        return;
    }
    if (slime->dir < 0) {
        slime->action = 18;
        slime->count = 1;
        return;
    }
    unkfunc_dqv_ov003_0212a748(slime);
}

// the index of a pair of lanes in the odds tables
ARM int slimeRacePairIndex(int a, int b)
{
    int n;
    int i;
    int index;
    if (a > b) {
        int t = a;
        a = b;
        b = t;
    }
    index = 0;
    i = 0;
    n = 5;
    if (a > 0) {
        for (; i < a; i++, n--) {
            index += n;
        }
    }
    return index + (b - a - 1);
}

// the slime passes the line of a stretch; at the end of the seventh it finishes
ARM void slimeRacePassStretch(SlimeRaceSlime* slime, int stretch)
{
    if (stretch > slime->stretch) {
        if (++slime->stretch == 7 && slime->rank == 0) {
            int lane = slimeRaceGetLane(slime);
            int* order = &slimeRaceGetWork()->param.unk_00[7];
            int rank = s_finishCount;
            order[rank] = lane;
            s_finishTimes[rank] = s_raceTime;
            s_finishCount = rank + 1;
            slime->rank = rank + 1;
            if (rank + 1 == 2) {
                int* p1;
                int* p2;
                int index;
                int payout;
                slimeRaceSetState(4);
                s_raceTime = 0;
                p1 = (int*)slimeRaceGetOdds();
                p2 = (int*)slimeRaceGetBets();
                index = slimeRacePairIndex(order[0], order[1]);
                payout = p1[index] * p2[index];
                slimeRaceGetWork()->param.unk_00[5] = payout / 10;
                if (payout % 10 >= 5) {
                    slimeRaceGetWork()->param.unk_00[5]++;
                }
            }
            if (lane == 5) {
                slimeRaceGetWork()->param.unk_00[6] = slimeRaceGetSlime(5)->rank;
            }
        }
    }
    if (slime->stretch != 1) {
        slime->dir = 1;
        slime->turn = 0;
    } else {
        slime->turn = 1;
    }
}

// a line across the course at z = line: crossing it moves the slime to the next stretch
ARM void slimeRaceCheckLine(SlimeRaceSlime* slime, fx32 line, fx32 limit, int stretch)
{
    if (slime->dir >= 0) {
        if (line > slime->z) {
            return;
        }
        if (limit < slime->z) {
            slime->z = limit;
        }
        slimeRacePassStretch(slime, stretch);
    } else {
        if (line < slime->z) {
            return;
        }
        if (limit > slime->z) {
            slime->z = limit;
        }
        slimeRacePassStretch(slime, stretch);
    }
}

// moves the slime while its action's animation is in its moving part, and
// checks the line of the stretch it is on
// (the move along z is its own statement, then its sign by dir, then the add
// to z: with the three in one expression mwcc hoisted the z and dir loads above
// the product; the per-function pragma opt_propagation off pointed at it)
ARM void unkfunc_dqv_ov003_0212ab44(SlimeRaceSlime* slime, fx32 step)
{
    fx32 from = slimeRaceActionField(slime->action, 3);
    fx32 to = slimeRaceActionField(slime->action, 4);
    fx32 line;
    fx32 limit;
    int next;
    fx32 move;
    if (slime->time == 0) {
        return;
    }
    if (from >= slime->time) {
        return;
    }
    if (to < slime->time) {
        return;
    }
    move = FX_Mul(slimeRaceActionField(slime->action, 2), step);
    move *= slime->dir;
    slime->z += move;
    line = 0x7fffffff;
    limit = 0x36000;
    next = 0;
    switch (slime->stretch) {
    case 1:
        next = 1;
        if (slime->dir >= 0) {
            line = -0x9800;
        } else {
            line = -0xc000;
        }
        limit = line;
        break;
    case 2:
    case 3:
        line = -0x3199;
        next = 3;
        limit = line;
        break;
    case 4:
        line = 0xa000;
        next = 5;
        break;
    case 5:
        line = 0x28000;
        next = 6;
        break;
    case 6:
        line = 0x31000;
        next = 7;
        break;
    case 7:
    case 8:
        line = 0x34000;
        next = 8;
        break;
    }
    slimeRaceCheckLine(slime, line, limit, next);
}

// the slimes ordered by how far they are
ARM void slimeRaceRankSlimes()
{
    fx32 z;
    int* ranks = s_ranks;
    int i;
    int j;
    int k;
    for (i = 0; i < s_slimeCount; i++) {
        z = slimeRaceGetSlime(i)->z;
        s_rankZ[i] = z;
        ranks[i] = i;
        for (j = 0; j < i; j++) {
            if (z > s_rankZ[j]) {
                for (k = i; k >= j + 1; k--) {
                    s_rankZ[k] = s_rankZ[k - 1];
                    ranks[k] = ranks[k - 1];
                }
                s_rankZ[j] = z;
                ranks[j] = i;
                break;
            }
        }
    }
}

ARM int unkfunc_dqv_ov003_0212ad20()
{
    int* p = (int*)slimeRaceGetBets();
    int total = 0;
    int i;
    for (i = 0; i < 15; i++) {
        total += p[i];
    }
    return total;
}

// all slimes on stretch?
ARM int slimeRaceAllOnStretch(int stretch)
{
    int i;
    for (i = 0; i < s_slimeCount; i++) {
        if (stretch != slimeRaceGetSlime(i)->stretch) {
            return 0;
        }
    }
    return 1;
}

ARM void unkfunc_dqv_ov003_0212ad9c(int stretch)
{
    int i;
    for (i = 0; i < s_slimeCount; i++) {
        SlimeRaceSlime* slime = slimeRaceGetSlime(i);
        slime->stretch = stretch;
        switch (stretch) {
        case 2:
        case 3:
        case 4:
            slime->action = 0;
            slime->dir = 1;
            slime->turn = 0;
            break;
        }
    }
}

// the start: all slimes at the gate, the fanfare, the gate opens, they run
ARM void slimeRaceUpdateStart()
{
    if (s_intro.state == 0) {
        if (slimeRaceAllOnStretch(3)) {
            s_intro.state = 2;
        }
    } else if (s_intro.state == 2) {
        s_intro.state = 3;
        SoundManager::play(0x35, 15);
        s_raceTime = 0;
    } else if (s_intro.state == 3) {
        if (s_raceTime > 0x104000) {
            s_gate.setEventAnimation(1);
            s_intro.state = 4;
            s_raceTime = 0;
        }
    } else if (s_intro.state == 4) {
        if (s_raceTime > 0x1e000) {
            unkfunc_dqv_ov003_0212ad9c(4);
            s_raceTime = 0;
            slimeRaceSetState(3);
            SoundManager::play(0x1d, 15);
        }
    }
}

// the race's state machine; 1 once the race is over (state 7)
ARM int slimeRaceUpdateState()
{
    switch (slimeRaceGetState()) {
    case 8:
        if (slimeRaceGetWork()->param.unk_00[1] == 1) {
            slimeRaceSetState(1);
        } else {
            slimeRaceSetState(0);
            SoundManager::play(8, 15);
        }
        break;
    case 1: {
        SlimeRaceWork* work = slimeRaceGetWork();
        work->param.unk_00[4] = unkfunc_dqv_ov003_0212ad20();
        s_unk924.unk_10 = 1;
        unkfunc_dqv_ov003_0212ad9c(2);
        slimeRaceSetState(2);
        SoundManager::stop(0x3c);
        break;
    }
    case 2:
        slimeRaceUpdateStart();
        break;
    case 4:
        if (s_raceTime > 0x5a000) {
            slimeRaceSetState(5);
            SoundManager::play(0x36, 15);
        }
        break;
    case 5:
        if (slimeRaceAllOnStretch(8)) {
            slimeRaceSetState(6);
        }
        break;
    case 7:
        return 1;
    }
    return 0;
}

// one frame of the race; 1 once it is over
ARM int slimeRaceFrame(SlimeRaceConfig* config)
{
    int i;
    if (s_paused == 0) {
        unkfunc_dqv_ov003_02129f1c(config->fadeStep);
        if (slimeRaceUpdateState()) {
            return 1;
        }
        for (i = 0; i < s_slimeCount; i++) {
            SlimeRaceSlime* slime = slimeRaceGetSlime(i);
            if (slime->stretch != 0) {
                slimeRaceAdvanceAction(slime);
                unkfunc_dqv_ov003_0212ab44(slime, config->fadeStep);
                slimeRaceRankSlimes();
                if (unkfunc_dqv_ov003_02128714()) {
                    slime->time += config->fadeStep;
                }
            }
        }
        s_raceTime += config->fadeStep;
    }
    s_course.calc();
    s_gate.calc();
    return 0;
}

ARM void unkfunc_dqv_ov003_0212b0b8()
{
}

// the action's effects (dust, splashes) at their frames
ARM void slimeRaceActionEffects(SlimeRaceSlime* slime)
{
    int anim = slimeRaceActionField(slime->action, 8);
    int from = 0;
    int frame = slime->time >> FX32_SHIFT;
    SlimeRaceSprite* sprite = slime->sprite;
    int to = 4;
    int i;
    int* rec;
    if (slimeRaceGetTerrain(slime) == 4) {
        from = 5;
        to = 11;
    }
    for (i = from; i < to; i++) {
        rec = data_ov003_02130b8c[i];
        if (anim == rec[1] && frame >= rec[2] - 2 && slime->unk_3c == rec[4]) {
            slimeRaceStartEffect(rec[0], sprite->x, sprite->y, sprite->z + rec[3], FX32_ONE, 0x30);
            if (rec[2] >= 0) {
                slime->unk_3c++;
            }
            return;
        }
    }
}

// draws the course, the gate, the slimes and the effects
// (the loop's locals live at function scope, anim before i, frame last, and
// the frame is read after the anim fix: that is DQV's register order)
ARM void unkfunc_dqv_ov003_0212b1a0()
{
    int anim;
    int i;
    SlimeRaceSlime* slime;
    SlimeRaceSprite* sprite;
    int frame;
    int stretch = slimeRaceGetSlime(0)->stretch;
    fx32 z = -0x3199;
    if (stretch >= 4) {
        int first = slimeRaceGetWork()->param.unk_00[7];
        SlimeRaceSlime* lead;
        if (first >= 0) {
            lead = slimeRaceGetSlime(first);
        } else {
            lead = slimeRaceGetSlime(s_ranks[0]);
        }
        z = lead->z;
    }
    slimeRaceSetCamera(z, 0);
    if (s_config.unk_04 != 0) {
        MTX_PerspectiveW(s_fovySin, s_fovyCos, 0x1555, 0x14000, 0xc8000, FX32_ONE, &data_0210cf28.projMtx);
        data_0210cf28.flag &= ~0x50;
        s_gate.draw();
        MTX_PerspectiveW(s_fovySin, s_fovyCos, 0x1555, 0xa000, 0xc8000, FX32_ONE, &data_0210cf28.projMtx);
        data_0210cf28.flag &= ~0x50;
        s_course.draw();
    }
    for (i = 0; i < s_slimeCount; i++) {
        slime = slimeRaceGetSlime(i);
        sprite = slime->sprite;
        sprite->x = slime->x;
        sprite->z = slime->z;
        anim = slimeRaceActionField(slime->action, 8);
        if (anim == 0) {
            anim = 6;
        }
        frame = slime->time >> FX32_SHIFT;
        if (anim == 20 && slime->dir > 0) {
            frame = slimeRaceGetAnimFrameCount(anim) - frame;
        }
        slimeRaceSetSpriteAnim(sprite, anim, frame);
        slimeRaceDrawSprite(sprite);
        if (anim == 13) {
            SlimeRaceSprite* shadow = slime->shadow;
            shadow->x = slime->x;
            shadow->z = slime->z;
            slimeRaceSetSpriteAnim(shadow, 22, frame);
            slimeRaceDrawSprite(shadow);
        }
        slimeRaceActionEffects(slime);
    }
    slimeRaceDrawEffects(unkfunc_dqv_ov003_02128714());
    unkfunc_dqv_ov003_0212b0b8();
    slimeRaceSetSubCamera();
    unkfunc_dqv_ov003_02129f74();
}

ARM void slimeRaceEndObjects()
{
    s_course.Final();
    s_gate.Final();
}

ARM int slimeRaceGetState()
{
    return s_state.state;
}

ARM void slimeRaceSetState(int state)
{
    s_state.state = state;
}

ARM void* slimeRaceGetOdds()
{
    return s_oddsBets.odds;
}

ARM void* slimeRaceGetBets()
{
    return s_oddsBets.bets;
}

// a run type's name (type 0) or weights (type 1)
ARM int slimeRaceRunTypeField(int no, int type)
{
    if (no >= 0 && no < 9) {
        SlimeRaceRunType* runType = &s_runTypes[no];
        switch (type) {
        case 0:
            return (int)runType->name;
        case 1:
            return (int)runType->unk_04;
        }
    }
    return -1;
}

// an action's fields
ARM int slimeRaceActionField(int no, int type)
{
    if (no >= 0 && no < 19) {
        SlimeRaceAction* action = &s_actions[no];
        switch (type) {
        case 0:
            return (int)action->name;
        case 1:
            return action->unk_04[0];
        case 2:
            return action->unk_04[1];
        case 3:
            return action->unk_04[2];
        case 4:
            return action->unk_04[3];
        case 7:
            return (int)&action->unk_04[4];
        case 8:
            return data_ov003_021309bc[no];
        }
    }
    return -1;
}

// a terrain's name (type 0) or weights (type 1)
ARM int slimeRaceTerrainField(int no, int type)
{
    if (no >= 0 && no < 7) {
        SlimeRaceTerrain* terrain = &s_terrains[no];
        switch (type) {
        case 0:
            return (int)terrain->name;
        case 1:
            return (int)&terrain->unk_04;
        }
    }
    return -1;
}

// an event: the action that starts it, the power it needs, its weights
ARM int slimeRaceEventField(int no, int type)
{
    if (no >= 0 && no < sizeof(s_events) / sizeof(s_events[0])) {
        SlimeRaceEvent* event = &s_events[no];
        switch (type) {
        case 0:
            return event->action;
        case 1:
            return event->power;
        case 2:
            return (int)event->weights;
        }
    }
    return -1;
}

ARM int unkfunc_dqv_ov003_0212b58c()
{
    return 16;
}

ARM int unkfunc_dqv_ov003_0212b594()
{
    return 0;
}

// a class of eight bytes with an empty constructor (an array of eight is
// built at start-up; nothing else uses it)
SlimeRaceUnk8::SlimeRaceUnk8()
{
}

#define G3D_SIGNATURE(a, b, c, d) ((a) | ((b) << 8) | ((c) << 16) | ((d) << 24))

static inline unsigned int* TexParam(NNSG3dResTex* tex, int i)
{
    NNSG3dResDictEntryHeader* hdr = (NNSG3dResDictEntryHeader*)((unsigned char*)&tex->dict + tex->dict.ofsEntry);
    return (unsigned int*)(hdr->data + hdr->sizeUnit * i);
}

// NNS_G3dResDefaultSetup, changed: each texture of the file gets its own
// VRAM block (so the race's textures can be freed one by one)
// (the entry's parameter pointer is a loop local kept across the load call; the
// four scalars sit on the stack in declaration order; the animation cases come
// after the model and texture cases, which puts their exit last)
ARM int unkfunc_dqv_ov003_0212b5a0(void* res)
{
    unsigned int keys[256];
    unsigned int texSize;
    unsigned int plttSize;
    int ok;
    int texKey;
    NNSG3dResTex* tex;
    int plttKey;
    unsigned int i;
    switch (*(unsigned int*)res) {
    case G3D_SIGNATURE('B', 'M', 'D', '0'):
    case G3D_SIGNATURE('B', 'T', 'X', '0'):
        ok = TRUE;
        texKey = 0;
        tex = func_0206e8d0(res);
        if (tex != NULL) {
            texSize = func_0206a600(tex);
            plttSize = func_0206a71c(tex);
            GX_BeginLoadTex();
            for (i = 0; i < tex->dict.numEntry; i++) {
                unsigned int* param = TexParam(tex, i);
                unsigned int ofs;
                unsigned int end;
                unsigned int size;
                if (i == tex->dict.numEntry - 1) {
                    ofs = (*param & 0xffff) << 3;
                    end = texSize;
                } else {
                    ofs = (*param & 0xffff) << 3;
                    end = (*TexParam(tex, i + 1) & 0xffff) << 3;
                }
                size = end - ofs;
                texKey = (*data_020c403c)(size, 0, 0);
                keys[i] = texKey;
                GX_LoadTex((unsigned char*)tex + tex->texInfo.ofsTex + ofs, (texKey & 0xffff) << 3, size);
                *param = (*param & 0xffff0000) | (texKey & 0xffff);
            }
            GX_EndLoadTex();
            if (plttSize != 0) {
                plttKey = (*data_020c4044)(plttSize, tex->tex4x4Info.flag & 0x8000, 0);
                if (plttKey == 0) {
                    ok = FALSE;
                }
            } else {
                plttKey = 0;
            }
            if (!ok) {
                (*data_020c4048)(plttKey);
                (*data_020c4040)(0);
                (*data_020c4040)(texKey);
                return FALSE;
            }
            tex->texInfo.flag |= 1;
            tex->texInfo.vramKey = 0;
            func_0206a728(tex, plttKey);
            func_0206a730(tex, TRUE);
        }
        if (*(unsigned int*)res == G3D_SIGNATURE('B', 'M', 'D', '0')) {
            NNSG3dResMdlSet* mdlSet = func_0206e8c0(res);
            if (tex != NULL) {
                func_0206abb4(mdlSet, tex);
                for (i = 0; i < tex->dict.numEntry; i++) {
                    *TexParam(tex, i) = keys[i];
                }
            }
        }
        return TRUE;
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

// NNS_G3dResDefaultRelease, changed to match: frees each texture's block
ARM void slimeRaceReleaseResource(void* res, NNSG3dResTex* tex)
{
    int plttKey;
    int texKey;
    int tex4x4Key;
    unsigned int i;
    switch (*(unsigned int*)res) {
    case G3D_SIGNATURE('B', 'C', 'A', '0'):
    case G3D_SIGNATURE('B', 'V', 'A', '0'):
    case G3D_SIGNATURE('B', 'M', 'A', '0'):
    case G3D_SIGNATURE('B', 'T', 'P', '0'):
    case G3D_SIGNATURE('B', 'T', 'A', '0'):
    case G3D_SIGNATURE('B', 'T', 'X', '0'):
        break;
    case G3D_SIGNATURE('B', 'M', 'D', '0'): {
        NNSG3dResMdlSet* mdlSet = func_0206e8c0(res);
        if (func_0206e8d0(res) != NULL) {
            func_0206ac24(mdlSet);
        }
        break;
    }
    }
    if (tex == NULL) {
        return;
    }
    plttKey = func_0206a780(tex);
    func_0206a6e4(tex, &texKey, &tex4x4Key);
    if (plttKey != 0) {
        (*data_020c4048)(plttKey);
    }
    if (tex4x4Key != 0) {
        (*data_020c4040)(tex4x4Key);
    }
    for (i = 0; i < tex->dict.numEntry; i++) {
        (*data_020c4040)(*TexParam(tex, i));
    }
}
