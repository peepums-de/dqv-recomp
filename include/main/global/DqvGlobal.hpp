#pragma once
#include <globaldefs.h>

// Dragon Quest V: the game's global state (src/main/global/DqvGlobal.cpp; DQIV's
// Global with maps by number): which part runs next, the fades, the map
#include "main/dss/DssUtils.hpp"
#include "main/data/DataObject.hpp"
struct DqvGlobal {
    int currentGamePart_;                       // 0x00  the part a battle returns to
    int fieldType_;                             // 0x04  (0: the world map, 1: snow, 3: the dark world)
    int nextFieldType_;                         // 0x08  (FieldSystem::initialize takes it)
    int mapType_;                               // 0x0C  from the map's number (updateMapType)
    int prevMapType_;                           // 0x10
    int minigame_;                              // 0x14  (0 poker, else slots)
    int gameStatus_;                            // 0x18
    int openingScene_;                          // 0x1C  0 staff, 1 logo, 2 petals, 3 the end
    int ranarutaFlag_;                          // 0x20
    int unk_024[2];                             // 0x24
    int partChangeFlag_;                        // 0x2C  (BattleSystem2::terminate clears it)
    int unk_030[6];                             // 0x30
    int unk_048;                                // 0x48  1 after parts 9 and 10 start
    int unk_04c;                                // 0x4C
    dss::Fix32Vector3 arenaPosition_;           // 0x50  where a battle in an arena returns to
    short arenaDirection_;                      // 0x5C
    int arenaFlag_;                             // 0x60
    int arenaMapNo_;                            // 0x64
    int prevMapNo_;                             // 0x68
    int mapNo_;                                 // 0x6C  the map's number
    char prevMapName_[32];                      // 0x70
    char nextMapName_[32];                      // 0x90
    char battleMapName_[32];                    // 0xB0
    int unk_0d0[2];                             // 0xD0

    DqvGlobal();
    ~DqvGlobal();
    void initialize();
    void startGame();                           // the adventure log menu (part 3)
    void startFirstTown();
    void startDebugTown();                      // the first Load menu's cancel (DQIV: startDebugTown)
    void startTown(int mapNo);
    void startTown(const char* name);
    void unkfunc_dqv_02009c3c();                // part 7
    void unkfunc_dqv_02009c70();                // part 9
    void unkfunc_dqv_02009cac();                // part 10
    void unkfunc_dqv_02009ce8();                // part 8
    void unkfunc_dqv_02009d1c();                // part 22
    void setMinigame(int type);
    int getMinigame();
    void setOpeningScene(int scene);
    int getOpeningScene();
    void setGameStatus(int status);
    int getGameStatus();
    void setRanarutaFlag(int flag);
    int getRanarutaFlag();
    char* getMapName();
    int getMapNo() { return mapNo_; }           // inline (no copy in the ROM): checkTownMapLink compares the record against it
    void setMapName(int mapNo);
    void getMapNameOf(char* dst, int mapNo);
    int mapNoOf(const char* name);
    bool isAreaChange();
    int getFieldType();
    void startField();
    void acceptBattle();
    void directStartBattle();
    void endBattle(int wipeout);
    void setArenaReturn(int mapNo, const dss::Fix32Vector3& pos, short direction);
    void startTitle();                          // after the staff credits (opening scene 1)
    void startStaffRoll();                      // opening scene 0
    void startEndingPetals();                   // opening scene 2
    void startTheEnd();                         // opening scene 3
    void startLogo();
    bool isNextPart(int part);
    void fadeOutBlack(int frames, int brightness);
    void fadeOutWhite(int frames, int brightness);
    void fadeInBlack(int frames);
    void fadeInWhite(int frames);
    void fadeIn(int frames);
    void updateMapType();
    void unkfunc_dqv_0200a254();
    void unkfunc_dqv_0200a280();
    int unkfunc_dqv_0200a298();
};
extern DqvGlobal data_0209d6cc;

