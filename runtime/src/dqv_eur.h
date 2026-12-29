// Addresses in Dragon Quest V (EUR, YV5P), from config/eur/arm9/symbols.txt.
#pragma once
#include "rt.h"

namespace dqv {
constexpr u32 ENTRY = 0x02000850;
constexpr u32 MAIN_BSS_START = 0x0209c8e0, MAIN_BSS_END = 0x02128060;
constexpr u32 START_TAIL = 0x0200093c;  // Entry after BSS clear: IRQ vector, startup calls, main

// SDK
constexpr u32 CP_SaveContext = 0x02071adc;
constexpr u32 CPi_RestoreContext = 0x02071b1c;
constexpr u32 OS_SaveContext = 0x02087a48;
constexpr u32 OS_LoadContext = 0x02087a94;
constexpr u32 DC_CleanAll = 0x02087d6c, DC_PurgeAll = 0x02087d98, DC_InvalidateRange = 0x02087dcc,
              DC_CleanRange = 0x02087de8, DC_PurgeRange = 0x02087e04, DC_DrainWriteBuffer = 0x02087e28;
constexpr u32 IC_Enable = 0x02087e34, IC_InvalidateAll = 0x02087e64, IC_InvalidateRange = 0x02087e70;
constexpr u32 OS_DisableICache = 0x02087e4c;  // func_02087e4c: clears CP15 c1 bit 12, returns old
constexpr u32 OS_GetDTCMAddress = 0x020882ec;  // func_020882ec: CP15 c9
constexpr u32 OS_SetDPermissions = 0x02088320;  // func_02088320: CP15 c5
constexpr u32 OS_SetProtectionRegion1 = 0x02088334, OS_SetProtectionRegion2 = 0x0208833c;
constexpr u32 OS_Halt = 0x0208894c;  // func_0208894c: CP15 wait for interrupt
constexpr u32 OS_EnableProtectionUnit = 0x02088300, OS_DisableProtectionUnit = 0x02088310;
constexpr u32 OS_EnableIRQ = 0x02088688, OS_DisableIRQ = 0x0208869c, OS_RestoreIRQ = 0x020886b0;
constexpr u32 OS_DisableFIQ = 0x020886c8, OS_RestoreFIQ = 0x020886dc;
constexpr u32 OS_GetIRQFlag = 0x020886f4, OS_GetCPUMode = 0x02088700;
constexpr u32 OSi_ExceptionHandler = 0x02088390, OSi_ExceptionSave = 0x02088428,
              OSi_ExceptionUser = 0x020884b8;
constexpr u32 MIi_CpuSend32 = 0x02070268;  // func_02070268
// G3X_GetClipMtx, G3X_GetVectorMtx (ARM, libs/NitroSDK/src/gx/g3x.c): copy the matrix out of the
// registers with LDM (which traps every time); FX_GetDivResultFx64c (ARM): the quotient by LDM
constexpr u32 G3X_GetClipMtx = 0x02075e58, G3X_GetVectorMtx = 0x02075e88, FX_GetDivResultFx64c = 0x0208a0c8;
// G3 command (func_020826d0, Thumb): (command, params, count) into the
// command buffer (state at 0x02127b1c: buffer, transfer busy) or straight
// to the geometry FIFO
constexpr u32 G3_Command = 0x020826d0, G3_CmdState = 0x02127b1c;
// Card ROM read by CPU (func_02071588, Thumb) and its helpers
constexpr u32 CARDi_ReadRomWithCPU = 0x02071588;
constexpr u32 CARDi_SetRomCommand = 0x02071338 | 1;  // func_02071338 (Thumb)
constexpr u32 CARDi_ReadRomNext = 0x020712e0 | 1;    // func_020712e0 (Thumb)
constexpr u32 CARDi_RomState = 0x0211d1a0;       // +0x1c src, +0x20 dst, +0x24 length
constexpr u32 sys_WriteChar = 0x020063a8, sys_ReadChar = 0x020063bc, sys_Exit = 0x020063d0;

// BIOS call wrappers (Thumb): svc #n at these addresses
constexpr u32 SWI_FIRST = 0x02000800, SWI_LAST = 0x0200084e;

// Data
constexpr u32 OS_IRQTable = 0x027e0000;        // DTCM: handler per IRQ bit
constexpr u32 OSi_IrqThreadQueue = 0x027e0060;  // threads to wake after IRQs
constexpr u32 OSi_ThreadInfo = 0x02127bf4;      // u16 isNeedRescheduling, u16, current, list, switchCallback
constexpr u32 IRQ_CHECK = 0x027e3ff8;           // DTCM end - 8: IRQ check flags (IntrWait)
constexpr u32 IRQ_VECTOR = 0x027e3ffc;
constexpr u32 IRQ_STACK_TOP = 0x027e3f7c;
constexpr u32 SYS_STACK_TOP = 0x027e2f7c;

// Party (from DQIV's PartyStatus / PlayerStatus, found by the code that uses them)
constexpr u32 g_Party = 0x0209d7e0;             // PartyStatus
constexpr u32 PARTY_COUNT = 0x4a4, PARTY_LIST = 0x47c;  // count; member ids (-1 = none)
constexpr u32 PARTY_MEMBERS = 0x4ac, MEMBER_SIZE = 0x51c;  // HaveStatusInfo objects
constexpr u32 MEMBER_RECORD = 0xc4;            // u16: character record index
constexpr u32 MEMBER_HP = 0xf0;                // u16 hp, hpMax, mp, mpMax (live)
// HaveStatus at MEMBER_RECORD: exp_ +8, the next level's EXP +0x24
// (getLevelupExp, func_0200d5f0, returns their difference)
constexpr u32 MEMBER_EXP = MEMBER_RECORD + 0x08, MEMBER_NEXT_EXP = MEMBER_RECORD + 0x24;
// DqvPartySlots (at PARTY_MEMBERS): the ids walking (4) and the guests' (2), -1 none
constexpr u32 PARTY_WALKING = PARTY_MEMBERS + 0x3340, PARTY_GUESTS = PARTY_MEMBERS + 0x336c;
constexpr int PARTY_SHOWN = 4;  // the most members out of the wagon
// The members out of the wagon, in the party list's order, into ids: how many. The
// list goes on with the wagon's members after them, so its first four are not
// always the walking party (PartyStatus::getCarriageOutCount counts the same way)
inline int party_outside(s32 (&ids)[PARTY_SHOWN]) {
    s32 count = mem::at<s32>(g_Party + PARTY_COUNT);
    int n = 0;
    for (s32 i = 0; i < count && i < 10 && n < PARTY_SHOWN; i++) {
        s32 id = mem::at<s32>(g_Party + PARTY_LIST + 4 * i);
        if (id < 0 || id > 12) continue;
        bool outside = false;
        for (u32 k = 0; k < 4; k++) outside |= mem::at<s32>(g_Party + PARTY_WALKING + 4 * k) == id;
        for (u32 k = 0; k < 2; k++) outside |= mem::at<s32>(g_Party + PARTY_GUESTS + 4 * k) == id;
        if (outside) ids[n++] = id;
    }
    return n;
}
constexpr u32 PARTY_GOLD = 0x1c;               // BasePartyStatus::gold_ (addGold)
constexpr u32 GamePlayTime = 0x020d4438 + 4;   // status::g_Game's GameStatus::playTime_ (frames)
constexpr u32 PlayerRecords = 0x020df7bc, RECORD_SIZE = 0x114;  // every character, monster
constexpr u32 HAVEITEM_VTABLE = 0x02093ed4;  // status::HaveItem's vtable + 8, as objects hold it
constexpr u32 RECORD_NAME = 0x04, RECORD_LEVEL = 0x3b;
// An adventure log is loaded: before, the hero's name (record 1) is the game's
// filler "WWWWWWWW" and the party is placeholder data
inline bool adventure_loaded() { return mem::at<u32>(PlayerRecords + RECORD_SIZE + RECORD_NAME) != 0x57575757; }

// Battle (battle overlay loaded): MonsterParty (DQIV's MonsterParty)
constexpr u32 g_Monsters = 0x0213dbbc, MONSTERS_VTABLE = 0x0213cf7c;  // vtable: "in a battle"
constexpr u32 MONSTER_SLOTS = 0x0213dbc0, MONSTER_SIZE = 0x524, MONSTER_MAX = 12;
constexpr u32 MONSTER_COUNT = MONSTER_SLOTS + MONSTER_MAX * MONSTER_SIZE;
constexpr u32 MONSTER_SPECIES = 0x4c;  // name entry + 1
constexpr u32 MONSTER_HP = 0xf0;       // u16 hp, hpMax, mp, mpMax
constexpr u32 MONSTER_NAMES_COUNT = 246;  // "MPT0" message file of monster names (heap)

// Field camera: dss::DualCameraBase (DQIV's, with 0x70-byte Cameras here)
constexpr u32 DualCamera_applyG3d = 0x02051cd8;  // func_02051cd8 (Thumb): global camera from camera 0 or 1
constexpr u32 DUALCAM_CAM0 = 0x04, DUALCAM_CAM1 = 0x74, DUALCAM_SIZE = 0xe8;  // +0xe4: camera number
constexpr u32 CAM_TARGET = 0x0c, CAM_POS = 0x18;  // Fix32 vectors
constexpr u32 CAM_FOVY_SIN = 0x58, CAM_FOVY_COS = 0x5c, CAM_ASPECT = 0x60;  // fx32
// dss::DualCamera: camera 1 = camera 0 moved up by m_offset, tilted by
// m_dirOffset (func_02051e74, its calcPosition)
constexpr u32 DUALCAM_OFFSET = 0xf0, DUALCAM_DIR_OFFSET = 0xf4;  // Fix32, s16
constexpr u32 g_DisplayPlugin = 0x020fe6b0;  // current dss::DisplayPlugin*, type at +8 (g_Display.plugin_)
// g_Display (src/main/dss/Display.cpp): the screen capture that copies the 3D picture
// out of VRAM over six frames (requestScreenCapture), counting while it runs
constexpr u32 Display_capture = g_DisplayPlugin + 0x1cd8;
// getDisplayFrame (Thumb): g_Display.frame_; the field draws for the lower
// screen on odd frames, the upper on even ones
constexpr u32 getDisplayFrame = 0x0204ccd0, g_DisplayFrame = 0x020fe6b8;
// the background gradient behind the 3D (dss drawBackgroundGradient: setBackgroundGradient):
// on?, and the lower screen's corners (r, g, b as words, 0-31)
constexpr u32 s_bgGradientEnabled = 0x020f3e94, s_bgGradientBottomUpLeft = 0x020f3eb0, s_bgGradientBottomUpRight = 0x020f3ebc,
              s_bgGradientBottomDownLeft = 0x020f3ed4, s_bgGradientBottomDownRight = 0x020f3ee0;
// DualCameraBase::updateCameraNo (func_02051c88): camera number (+0xe4) from
// the frame; the field draws the props of the upper screen's area only while
// it is 1. Return address of its getDisplayFrame call:
constexpr u32 UpdateCameraNo_FrameRead = 0x02051c91;
constexpr u32 DISPLAY_DOUBLE3D = 3;          // field: 3D on both screens, alternate frames
constexpr u32 DISPLAY_CAPTURE = 1;  // menus, dialogues: both screens still, from captures
constexpr u32 DISPLAY_SINGLE3D = 2;  // battles (and the title): one camera, 3D every frame
// The SDK's perspective setup (ARM): r0 fovy sin, r1 cos, r2 aspect, r3
// near; far, scale W, matrix on the stack. Battles (overlay 0, at the
// field overlay's address) use the plain dss::Camera (func_02046958), which
// calls it from this return address.
constexpr u32 G3dPerspective = 0x02089cf4;
constexpr u32 CameraApply_PerspectiveCall = 0x0204698b;
constexpr u32 BattleOverlay = 0x02128060, BATTLE_OVERLAY_CODE0 = 0x480eb508;  // ov000's first word
// Field overlay (ov001): the field camera's per-frame update; its first
// words tell that ov001 is the overlay loaded there
// The opening's overlay (ov004) loaded: its first function (the same in the
// modded build). After the intro it stays loaded under the start menus.
constexpr u32 OpeningOverlay = 0x02128060;
// The part that ends the game ("Please turn the power off" after saving and
// "No" to going on; save errors): GameEndPart, +0x04 type, +0x0C the next part
// (-1: none, the DS waits to be switched off); the active parts' list
constexpr u32 g_GameEndPart = 0x020f0364;
// The part running now (GlobalDQ4::part_id_, set before the part's
// initialize loads its overlay); the numbers DQV registers its parts with
// (src/main/global/DqvGlobal.cpp, the registration at 0x02008bd8)
constexpr u32 g_GlobalDQ4 = 0x02101c88, GLOBALDQ4_PART = 0x64;
// The world map's FieldImageMap (ov005; FieldSystem 0x02169254 + 0x7A4): its phase
// (2 the parchment map, 5-8 the large map Y shows; src/ov005/window/FieldImageMap.cpp)
constexpr u32 FieldImageMap_phase = 0x02169254 + 0x7a4 + 0x3fc;
// DqvStageFlags (0x020D4478): the time zone (1 morning, 2 day, 3 evening, 4 night), the world time
constexpr u32 StageFlags = 0x020d4478, STAGE_TIME_ZONE = 0x1cc, STAGE_WORLD_TIME = 0x1d0;
enum Part : s32 {
    PART_LOGO = 0,        // MenuPart: the boot logos
    PART_GAME_START = 3,  // the adventure logs
    PART_TOWN = 4,
    PART_BATTLE = 5,
    PART_FIELD = 6,       // the world map
    PART_CASINO = 7,      // the casino's slots and poker (CasinoPart)
    PART_BOOK = 8,        // the Big Book of Beasts (BookPart)
    PART_SLIME_RACE = 9,  // the slime races (DqvSlimeRacePart)
    PART_WIRELESS = 10,
    PART_OPENING = 11,    // intro, staff roll, title, ending
    PART_CARD_CHECK = 18,
    PART_GAME_END = 19,
    PART_BATTLE_MENU = 20,
};
constexpr u32 g_GlobalGamePartManager = 0x02101d14;  // part_[8]  // func_ov004_02128060 (ARM)
constexpr u32 OPENING_CODE0 = 0xe92d4010, OPENING_CODE2 = 0xebfcacda;
constexpr u32 FieldCamera_Update = 0x0213f600;  // func_ov001_0213f600 (Thumb)
constexpr u32 FIELD_CAMERA_CODE0 = 0x1c05b5f8, FIELD_CAMERA_CODE2 = 0x008921aa;
// World map overlay (ov005, at the town overlay's address): FieldSystem::execute (Thumb) in
// place. Its two-screen 3D draws the field for the lower screen (odd frames) and the
// flat world map for the upper one (even frames: tiles with an identity matrix)
constexpr u32 WorldSystem_Execute = 0x02130c28, WORLD_CODE0 = 0xb086b538, WORLD_CODE1 = 0xf7241c04;
// Its ground and symbols (src/ov005/fld/FieldData.cpp, Thumb), hooked while
// ov005 is in (hooks::attach_overlays): drawBlock's 25 x 21 tiles from
// baseBlock_ - 4 (its loop ends: cmp r0, #20 across, cmp r0, #16 down) and
// drawSymbol's test against the DS screen, widened by offset_
constexpr u32 FieldData_drawBlock = 0x0212ea7c, DRAW_BLOCK_CODE0 = 0xb08ab5f8, DRAW_BLOCK_CODE1 = 0x48521c05;
constexpr u32 DrawBlock_EndX = 0x0212eba8, DrawBlock_EndY = 0x0212ebbc;
constexpr u32 FieldData_drawSymbol = 0x0212efe0, DRAW_SYMBOL_CODE0 = 0xb094b5f8, DRAW_SYMBOL_CODE1 = 0xf7ff1c04;
constexpr u32 FIELDDATA_POSITION = 0x2768, FIELDDATA_BASE_BLOCK = 0x2774, FIELDDATA_OFFSET = 0x2784;
// The tile sheet's palette (u16[256]) as shown and as loaded: the time of day and the
// dark world tint the first from the second (FieldData::setPaletteRate)
constexpr u32 FIELDDATA_BLOCK_PALETTE = 0x235c, FIELDDATA_BLOCK_PALETTE_ORG = 0x255c;
// Party members (8 DisplayCharacters, 0x2ac apart): TownPartyDraw::execute
// (func_ov001_02143288, Thumb) shows them on odd display frames (the lower
// screen's) and hides them on even ones, where it only steps their animation.
// Return address of its getDisplayFrame call:
constexpr u32 PartyDraw_FrameRead = 0x02143299;
// Field props (doors, torches...): func_0204556c (ARM, push {r3, r4, lr} first)
// draws one only within a fixed cone around the camera's direction, sized for
// the DS view; 1: in view
constexpr u32 Prop_InView = 0x0204556c;
// The hero's facing (main .bss; found by snapshots facing each way): a u16
// angle, 0 towards the default camera (down), 0x4000 right, 0x8000 away (up),
// 0xc000 left
constexpr u32 Hero_Angle = 0x020a14b0;
// Field characters (map objects, NPCs): func_02061950 (ARM) puts one in the
// draw list only within a box around the view and between the DS view's
// left and right planes (4:3), so in the wide view they popped at its edges
constexpr u32 MapObj_InView = 0x02061950;
constexpr u32 MAPOBJ_IN_VIEW_CODE[2] = {0xe92d4010, 0xe24dd018};  // push {r4, lr}; sub sp, sp, #0x18
// The same draw list's other camera modes (func_0205fb..., one per mode):
// func_0205f504 (ARM) keeps a character within a distance of the camera and
// between the DS view's side planes; func_0205f604 (ARM) asks the DS GPU
// (BOX_TEST) whether its box is inside the DS camera's view, which is
// narrower than the wide view and does not follow its zoom
constexpr u32 MapObj_InRange = 0x0205f504;
constexpr u32 MAPOBJ_IN_RANGE_CODE[2] = {0xe92d4038, 0xe24dd018};  // push {r3, r4, r5, lr}; sub sp, sp, #0x18
constexpr u32 MapObj_BoxTest = 0x0205f604;
constexpr u32 MAPOBJ_BOX_TEST_CODE[2] = {0xe92d4078, 0xe24dd004};  // push {r3, r4, r5, r6, lr}; sub sp, sp, #0x4

// Windows (docs/WINDOWS.md): the menu displays (sprites) and menu BG maps
constexpr u32 g_MenuDisplays = 0x02114dd4;
constexpr u32 MenuDisplays_message = g_MenuDisplays + 0x1110;  // MessageWindow
constexpr u32 MenuDisplays_texts = g_MenuDisplays + 0x2e74, TEXT_DISPLAY_SIZE = 0xbd8;
constexpr u32 MenuDisplays_frame1 = g_MenuDisplays + 0x5dd4;  // the message box frame
constexpr u32 MSG_NAME_PLATE = 0x54, MSG_NAME = 0x78;  // MessageWindow: namePlate_ (0: no name tab), name_
constexpr u32 MSG_LINES = 0x58, MSG_TEXT = 0x17c, TEXT_STRING = 0x330;
constexpr u32 MSG_POS = 0x98c;  // MessageWindow: position in MSG_TEXT printed up to
// MenuTextDisplay (decompiled, include/main/menu/MenuTextDisplay.hpp): a line's
// characters shown so far and its character count; a line is copied whole from
// MSG_TEXT (MSG_POS jumps to its end) and then revealed one step at a time
constexpr u32 TEXT_VISIBLE = 0x3a0, TEXT_COUNT = 0x3a8;
constexpr u32 TEXT_GLYPHS = 0x3c0;  // the line rendered: 32x2 tiles, 4 bpp (BgCharBuffer at +0x3b0)
// g_BgText (src/main/dss/BgText.cpp): the text engine; its fonts (DssFont*: a
// G2dFont, info_ the font's FINF block) for the current size
// TownCharacterManager (ov001, src/ov001/town/character/TownCharacterManager.cpp):
// its singleton (guard word, then the object), the 32 characters; a character's
// data_.charaIndex (its sprite, data/CHR/hNNN) and flags (2: being talked to)
constexpr u32 TownCharMgr_guard = 0x02157dc8, TownCharMgr = 0x02157dd8, TCM_CHARACTERS = 4;
constexpr u32 TC_CHARA_INDEX = 0x10, TC_FLAGS = 0x28;
// FLDObject::draw's view tests (ARM): isMapObjInView(render, far), isMapObjInTownView(this, render)
constexpr u32 FLDObject_isMapObjInView = 0x0205f504, FLDObject_isMapObjInTownView = 0x02061950,
              FLDObject_boxTestMapObj = 0x0205f604;
// DisplayCharacter::draw's view tests (ARM, src/main/object/DisplayCharacter.cpp), skipped
// with its cull-off flag (0x4000): a cone of about 10 degrees around the DS camera's
// direction, and the DS GPU's box test; each returns 1 when the character is outside
constexpr u32 DisplayCharacter_viewCone = 0x02057098, DisplayCharacter_boxTest = 0x02056ffc;
// FldStage::load (Thumb): the room loading; path_ (setPath's, its folder) in the object
constexpr u32 FldStage_load = 0x0206a7f0, FLDSTAGE_PATH = 0x68c;
constexpr u32 g_BgText = 0x021011f0, BGTEXT_FONT = 0x350, BGTEXT_SUBFONT = 0x354;
// the 12 dots fonts themselves (DssFont, not pointers): the size the windows use
constexpr u32 BGTEXT_FONT12 = 0x04, BGTEXT_SUBFONT12 = 0x24, BGTEXT_FONT10 = 0x14, BGTEXT_SUBFONT10 = 0x34;
constexpr u32 BgPalettes_main = 0x020fe6b0 + 0x14;  // PaletteBuffer: 256 colours (getBgPaletteBuffer)
constexpr u32 g_MenuBg_transferCount = 0x02106178;  // the frames left to send the menus' BGs to VRAM (MenuBg.cpp)
constexpr u32 g_MenuBgDraw = 0x02105f2c;  // origin x, y, enabled, back map, window map, chars
// drawBgTextWrapped(chars, x, y, colour, text, wrap) (func_0204dfbc, Thumb):
// every text drawn into the BG menus, resolved (UTF-8) and placed (pixels)
constexpr u32 drawBgTextWrapped = 0x0204dfbc;
// fillCharBufferRect(chars, x, y, w, h (tiles), pattern) (Thumb): clears text
constexpr u32 fillCharBufferRect = 0x0204e58c;
// g_MenuDisplays.arrow_: cursors (x[16] +0x30, y[16] +0x70, count +0x130),
// y on the arrow display's screen (type 2: the bottom one, +192)
constexpr u32 MenuDisplays_arrow = g_MenuDisplays + 0x5ee4;
// g_MenuDisplays.yesNo_ (MenuYesNoDisplay): its texts are drawn as graphics;
// +4 enable, +0x354 cursor (0 yes, 1 no)
constexpr u32 MenuDisplays_yesNo = g_MenuDisplays + 0x2b1c, YESNO_CURSOR = 0x354;

// Sound (src/main/sound, decompiled): g_SoundPlayer (DsSoundPlayer);
// playSe(a, se) (unkfunc_0205c948), update() every frame (unkfunc_0205caa0);
// SoundSeqHandle setVolume(v) (unkfunc_020865a4), applyVolume()
// (unkfunc_020865b4); all Thumb. NNS_SndPlayerSetVolume(handle, v) (Thumb).
constexpr u32 g_SoundPlayer = 0x021025e0;
// dss::File (src/main/dss/DssCore.cpp, ARM): every file the game loads
constexpr u32 File_read = 0x0204b370, File_size = 0x0204b4c8, File_loadLz = 0x0204b418;
constexpr u32 dssAlloc = 0x0204c5bc, g_appHeap = 0x020fd24c;
constexpr u32 SoundPlayer_playSe = 0x02055194, SoundPlayer_update = 0x0205528c;
constexpr u32 PXI_SendWordByFifo = 0x02077470;  // Thumb
constexpr u32 SeqHandle_setVolume = 0x0205011c, SeqHandle_applyVolume = 0x0205012c;
constexpr u32 NNS_SndPlayerSetVolume = 0x0207b568;
// ScreenEffectManager::draw() (Thumb, src/main/effect): its current_ (+0x14)
// is set while a screen effect (the battle intro's swirl, doors, spells) runs
constexpr u32 ScreenEffectManager_draw = 0x02029280, SEM_CURRENT = 0x14;
// encount::Encount: getSingleton(), forceBrew(this, tile): monsters from a row of the encounter
// table, then g_Global.startBattle() (what the encounter script command does)
constexpr u32 Encount_getSingleton = 0x02023b1c, Encount_forceBrew = 0x02023dc0, Encount_exec = 0x02023c8c;
// g_Global (DqvGlobal, 0x0209d6cc): startField(this) at 0x02009e1c (the world map, from the map
// number table's first entry; the warp code sets nextFieldType_ (+0x8) first, 0: the main world)
constexpr u32 g_Global = 0x0209d6cc, Global_startField = 0x02009e1c, GLOBAL_NEXT_FIELD_TYPE = 0x8, GLOBAL_MAP_NO = 0x6c;
constexpr u32 GLOBAL_FIELD_TYPE = 0x4;  // the field now (0: the main world)
// g_cmnPartyInfo (0x020a1444): the ship's place (shipPos_ +0x74, x then y) and map (shipMapNo_ +0x82)
constexpr u32 g_cmnPartyInfo = 0x020a1444, PARTY_SHIP_POS = 0x74, PARTY_SHIP_MAP = 0x82;
// The map's exits (ExtraMapLink, 0x020a10f8): a count, then 0x24-byte links (from +0x8: the
// link id, +0xc the next id, +0x20 type (2: to the world map), +0x24 this map's number);
// take(this, id) at 0x020138e8 takes one as walking onto it does
constexpr u32 g_MapLink = 0x020a10f8, MapLink_take = 0x020138e8;
// Leaving a town over its edge (ov001 0x0212f9d4): the player manager (ov001 0x0213cf04) stopped
// (ov001 0x0213dadc(mgr, 0)), then toField(g_MapLink, entrance, &offset) at 0x02013a40 with the
// town's map number (g_Stage +0x6c; +0x70 is 999 then) as the world map entrance
constexpr u32 g_Stage = 0x020d45f8, STAGE_MAP_NO = 0x6c, STAGE_LINK = 0x70;
constexpr u32 MapLink_toField = 0x02013a40, ov001_playerManager = 0x0213cf04, ov001_playerStop = 0x0213dadc;
// The town's and the world map's service screens (inn, church, shops, bank...): a
// window::ShopMenuControl (DQIV's, ref/dqiv/src/main/window/ShopMenuControl.cpp)
// in main RAM; a script's shop command writes menuType_ (+8) and state_ (+4) = 7,
// which ov001's / ov005's loop takes up (setup, then MaterielMenu_WINDOW_MANAGER::
// openMaterielWindow(menuType_), ov019 0x0217c5cc; state_ 8 when it closes).
// Types: 0 inn, 1 church, 2-5 shops (weapons, armour, items, ?), 0xf bank, 0x10
// the casino's coin sale room, 0x11 save
constexpr u32 ShopMenuControl = 0x020d9af0, SHOPCTRL_VTABLE = 0x02096d48;
constexpr u32 SHOPCTRL_STATE = 4, SHOPCTRL_TYPE = 8, SHOPCTRL_REQUEST = 7, SHOPCTRL_DONE = 8;
// MessageWindow::statePrint() (Thumb, src/main/menu/MessageWindow.cpp)
constexpr u32 MessageWindow_statePrint = 0x0206653c;

// OSThread
constexpr u32 THREAD_STATE = 0x64, THREAD_NEXT = 0x68;
constexpr u32 THREAD_QUEUE_NEXT = 0x80;
constexpr u32 CTX_SP_SVC = 0x44;
}  // namespace dqv