// DQV: more town state (DQIV kept encountMapUid_ in g_Stage)
struct DqvTownState {
    int unk_00[4];                              // 0x00  kept by the save
    dss::Fix32Vector3 idoLinkPos_;              // 0x10  (DQIV: g_Stage.idoLink_.pos_)
    int unk_1c;
    short idoLinkDirIdx_;                       // 0x20  (DQIV: ...dirIdx_)
    short unk_22;
    int idoLinkIn_;                             // 0x24  (DQIV: g_Stage.idoLink_.data_.link_.inFlag_)
    int idoLinkOut_;                            // 0x28  (DQIV: ...outFlag_)
    int ruraFlag_;                              // 0x2C  (DQIV: g_Stage.ruraFlag_; the world map then names no exit)
    int unk_30[2];
    int menuTalk_;                              // 0x38  (DQIV: g_Stage.menuTalk_)
    int menuSearch_;                            // 0x3C  (DQIV: g_Stage.menuSearch_)
    int shipEncount_;                           // 0x40  (DQIV: g_Stage.idoLink_.data_.link_.shipEncount_)
    int unk_44;                                 // 0x44  1: no doors or ropes (DQIV: ...encount_), TownStageManager::initialize
    int encountMapUid_;                         // 0x48
    int ropeLink_;                              // 0x4C  1: the rope's top, 2: its bottom
    int returnBookFlag_;                        // 0x50  1: back from the monster book (DQIV: g_Stage.returnBookFlag_)
    int unk_54;                                 // 0x54  1 after a church save is loaded
    int unk_58;
    int profileBank_;                           // 0x5C  (DQIV: g_Stage.profileBank_)
    int saveType_;                              // 0x60  the loaded save's
    int unk_64[5];
    int unk_78;                                 // 0x78  1 when DqvMapSweep warps
    int unk_7c;                                 // 0x7C  (the world map's FieldSystem::terminate: 1)
};
extern DqvTownState data_020d4678;
extern dss::Fix32Vector3 data_020d4608[2];      // DQV: the world map's two ships' places (a church sets them after
                                                //   a wipe-out: ov001's DqvTownTrigger0212c004, from VehiclesData)
extern dss::Fix32Vector3 data_020d4620;         // DQV: where the sky castle landed (ov005 DqvFieldAction0212999c)
extern dss::Fix32Vector3 data_020d462c;         // DQV: a second place set with it (a town script command)
extern dss::Fix32Vector3 data_020d4638;         // DQV: the player's place kept for the town map (DQIV: g_Stage.overviewTempPosition_)

// DQV: at 0x020D4718, flags the menus and the opening use
// DQV: src/main/global/DqvMenuBg.cpp (main 0x02032550-0x02032718)
struct DqvMenuBg {
    DqvMenuBg();
    ~DqvMenuBg();
    void initialize();                          // 0x02032560 (DqvGlobal::initialize)
    void unkfunc_dqv_020326dc(int a);           // unk_04, and HaveStatus::unk_flag_ and the shop table by it
    int isMedalExplained();                     // 0x0203261C (TownFurnitureItem: the first mini medal)
    void setMedalExplained(int flag);           // 0x02032604
    int isUseBank();                            // 0x020325A4: the bank has been explained (DQIV: g_Story)
    void setUseBank(int flag);                  // 0x0203258C
    void unkfunc_dqv_020325dc(int flag);        // the lottery gave item 0xFD
    int unkfunc_dqv_020325cc();                 // the monster keeper has explained (ov032)
    int unkfunc_dqv_020325f4();                 // 1: shops sell at 80% (ov027)
    void unkfunc_dqv_020325b4(int flag);
    void unkfunc_dqv_0203262c(int index, int flag); // the flags unkfunc_dqv_0203268c reads (1 also clears 0's)
    int unkfunc_dqv_0203268c(int index);        // 0x0203268C: a flag (3 hides the world map's sky castle)
    dss::BitFlag<unsigned int> flag_;           // 0x00
    int unk_04;                                 // 0x04  the save's CHAPTER
    short unk_08[9];                            // 0x08
    short unk_1a[3];                            // 0x1A  DQV: the first three monsters in the party (-1 none; a script command)
};
extern DqvMenuBg data_020d4718;

// DQV: a set of flags at 0x020D432C (the keys among them: 0xA4, 0x171, 0x1A6)
#include "main/status/GameFlag.hpp"
extern status::GameFlag data_020d432c;
extern status::GameFlag data_020d42ac;          // cleared after a wipeout unless 0x020D432C's 0x140 (DQIV: g_LocalFlag)
extern status::GameFlag data_020d43ac;          // cleared after a wipeout or an arena battle (DQIV: g_GlobalFlag)

void unkfunc_dqv_0203e4b4(int a);               // DqvGlobal::initialize
void initializeStatus();                    // DqvGlobal::initialize
int unkfunc_dqv_02086e24();
void unkfunc_dqv_02034674();                    // the world map's FieldSystem::initialize, data_020d4718's unk_04 2 or 3
void unkfunc_dqv_02034284(int a);               // TownSystem::initialize (data_020d4718's unk_04 1 on map 0x82, or 2 or 3)
void unkfunc_dqv_02034924();                    // the world map's FieldSystem::terminate

// DQV: at 0x020A10F8 (the opening starts the game with it): DQIV's
// cmn::ExtraMapLink (src/main/global/DqvGameStart.cpp, main
// 0x0201357C-0x02014104) with map numbers for map names
struct DqvMapLinkData {                         // DQIV: cmn::MAP_LINK_DATA
    int nowId;                                  // 0x00
    int nextId;                                 // 0x04
    dss::Fix32Vector3 offsetData;               // 0x08
    int fieldType;                              // 0x14
    int type;                                   // 0x18  cmn::LINK_TYPE
    int nowMapNo;                               // 0x1C  (0: any map)
    int nextMapNo;                              // 0x20
};
struct DqvRectLinkData {                        // DQIV: cmn::RECT_LINK_DATA
    int type;                                   // 0x00
    int nowId;                                  // 0x04
    int nextId;                                 // 0x08
    int nextMapNo;                              // 0x0C
    dss::Fix32Vector3 pos[3];                   // 0x10  (pos[3], the next record's pos[0], is read as DQIV did)
};
struct DqvExitLoop {                            // DQV: an exit that leads back into the map
    int exitIndex;                              // 0x00
    int townExit;                               // 0x04
    int mapNo;                                  // 0x08
};
struct DqvGameStart {
    int mapLinkDataCount_;                      // 0x000
    int rectLinkCount_;                         // 0x004
    DqvMapLinkData mapLinkData_[10];            // 0x008
    DqvRectLinkData rectLinkData_[5];           // 0x170
    DqvExitLoop exitLoop_[8];                   // 0x274
    int extraLinkNo_;                           // 0x2D4
    int extraLink_;                             // 0x2D8
    int nextId_;                                // 0x2DC
    dss::Fix32Vector3 offset_;                  // 0x2E0
    dss::Fix32Vector3 extraPos_;                // 0x2EC
    short extraIdx_;                            // 0x2F8
    int offsetFlag_;                            // 0x2FC
    int ruraFlag_;                              // 0x300  DQV: 1 when the town's menu action 9 starts a Rura
    dss::Fix32Vector3 posTopLeft_;              // 0x304
    dss::Fix32Vector3 posBottomRight_;          // 0x310

    void setExtraLinkTown(int a, void* b, int c);   // DQIV: setExtraLinkTown
    void setTownINN();                // after a night at the inn (DQIV: g_extraMapLink.setTownINN)
    void setMonstarBookLink();                // leaving the monster book (DQIV: g_extraMapLink.setMonstarBookLink)
    bool checkExtraTownPos(dss::Fix32Vector3* pos, short* dirIdx);  // TownFallAction::setup: the player's place (DQIV: checkExtraTownPos)
    void setExtraFieldPos(dss::Fix32Vector3* pos, short* dirIdx);  // the world map's player manager setup (DQIV: setExtraFieldPos)
    int checkFieldLink(int symbol);       // the world map's symbol entered: 3 an exit, 4 wait (DQIV: checkFieldLink)
    int checkFieldRectLinkNo(dss::Fix32Vector3& pos);   // -1: off the link area the player stood in (DQIV: checkFieldRectLinkNo)
    int checkFieldRectLinkByType(dss::Fix32Vector3& pos, int type);   // a link area's map (0 none) (DQIV: checkFieldRectLinkByType)
    int unkfunc_dqv_020140f8(int symbol);       // the symbol is a travel door
    void setExtraLinkFieldAbsPos(int fieldType, dss::Fix32Vector3* pos, int a);   // a save on the world map (DQIV: setExtraLinkFieldAbsPos)
    int getFieldTypeBySurface(int symbol);       // the world map's field type at a symbol (DQIV: g_extraMapLink.getFieldTypeBySurface)
    int getFieldTypeBySymbol(int symbol);       // DQIV: getFieldTypeBySymbol
    void eraseSurface(int surfaceId, int type, int mapNo);  // DQIV: eraseSurface
    int startExitLoop(int exitIndex);    // an exit that loops back (DQIV: g_extraMapLink.startExitLoop)
    int checkTownMapLink(int exitIndex);    // 4: wait, else whether it starts a link (DQIV: g_extraMapLink.checkTownMapLink)
    int checkEraseSymbolNo(int uid);          // 0x02013DB4: the world map symbol is erased (DQIV: g_extraMapLink.checkEraseSymbolNo)
    void setLinkData(int nowId, int nextId, int type, int nowMapNo, int nextMapNo);  // 0x02013868 (DQIV: g_extraMapLink.setLinkData)
    void setLinkDataOffset(int nowId, int nextId, int type, int nowMapNo, int nextMapNo, dss::Fix32Vector3& offset);  // DQIV: setLinkData with an offset
    void unkfunc_dqv_0201403c(int index, int nowId, int nextId, int type, int nowMapNo, int nextMapNo, dss::Fix32Vector3& offset);  // DQIV: setData
    void setRuraLink();                // 0x02013E1C (DQIV: g_extraMapLink.setRuraLink)
    void setup();                // the world map's stage part starts (DQIV: setup)
    void setRanaLink();                // after the world map's Ranaruta (DQIV: setRanaLink)
    void setExtraExitTown(int a, int b);    // after the world map's travel door effect (DQIV: setExtraExitTown)
    void setExtraExitField(int mapNo, dss::Fix32Vector3* pos);  // after the town's Riremito (DQIV: setExtraExitField)
    void unkfunc_dqv_020140d8(int exitIndex);   // a town's travel door to exits 300 on (& 0xFFF)
};
extern DqvGameStart data_020a10f8;
extern int data_020a13f8;                       // data_020a10f8.ruraFlag_ (an alias: config/eur/aliases.txt)

#include "main/profile/Profile.hpp"

#include "main/status/StageStatus.hpp"

// DQV: stage flags at 0x020D4478 (DQIV kept them in g_Stage: the parchment
// map's symbols and veil, the furniture, door and break flags, the time, the
// fall flag, the town camera's angle; src/main/global/DqvStageFlags.cpp, main
// 0x02031954-0x02032550)
struct DqvStageFlags {
    status::StageFlaguchar symbolFlag_[16];     // 0x000
    status::StageFlagushort mapVeil_[16];       // 0x010
    status::StageFlaguchar furnFlag_[128];      // 0x030
    status::StageFlaguchar openFlag_[32];       // 0x0B0
    status::StageFlaguchar breakFlag_[32];      // 0x0D0
    dss::Fix32Vector3 unk_0f0[10];              // 0x0F0  saved with the flags
    int unk_dqv_168[10];                        // 0x168  DQV: all set to 1 in some towns (DqvTownUnk02152b9c::initialize)
    dss::Fix32Vector3 unk_190[2];               // 0x190  vehicle record 10's place
    dss::Fix32Vector3 unk_1a8;                  // 0x1A8
    dss::Fix32Vector3 unk_1b4;                  // 0x1B4  the church place before unk_1c0
    dss::Fix32Vector3 unk_1c0;                  // 0x1C0
    int timeZone_;                              // 0x1CC  0-2 day, 3 evening, 4 night
    unsigned short worldTime_;                  // 0x1D0
    int unk_1d4;                                // 0x1D4  the church a wipe-out restarts at (MapChurchData)
    int unk_1d8;                                // 0x1D8  the church a church save restarts at
    int unk_1dc;
    unsigned char unk_1e0[3][3];                // 0x1E0  DQV: a 3x3 board of pieces 0-8 (unkfunc_dqv_02032400)
    int unk_1ec;                                // 0x1EC
    int unk_1f0;                                // 0x1F0
    int unk_1f4;                                // 0x1F4  the world map's exit (part 4)
    int unk_1f8;                                // 0x1F8
    int unk_1fc;                                // 0x1FC
    int unk_200[4];                             // 0x200  (data_020d4678) the switches and goals of a cart town
    dss::Fix32Vector3 unk_210;                  // 0x210
    int unk_21c;
    int unk_220;
    int unk_224;                                // 0x224
    int unk_228;                                // 0x228
    int unk_22c;                                // 0x22C  DQIV: g_Stage's rura flag
    int unk_230;                                // 0x230  before the world map's Rura from town
    int fallFlag_;                              // 0x234
    int unk_238;
    int unk_23c;
    int unk_240;                                // 0x240
    int unk_244;                                // 0x244
    int unk_248;                                // 0x248
    int unk_24c;                                // 0x24C
    int unk_250;
    int unk_254;
    int unk_258;                                // 0x258
    int unk_25c;
    int unk_260;
    short unk_dqv_264[9];                       // 0x264  DQV: the members a script command puts back in the party (0x0202C8BC)
    int unk_278;
    int unk_27c;
    int unk_280;
    int unk_284;                                // 0x284
    int unk_288;                                // 0x288
    status::StageVector3short backupCameraAngle_;   // 0x28C

    ~DqvStageFlags() {}
    void initialize();                          // 0x02031954 (DqvGlobal::initialize)
    void setMapVeil(int flag);
    void initSymbolFlag();
    void initFurnFlag();
    void initPuzzle();                          // the board's start (unk_1e0)
    void unkfunc_dqv_02031e58();                // after a battle in an arena (DQIV: initDoorOpenFlag)
    void unkfunc_dqv_02031ec4();                // leaving a town (TownSystem::terminate; DQIV: initFurnBreakFlag)
    void unkfunc_dqv_02032078();                // after a wipeout (DQIV: g_Stage.restartChurch)
    void unkfunc_dqv_020324c4();                // after a wipeout (DQIV: g_Stage.playerClearFlag)
    void unkfunc_dqv_02032440(int flag);        // TownActionRura::startCheck (DQIV: g_Stage.setRuraFlag(2))
    int unkfunc_dqv_0203247c();                 // TownActionRura::update, as it lands
    void setFallFlag(int flag);                 // 0x02032484
    void unkfunc_dqv_02032474(int fieldType);   // 0x02032474 (+0x230): before the world map's Rura from town
    int getFallFlag();                          // 0x0203248C
    int getTimeZone();                          // 0x02031F34 (+0x1CC): 0-2 day, 3 evening, 4 night
    void setWorldTime(int time);                // 0x02031F3C: the time, then its zone from the table
    int getWorldTime();                         // 0x02031F54
    int isMapVeil(int x, int y);                // 0x02031CC8: the parchment map's square still veiled
    void unkfunc_dqv_02031c90(int x, int y, int a);   // the world map's player at (x, y) (256-pixel blocks)
    // DQIV's g_Stage furniture flags (by a record's flagIndex, openIndex, furnIndex)
    void setFurnFlag(int index);                // 0x02031D44
    bool getFurnFlag(int index);                // 0x02031D6C
    void removeFurnFlag(int index);             // 0x02031D9C
    void setDoorOpenFlag(int index);            // 0x02031DD8
    void removeDoorOpenFlag(int index);         // 0x02031E00
    bool getDoorOpenFlag(int index);            // 0x02031E28
    void setFurnBreakFlag(int index);           // 0x02031E6C
    int getFurnBreakFlag(int index);            // 0x02031E94
    int getSymbolFlag(int index);               // 0x02031D08: the parchment map shows this place
    void setSymbolFlag(int index);              // 0x02031CE0
    void unkfunc_dqv_02031af8(int saveType, profile::PROFILE_STATE* data);   // into the save
    void unkfunc_dqv_02031bb0(int saveType, profile::PROFILE_STATE* data);   // from the save
    void unkfunc_dqv_02031ed8(int zone);        // the time zone
    int unkfunc_dqv_02031f2c();                 // the inn greets differently when 2
    void unkfunc_dqv_02031f5c(unsigned short mapNo);    // the map a church save restarts on
    void unkfunc_dqv_020322e4();                // a church save loaded
    unsigned char unkfunc_dqv_02032400(int x, int y);
    void unkfunc_dqv_02032410(int v, int x, int y);
    void unkfunc_dqv_02032438(int v);
    void unkfunc_dqv_02032424(int exitIndex);   // leaving the world map for part 4 (DQIV: g_Stage.setRanaMap)
    void unkfunc_dqv_02032504();                // after the save took the place
    void unkfunc_dqv_02032544();                // after the place was loaded
    void pushCameraAngle(dss::Vector3short angle);  // 0x02032494: the town camera's angle kept
    dss::Vector3short* popCameraAngle();        // 0x020324BC
};
extern DqvStageFlags data_020d4478;
extern int data_020d445c;                       // DQV: set to 2 by a script command (0x0202C8BC); StageStatus reads it

// DQV: not named yet (the debug page shows Fe, Fu, Be and Pe; an ov001 town
// check compares pe_ through HaveEquipment::getAbsoluteValue)
struct DqvMuseum020f2dd8 {
    unsigned char unk_00[0x4c];
    int unk_4c;
    int fe_;                                    // 0x50
    int fu_;                                    // 0x54
    int be_;                                    // 0x58
    int pe_;                                    // 0x5C
};
extern DqvMuseum020f2dd8 data_020f2dd8;

// the sugoroku board (ov001 0x0214BAA8, a singleton): ov000/town/DqvTownUnk0214baa8.hpp
struct DqvTownUnk0214baa8;

// DQV: not named yet (TownFallAction::execute counts its 0x20 down)
struct DqvUnk020de37c {
    int unk_00;                                 // 0x00 (the sugoroku board menu's choice)
    int unk_04;                                 // 0x04 (the town the board was entered from: its map)
    int unk_08;                                 // 0x08 (and the square)
    int unk_0c;                                 // 0x0C
    int unk_10;                                 // 0x10 (the board's way out: DqvGameStart's map)
    int unk_14;                                 // 0x14 (and the square to come back to)
    int unk_18;                                 // 0x18 (the board's map when it was left)
    int unk_1c;                                 // 0x1C (and the square)
    int unk_20;                                 // 0x20 (the steps left)
    int unk_24;                                 // 0x24
};
extern DqvUnk020de37c data_020de37c;
DqvTownUnk0214baa8* unkfunc_dqv_0214baa8();

// DQV: not named yet (ov001 0x02152B9C, a singleton holding the town's stage)
#include "ov000/town/DqvTownUnk02152b9c.hpp"

void unkfunc_dqv_02018eac();                    // the travel door's overlay
void unkfunc_dqv_02018e6c(int a);


// DQV (ov005): the world map's player manager (DqvFieldUnk02130e54) and its parts
#include "ov005/fld/DqvFieldPlayerManager.hpp"

// DQV ov018/ov019/ov020 (the same address in each): the screen effects' tile buffer
#ifdef DQ5_PC  // the loaded overlay's (pc/game/OverlayEntry_pc.cpp)
void* pc_ov018_ov019_ov020_0216f200();
#define unkfunc_dqv_ov018_0216f200 pc_ov018_ov019_ov020_0216f200
#else
void* unkfunc_dqv_ov018_0216f200();
#endif

// DQV: the battle's data tables at 0x020D3D40 (ExcelParamBis loads them for
// a battle and frees them after; DQIV filled status::excelParam). The
// container is a DataObject (src/main/data/DqvBattleTables.cpp).
struct DqvBattleTables {
    DataObject data_;                           // 0x00  infocontainer.dat, the tables' archive
    // the grids main's 0x02036CEC and the six after it read (the world map's:
    // ov005 0x02134CD8 sets them)
    const unsigned char* unk_10;                // 0x10  (main 0x02036D34)
    const unsigned char* unk_14;                // 0x14  (0x02036D4C)
    const unsigned char* unk_18;                // 0x18  (0x02036CEC)
    const unsigned char* unk_1c;                // 0x1C  (0x02036D04)
    const unsigned char* unk_20;                // 0x20  (0x02036D1C)
    const unsigned char* unk_24;                // 0x24  (0x02036D64)
    const unsigned char* unk_28;                // 0x28  (0x02036D7C)
    DqvBattleTables();
    ~DqvBattleTables();
    int unkfunc_dqv_02030e5c(int index);         // the word at index (0xC8-0xCB: the party talk tables' archive)
    void unkfunc_dqv_02134cd8();                 // ov005: the world map's tables (FieldSystem::initialize)
    void unkfunc_dqv_0214e1a4();                 // ov001: loads the town's level data tables (TownSystem::initialize)
    void unkfunc_dqv_0214e1c8();                 // ov001: frees them (TownSystem::initialize and terminate)
    void unkfunc_dqv_02134d14();                 // ov005: empty (FieldSystem::terminate)
};
extern DqvBattleTables data_020d3d40;

// DQV: not named yet (BattleSystem2::initialize resets it)
// DQV: a jingle over the music (src/main/global/DqvUnk020c3d30.cpp, main 0x0203092C-0x02030B24)
struct DqvUnk020c3d30 {
    int unk_00;                                 // 0x00  1: the jingle plays at once (and the BGM stops after it)
    int unk_04;                                 // 0x04  SoundManager::restart_ for the music after it
    int unk_08;                                 // 0x08  the jingle (1-19)
    int unk_0c;                                 // 0x0C  its sound
    int unk_10;                                 // 0x10  the frame it starts on
    int unk_14;                                 // 0x14  its length in frames
    int unk_18;                                 // 0x18  the frame count (-1: idle)
    int unk_1c;                                 // 0x1C  the music before it
    int unk_20;                                 // 0x20: 1 while unkfunc_dqv_02030a84 should run

    void reset();                               // 0x0203092C
    void unkfunc_dqv_02030944(int sound, int a); // a jingle (the inn's: 4, 0x12)
    void unkfunc_dqv_02030a84();                // counts frames, plays a sound, stops the BGM
    void unkfunc_dqv_02030b04(int a);           // before a jingle (the church: 10)
};
extern DqvUnk020c3d30 data_020c3d30;

void unkfunc_dqv_02033ec4();                    // ov001's action 15 as the white fade comes back
void unkfunc_dqv_02034660();                    // four values at 0x02096A1C set to -1 (BattleSystem2::initialize)

#include "main/global/DqvUnk020ef330.hpp"       // DqvUnk020ef2f0 data_020ef2f0

// DQV: 0x020D9AF0 is window::ShopMenuControl data_020d9af0 (main/window/ShopMenuControl.hpp):
// the world map's triggers ask for screens through it too

// DQV: what the world map's triggers start (main 0x020443C0-0x0204454C)
void unkfunc_dqv_020443c0();
void unkfunc_dqv_020443d4();
void unkfunc_dqv_020443f4();
void unkfunc_dqv_02044408();
void unkfunc_dqv_0204441c();
void unkfunc_dqv_02044430();
void unkfunc_dqv_0204443c();
void unkfunc_dqv_02044450();
void unkfunc_dqv_02044464();
void unkfunc_dqv_02044484();
void unkfunc_dqv_020444b0();
void unkfunc_dqv_020444bc();
void unkfunc_dqv_020444dc();
void unkfunc_dqv_020444f4();
void unkfunc_dqv_02044508();
void unkfunc_dqv_02044514();
void unkfunc_dqv_02044520();
void unkfunc_dqv_0204454c();
void unkfunc_dqv_020444e8();
// DQV: what the town's triggers start (main 0x020445B0-0x020449F4)
void unkfunc_dqv_020445b0();
void unkfunc_dqv_020445d0();
void unkfunc_dqv_020445fc();
void unkfunc_dqv_020446b0();
void unkfunc_dqv_02044710();
void unkfunc_dqv_02044818();
void unkfunc_dqv_02044838();
void unkfunc_dqv_02044880();
void unkfunc_dqv_020448a0();
void unkfunc_dqv_020448b4();
void unkfunc_dqv_020448f4();
void unkfunc_dqv_0204493c();
void unkfunc_dqv_02044998();
void unkfunc_dqv_020449ac();
void unkfunc_dqv_020449c0();
void unkfunc_dqv_020449d4();
void unkfunc_dqv_02044a14();
void unkfunc_dqv_0204461c();
void unkfunc_dqv_0204463c();
void unkfunc_dqv_02044670();
void unkfunc_dqv_02044690();
void unkfunc_dqv_020446d0();
void unkfunc_dqv_020446f0();
void unkfunc_dqv_02044730();
void unkfunc_dqv_02044770();
void unkfunc_dqv_020447b0();
void unkfunc_dqv_02044804();
void unkfunc_dqv_020449f4();
void unkfunc_dqv_02044a34();
void unkfunc_dqv_02044a90();
void unkfunc_dqv_02044ae4();
// DQV: the parts both groups first switch off (0x02044560: the world map's, 0x02044AF8: the town's)
void unkfunc_dqv_02044560();
void unkfunc_dqv_02044af8();

#include "ov000/town/DqvTownUnk0214baa8.hpp"
