// PC host: the Thor runtime's hooks on game functions, on the PC. Each
// hooked function (pc/hooks.txt) is renamed __real_<name> by
// tools/pc_objfix.py, and every call to it comes here (member functions:
// thiscall, `this` in ecx, the other arguments on the stack, popped by the
// callee; free and static functions: cdecl).
//
// An adapter here takes the native call, builds the HookFrame the Thor's
// handler expects (r[0..3]: the ARM argument registers, `this` first; a
// fifth argument and on: the words after the frame, where the handler reads
// the caller's stack), calls the handler and does what its resume pc says:
//  - the frame's lr (a marker, or a retail return address where the handler
//    asks who called): return r[0] to the caller;
//  - the hook's *_original (a magic number set at start-up, pc_hooks.h): run
//    the real function with the frame's (possibly changed) arguments.
//
// Arguments as the ARM EABI passes them: everything here is a word or a
// pointer, except dss::Fix32 by value (TownActionCalculate::normalMove,
// DqvFieldAction::move): it has a copy constructor, so both mwcc and the
// Itanium ABI pass a pointer to the caller's copy, as the handlers expect.
//
// Who called: a few handlers test lr against a retail return address (the
// call inside one game function). Here the calling function is hooked too
// (a pass-through that notes its own frame), and the callee's adapter
// checks that its caller's saved frame pointer is that frame (all code is
// built with frame pointers).
#include "pc_host.h"
#include "pc_hooks.h"
#include "pc_plat.h"

#include "rt.h"
#include "dqv_eur.h"

#include <cstddef>

#define REAL(sym) PC_REAL_SYM(sym)
#define HOOK(sym) PC_HOOK_SYM(sym)
#define THISCALL PC_THISCALL

namespace {

using namespace pchooks;

typedef u64 (*Handler)(HookFrame*);

constexpr u32 RETURN_MARK = 0xFFFF0000u;  // lr: back to the native caller

// The originals' magic numbers (pc_hooks.h)
enum : u32 {
    O_APPLY_G3D = ORIGINAL_BASE + 0x10,
    O_PERSPECTIVE = ORIGINAL_BASE + 0x20,
    O_BGTEXT = ORIGINAL_BASE + 0x30,
    O_BGCLEAR = ORIGINAL_BASE + 0x40,
    O_PLAY_SE = ORIGINAL_BASE + 0x50,
    O_SOUND_UPDATE = ORIGINAL_BASE + 0x60,
    O_EFFECT_DRAW = ORIGINAL_BASE + 0x70,
    O_ITEM_INDEX = ORIGINAL_BASE + 0x80,
    O_PREVIEW0 = ORIGINAL_BASE + 0x90,
    O_PREVIEW1 = ORIGINAL_BASE + 0xa0,
    O_PREVIEW2 = ORIGINAL_BASE + 0xb0,
    O_ENCOUNT_EXEC = ORIGINAL_BASE + 0xc0,
    O_STAGE_LOAD = ORIGINAL_BASE + 0xd0,
    O_PROP_VIEW = ORIGINAL_BASE + 0xe0,
    O_TOWN_VIEW = ORIGINAL_BASE + 0xf0,
    O_CHARA_CONE = ORIGINAL_BASE + 0x100,
    O_CHARA_BOX = ORIGINAL_BASE + 0x110,
    O_PRINT = ORIGINAL_BASE + 0x120,
    O_BILLBOARD = ORIGINAL_BASE + 0x130,
    O_WORLD_BLOCK = ORIGINAL_BASE + 0x140,
    O_WORLD_SYMBOLS = ORIGINAL_BASE + 0x150,
    O_CAMERA_ROT = ORIGINAL_BASE + 0x160,
    O_NORMAL_MOVE = ORIGINAL_BASE + 0x170,
    O_WORLD_MOVE = ORIGINAL_BASE + 0x180,
    O_MAP_VIEW = ORIGINAL_BASE + 0x190,
    O_BOX_VIEW = ORIGINAL_BASE + 0x1A0,
};

// TownActionWalk::execute's normalMove call returns here (ov001; town.cpp's
// Walk_NormalMove_Return)
constexpr u32 WalkExecute_NormalMoveReturn = 0x0213395f;

// A hook frame and the words after it (a handler reads arguments five and on
// at f + sizeof(HookFrame), the caller's stack on the Thor)
struct Frame {
    HookFrame f;
    u32 stack[4];
    Frame(u32 a0 = 0, u32 a1 = 0, u32 a2 = 0, u32 a3 = 0, u32 s0 = 0, u32 s1 = 0, u32 s2 = 0) : f(), stack() {
        f.r[0] = a0, f.r[1] = a1, f.r[2] = a2, f.r[3] = a3;
        stack[0] = s0, stack[1] = s1, stack[2] = s2;
        f.lr = RETURN_MARK;
    }
};
static_assert(offsetof(Frame, stack) == sizeof(HookFrame), "stack words right after the frame");

// Runs the handler; true: run the real function (the handler resumed at its
// original), false: return f.r[0]
bool handle(Handler h, Frame& fr, u32 original, const char* name) {
    u32 lr = fr.f.lr;
    depth++;
    u32 pc = static_cast<u32>(h(&fr.f));
    depth--;
    if (pc == lr) return false;
    if (original && pc == original) return true;
    // (not expected: logged once per hook; the real function runs if there is one)
    static const char* s_logged[32];
    static int s_count;
    for (int k = 0; k < s_count; k++)
        if (s_logged[k] == name) return original != 0;
    if (s_count < 32) s_logged[s_count++] = name;
    pc_log("hook %s: resumed at %08x (not its caller or original)", name, pc);
    return original != 0;
}

u32 real(u32 original, const Frame& fr) {
    u32 r = 0;
    call_original(original, fr.f.r, fr.stack, &r);
    return r;
}

// ---- the callers some handlers ask about (their frames while they run) ----
void* g_mark_camera_no;    // dss::DualCameraBase::updateCameraNo (inlined into applyG3d, calcPosition)
void* g_mark_party_draw;   // TownPartyDraw::execute
void* g_mark_apply_camera; // dss::Camera::applyCamera
void* g_mark_walk;         // TownActionWalk::execute

// The calling game function was called by the frame `mark` (in an adapter:
// frame 1 is the game function's, its saved frame pointer its caller's)
#define CALLED_FROM(mark) ((mark) && *static_cast<void* const*>(__builtin_frame_address(1)) == (mark))

}  // namespace

// ------------------------------------------------- the real functions
extern "C" {
void THISCALL real_applyG3d(u32 self) REAL("_ZN3dss14DualCameraBase8applyG3dEv");
void real_perspective(u32 sin, u32 cos, u32 aspect, u32 n, u32 f, u32 scale, u32 mtx) REAL("MTX_PerspectiveW");
int real_bgtext(u32 chars, u32 x, u32 y, u32 colour, u32 text, u32 wrap) REAL("_Z17drawBgTextWrappedP12BgCharBufferiiiPKci");
void real_bgclear(u32 chars, u32 x, u32 y, u32 w, u32 h, u32 pattern) REAL("_Z18fillCharBufferRectP12BgCharBufferiiiij");
int THISCALL real_play_se(u32 self, u32 a, u32 se) REAL("_ZN13DsSoundPlayer6playSeEii");
void THISCALL real_sound_update(u32 self) REAL("_ZN13DsSoundPlayer6updateEv");
void THISCALL real_effect_draw(u32 self) REAL("_ZN19ScreenEffectManager4drawEv");
int THISCALL real_item_index(u32 self, u32 entry) REAL("_ZN6status12BattleResult12getItemIndexEj");
unsigned char THISCALL real_change_strength(u32 self, u32 item) REAL("_ZN6status14HaveStatusInfo17getChangeStrengthEi");
short THISCALL real_change_attack(u32 self, u32 item) REAL("_ZN6status14HaveStatusInfo15getChangeAttackEi");
short THISCALL real_change_defence(u32 self, u32 item) REAL("_ZN6status14HaveStatusInfo16getChangeDefenceEi");
void THISCALL real_encount_exec(u32 self) REAL("_ZN7encount7Encount4execEv");
void THISCALL real_stage_load(u32 self, u32 name) REAL("_ZN8FldStage4loadEPc");
int THISCALL real_prop_view(u32 self, u32 camera) REAL("_ZN11DqvParticle9isVisibleEPN3dss6CameraE");
int THISCALL real_town_view(u32 self, u32 render) REAL("_ZN3fld9FLDObject18isMapObjInTownViewEPNS_10FLD_RENDERE");
int THISCALL real_chara_cone(u32 self) REAL("_ZN16DisplayCharacter20unkfunc_dqv_02057098Ev");
int THISCALL real_chara_box(u32 self) REAL("_ZN16DisplayCharacter10box_testx1Ev");
void THISCALL real_print(u32 self) REAL("_ZN13MessageWindow10statePrintEv");
void THISCALL real_billboard(u32 self) REAL("_ZN18BillboardCharacter7executeEv");
void THISCALL real_world_block(u32 self) REAL("_ZN3fld9FieldData9drawBlockEv");
void THISCALL real_world_symbols(u32 self) REAL("_ZN3fld9FieldData10drawSymbolEv");
void THISCALL real_camera_rot(u32 self) REAL("_ZN17TownPlayerManager12setCameraRotEv");
void real_normal_move(u32 pos, u32 dir, u32 speed) REAL("_ZN19TownActionCalculate10normalMoveERN3dss12Fix32Vector3ERsNS0_5Fix32E");
void THISCALL real_world_move(u32 self, u32 speed, u32 x, u32 y) REAL("_ZN14DqvFieldAction4moveEN3dss5Fix32ES1_S1_");
int real_map_view(u32 render, u32 far) REAL("_ZN3fldL14isMapObjInViewEPNS_10FLD_RENDEREi");
int real_box_view(u32 pos, u32 rot, u32 scale, u32 box, u32 rate) REAL("_ZN3fldL13boxTestMapObjEP7VecFx32S1_S1_S1_i");
// the callers (pass-through hooks)
void THISCALL real_apply_camera(u32 self) REAL("_ZN3dss6Camera11applyCameraEv");
void THISCALL real_base_calc_position(u32 self) REAL("_ZN3dss14DualCameraBase12calcPositionEv");
void THISCALL real_dual_calc_position(u32 self) REAL("_ZN3dss10DualCamera12calcPositionEv");
void THISCALL real_party_draw(u32 self) REAL("_ZN13TownPartyDraw7executeEv");
void THISCALL real_board_draw(u32 self) REAL("_ZN18DqvTownUnk0214baa84drawEv");
void THISCALL real_tombola_execute(u32 self) REAL("_ZN18DqvTownUnk0214e56c7executeEv");
void THISCALL real_walk_execute(u32 self) REAL("_ZN14TownActionWalk7executeEv");
}

namespace {
// applyG3d's real function with its frame noted (updateCameraNo's getDisplayFrame call)
__attribute__((noinline)) void applyG3d_noted(u32 self) {
    void* prev = g_mark_camera_no;
    g_mark_camera_no = __builtin_frame_address(0);
    real_applyG3d(self);
    g_mark_camera_no = prev;
}
}  // namespace

int pchooks::depth;

bool pchooks::call_original(u32 pc, const u32* r, const u32* s, u32* result) {
    u32 v = 0;
    switch (pc & ~1u) {
        case O_APPLY_G3D: applyG3d_noted(r[0]); break;
        case O_PERSPECTIVE: real_perspective(r[0], r[1], r[2], r[3], s[0], s[1], s[2]); break;
        case O_BGTEXT: v = static_cast<u32>(real_bgtext(r[0], r[1], r[2], r[3], s[0], s[1])); break;
        case O_BGCLEAR: real_bgclear(r[0], r[1], r[2], r[3], s[0], s[1]); break;
        case O_PLAY_SE: v = static_cast<u32>(real_play_se(r[0], r[1], r[2])); break;
        case O_SOUND_UPDATE: real_sound_update(r[0]); break;
        case O_EFFECT_DRAW: real_effect_draw(r[0]); break;
        case O_ITEM_INDEX: v = static_cast<u32>(real_item_index(r[0], r[1])); break;
        case O_PREVIEW0: v = real_change_strength(r[0], r[1]); break;
        case O_PREVIEW1: v = static_cast<u32>(static_cast<s32>(real_change_attack(r[0], r[1]))); break;
        case O_PREVIEW2: v = static_cast<u32>(static_cast<s32>(real_change_defence(r[0], r[1]))); break;
        case O_ENCOUNT_EXEC: real_encount_exec(r[0]); break;
        case O_STAGE_LOAD: real_stage_load(r[0], r[1]); break;
        case O_PROP_VIEW: v = static_cast<u32>(real_prop_view(r[0], r[1])); break;
        case O_TOWN_VIEW: v = static_cast<u32>(real_town_view(r[0], r[1])); break;
        case O_CHARA_CONE: v = static_cast<u32>(real_chara_cone(r[0])); break;
        case O_CHARA_BOX: v = static_cast<u32>(real_chara_box(r[0])); break;
        case O_PRINT: real_print(r[0]); break;
        case O_BILLBOARD: real_billboard(r[0]); break;
        case O_WORLD_BLOCK: real_world_block(r[0]); break;
        case O_WORLD_SYMBOLS: real_world_symbols(r[0]); break;
        case O_CAMERA_ROT: real_camera_rot(r[0]); break;
        case O_NORMAL_MOVE: real_normal_move(r[0], r[1], r[2]); break;
        case O_WORLD_MOVE: real_world_move(r[0], r[1], r[2], r[3]); break;
        case O_MAP_VIEW: v = static_cast<u32>(real_map_view(r[0], r[1])); break;
        case O_BOX_VIEW: v = static_cast<u32>(real_box_view(r[0], r[1], r[2], r[3], s[0])); break;
        default: return false;
    }
    if (result) *result = v;
    return true;
}

namespace {
// The *_original variables hold their magic numbers from start-up
struct SetOriginals {
    SetOriginals() {
        wide::original = O_APPLY_G3D;
        wide::perspective_original = O_PERSPECTIVE;
        windows::bgtext_original = O_BGTEXT;
        windows::bgclear_original = O_BGCLEAR;
        sound::play_se_original = O_PLAY_SE;
        sound::update_original = O_SOUND_UPDATE;
        wide::effect_draw_original = O_EFFECT_DRAW;
        party::item_index_original = O_ITEM_INDEX;
        party::preview_original[0] = O_PREVIEW0;
        party::preview_original[1] = O_PREVIEW1;
        party::preview_original[2] = O_PREVIEW2;
        play::encount_exec_original = O_ENCOUNT_EXEC;
        wide::stage_load_original = O_STAGE_LOAD;
        wide::prop_view_original = O_PROP_VIEW;
        wide::town_view_original = O_TOWN_VIEW;
        wide::chara_cone_original = O_CHARA_CONE;
        wide::chara_box_original = O_CHARA_BOX;
        text::print_original = O_PRINT;
        town::billboard_original = O_BILLBOARD;
        wide::world_block_original = O_WORLD_BLOCK;
        wide::world_symbols_original = O_WORLD_SYMBOLS;
        town::camera_rot_original = O_CAMERA_ROT;
        town::normal_move_original = O_NORMAL_MOVE;
        town::world_move_original = O_WORLD_MOVE;
        wide::map_view_original = O_MAP_VIEW;
        wide::box_view_original = O_BOX_VIEW;
    }
} s_set_originals;
}  // namespace

// ------------------------------------------------------- the adapters
extern "C" {

// dss::DualCameraBase::applyG3d (wide::apply_g3d: the field's one wide camera)
void THISCALL hook_applyG3d(u32 self) HOOK("_ZN3dss14DualCameraBase8applyG3dEv");
void THISCALL hook_applyG3d(u32 self) {
    Frame fr(self);
    if (handle(wide::apply_g3d, fr, O_APPLY_G3D, "applyG3d")) real(O_APPLY_G3D, fr);
}

// getDisplayFrame() (wide::display_frame: the frame's parity for some callers)
int hook_getDisplayFrame() HOOK("_Z15getDisplayFramev");
int hook_getDisplayFrame() {
    Frame fr;
    if (CALLED_FROM(g_mark_camera_no)) fr.f.lr = dqv::UpdateCameraNo_FrameRead;
    else if (CALLED_FROM(g_mark_party_draw)) fr.f.lr = dqv::PartyDraw_FrameRead;
    handle(wide::display_frame, fr, 0, "getDisplayFrame");
    return static_cast<int>(fr.f.r[0]);
}

// MTX_PerspectiveW(sin, cos, aspect, near, far, scaleW, mtx) (wide::perspective:
// the battle camera, dss::Camera::applyCamera's call, at 16:9)
void hook_perspective(u32 sin, u32 cos, u32 aspect, u32 n, u32 f, u32 scale, u32 mtx) HOOK("MTX_PerspectiveW");
void hook_perspective(u32 sin, u32 cos, u32 aspect, u32 n, u32 f, u32 scale, u32 mtx) {
    Frame fr(sin, cos, aspect, n, f, scale, mtx);
    if (CALLED_FROM(g_mark_apply_camera)) fr.f.lr = dqv::CameraApply_PerspectiveCall;
    if (handle(wide::perspective, fr, O_PERSPECTIVE, "MTX_PerspectiveW")) real(O_PERSPECTIVE, fr);
}

// drawBgTextWrapped(chars, x, y, colour, text, wrap) (windows::bgtext)
int hook_bgtext(u32 chars, u32 x, u32 y, u32 colour, u32 text, u32 wrap) HOOK("_Z17drawBgTextWrappedP12BgCharBufferiiiPKci");
int hook_bgtext(u32 chars, u32 x, u32 y, u32 colour, u32 text, u32 wrap) {
    Frame fr(chars, x, y, colour, text, wrap);
    if (handle(windows::bgtext, fr, O_BGTEXT, "drawBgTextWrapped")) return static_cast<int>(real(O_BGTEXT, fr));
    return static_cast<int>(fr.f.r[0]);
}

// fillCharBufferRect(chars, x, y, w, h, pattern) (windows::bgclear)
void hook_bgclear(u32 chars, u32 x, u32 y, u32 w, u32 h, u32 pattern) HOOK("_Z18fillCharBufferRectP12BgCharBufferiiiij");
void hook_bgclear(u32 chars, u32 x, u32 y, u32 w, u32 h, u32 pattern) {
    Frame fr(chars, x, y, w, h, pattern);
    if (handle(windows::bgclear, fr, O_BGCLEAR, "fillCharBufferRect")) real(O_BGCLEAR, fr);
}

// DsSoundPlayer::playSe(a, se) (sound::play_se: the effects for the app)
int THISCALL hook_play_se(u32 self, u32 a, u32 se) HOOK("_ZN13DsSoundPlayer6playSeEii");
int THISCALL hook_play_se(u32 self, u32 a, u32 se) {
    Frame fr(self, a, se);
    if (handle(sound::play_se, fr, O_PLAY_SE, "DsSoundPlayer::playSe")) return static_cast<int>(real(O_PLAY_SE, fr));
    return static_cast<int>(fr.f.r[0]);
}

// DsSoundPlayer::update() (sound::update: the app's volume scale)
void THISCALL hook_sound_update(u32 self) HOOK("_ZN13DsSoundPlayer6updateEv");
void THISCALL hook_sound_update(u32 self) {
    Frame fr(self);
    if (handle(sound::update, fr, O_SOUND_UPDATE, "DsSoundPlayer::update")) real(O_SOUND_UPDATE, fr);
}

// SoundSeqHandle::setVolume(volume), replaced (sound::set_volume)
void THISCALL hook_set_volume(u32 self, u32 volume) HOOK("_ZN14SoundSeqHandle9setVolumeEi");
void THISCALL hook_set_volume(u32 self, u32 volume) {
    Frame fr(self, volume);
    handle(sound::set_volume, fr, 0, "SoundSeqHandle::setVolume");
}

// SoundSeqHandle::applyVolume(), replaced (sound::apply_volume; PC_HOOKABLE in
// the source keeps every call a call, so all of them come here)
void THISCALL hook_apply_volume(u32 self) HOOK("_ZN14SoundSeqHandle11applyVolumeEv");
void THISCALL hook_apply_volume(u32 self) {
    Frame fr(self);
    handle(sound::apply_volume, fr, 0, "SoundSeqHandle::applyVolume");
}

// ScreenEffectManager::draw() (wide::effect_draw: the party, town and turns
// modules' once-a-frame work on the game thread)
void THISCALL hook_effect_draw(u32 self) HOOK("_ZN19ScreenEffectManager4drawEv");
void THISCALL hook_effect_draw(u32 self) {
    Frame fr(self);
    if (handle(wide::effect_draw, fr, O_EFFECT_DRAW, "ScreenEffectManager::draw")) real(O_EFFECT_DRAW, fr);
}

// status::BattleResult::getItemIndex(entry) (party::item_index: always show drops)
int THISCALL hook_item_index(u32 self, u32 entry) HOOK("_ZN6status12BattleResult12getItemIndexEj");
int THISCALL hook_item_index(u32 self, u32 entry) {
    Frame fr(self, entry);
    if (handle(party::item_index, fr, O_ITEM_INDEX, "BattleResult::getItemIndex"))
        return static_cast<int>(real(O_ITEM_INDEX, fr));
    return static_cast<int>(fr.f.r[0]);
}

// status::HaveStatusInfo::getChange{Strength,Attack,Defence}(item) (party::preview)
unsigned char THISCALL hook_change_strength(u32 self, u32 item) HOOK("_ZN6status14HaveStatusInfo17getChangeStrengthEi");
unsigned char THISCALL hook_change_strength(u32 self, u32 item) {
    Frame fr(self, item);
    if (handle(party::preview<0>, fr, O_PREVIEW0, "getChangeStrength")) return static_cast<unsigned char>(real(O_PREVIEW0, fr));
    return static_cast<unsigned char>(fr.f.r[0]);
}
short THISCALL hook_change_attack(u32 self, u32 item) HOOK("_ZN6status14HaveStatusInfo15getChangeAttackEi");
short THISCALL hook_change_attack(u32 self, u32 item) {
    Frame fr(self, item);
    if (handle(party::preview<1>, fr, O_PREVIEW1, "getChangeAttack")) return static_cast<short>(real(O_PREVIEW1, fr));
    return static_cast<short>(fr.f.r[0]);
}
short THISCALL hook_change_defence(u32 self, u32 item) HOOK("_ZN6status14HaveStatusInfo16getChangeDefenceEi");
short THISCALL hook_change_defence(u32 self, u32 item) {
    Frame fr(self, item);
    if (handle(party::preview<2>, fr, O_PREVIEW2, "getChangeDefence")) return static_cast<short>(real(O_PREVIEW2, fr));
    return static_cast<short>(fr.f.r[0]);
}

// encount::Encount::exec() (play::encount_exec: the encounter rate)
void THISCALL hook_encount_exec(u32 self) HOOK("_ZN7encount7Encount4execEv");
void THISCALL hook_encount_exec(u32 self) {
    Frame fr(self);
    if (handle(play::encount_exec, fr, O_ENCOUNT_EXEC, "Encount::exec")) real(O_ENCOUNT_EXEC, fr);
}

// FldStage::load(name) (wide::stage_load: the room loaded)
void THISCALL hook_stage_load(u32 self, u32 name) HOOK("_ZN8FldStage4loadEPc");
void THISCALL hook_stage_load(u32 self, u32 name) {
    Frame fr(self, name);
    if (handle(wide::stage_load, fr, O_STAGE_LOAD, "FldStage::load")) real(O_STAGE_LOAD, fr);
}

// DqvParticle::isVisible(camera) (wide::prop_view; PC_HOOKABLE keeps every
// call a call)
int THISCALL hook_prop_view(u32 self, u32 camera) HOOK("_ZN11DqvParticle9isVisibleEPN3dss6CameraE");
int THISCALL hook_prop_view(u32 self, u32 camera) {
    Frame fr(self, camera);
    if (handle(wide::prop_view, fr, O_PROP_VIEW, "DqvParticle::isVisible")) return static_cast<int>(real(O_PROP_VIEW, fr));
    return static_cast<int>(fr.f.r[0]);
}

// fld::isMapObjInView(render, far) and fld::boxTestMapObj(pos, rot, scale, box,
// rate) (wide::map_view, box_view; static, kept out of line on the PC by
// PC_HOOKABLE): every map object in view in the wide field
extern "C" int hook_map_view(u32 render, u32 far) HOOK("_ZN3fldL14isMapObjInViewEPNS_10FLD_RENDEREi");
extern "C" int hook_map_view(u32 render, u32 far) {
    Frame fr(render, far);
    if (handle(wide::map_view, fr, O_MAP_VIEW, "fld::isMapObjInView")) return static_cast<int>(real(O_MAP_VIEW, fr));
    return static_cast<int>(fr.f.r[0]);
}
extern "C" int hook_box_view(u32 pos, u32 rot, u32 scale, u32 box, u32 rate) HOOK("_ZN3fldL13boxTestMapObjEP7VecFx32S1_S1_S1_i");
extern "C" int hook_box_view(u32 pos, u32 rot, u32 scale, u32 box, u32 rate) {
    Frame fr(pos, rot, scale, box);
    fr.stack[0] = rate;
    if (handle(wide::box_view, fr, O_BOX_VIEW, "fld::boxTestMapObj")) return static_cast<int>(real(O_BOX_VIEW, fr));
    return static_cast<int>(fr.f.r[0]);
}

// fld::FLDObject::isMapObjInTownView(render) (wide::town_view)
int THISCALL hook_town_view(u32 self, u32 render) HOOK("_ZN3fld9FLDObject18isMapObjInTownViewEPNS_10FLD_RENDERE");
int THISCALL hook_town_view(u32 self, u32 render) {
    Frame fr(self, render);
    if (handle(wide::town_view, fr, O_TOWN_VIEW, "FLDObject::isMapObjInTownView"))
        return static_cast<int>(real(O_TOWN_VIEW, fr));
    return static_cast<int>(fr.f.r[0]);
}

// DisplayCharacter's view cone (wide::chara_cone; PC_HOOKABLE keeps every
// call a call)
int THISCALL hook_chara_cone(u32 self) HOOK("_ZN16DisplayCharacter20unkfunc_dqv_02057098Ev");
int THISCALL hook_chara_cone(u32 self) {
    Frame fr(self);
    if (handle(wide::chara_cone, fr, O_CHARA_CONE, "DisplayCharacter view cone")) return static_cast<int>(real(O_CHARA_CONE, fr));
    return static_cast<int>(fr.f.r[0]);
}

// DisplayCharacter::box_testx1() (wide::chara_box)
int THISCALL hook_chara_box(u32 self) HOOK("_ZN16DisplayCharacter10box_testx1Ev");
int THISCALL hook_chara_box(u32 self) {
    Frame fr(self);
    if (handle(wide::chara_box, fr, O_CHARA_BOX, "DisplayCharacter::box_testx1")) return static_cast<int>(real(O_CHARA_BOX, fr));
    return static_cast<int>(fr.f.r[0]);
}

// MessageWindow::statePrint() (text::print: the text speed)
void THISCALL hook_print(u32 self) HOOK("_ZN13MessageWindow10statePrintEv");
void THISCALL hook_print(u32 self) {
    Frame fr(self);
    if (handle(text::print, fr, O_PRINT, "MessageWindow::statePrint")) real(O_PRINT, fr);
}

// BillboardCharacter::execute() (town::billboard_execute: the run's walk cycle)
void THISCALL hook_billboard(u32 self) HOOK("_ZN18BillboardCharacter7executeEv");
void THISCALL hook_billboard(u32 self) {
    Frame fr(self);
    if (handle(town::billboard_execute, fr, O_BILLBOARD, "BillboardCharacter::execute")) real(O_BILLBOARD, fr);
}

// fld::FieldData::drawBlock() and drawSymbol() (ov005: wide::world_block,
// world_symbols, the world map's ground and symbols for the wide view)
void THISCALL hook_world_block(u32 self) HOOK("_ZN3fld9FieldData9drawBlockEv");
void THISCALL hook_world_block(u32 self) {
    Frame fr(self);
    if (handle(wide::world_block, fr, O_WORLD_BLOCK, "FieldData::drawBlock")) real(O_WORLD_BLOCK, fr);
}
void THISCALL hook_world_symbols(u32 self) HOOK("_ZN3fld9FieldData10drawSymbolEv");
void THISCALL hook_world_symbols(u32 self) {
    Frame fr(self);
    if (handle(wide::world_symbols, fr, O_WORLD_SYMBOLS, "FieldData::drawSymbol")) real(O_WORLD_SYMBOLS, fr);
}

// TownPlayerManager::setCameraRot() (ov001: town::camera_rot, the eased L/R turn)
void THISCALL hook_camera_rot(u32 self) HOOK("_ZN17TownPlayerManager12setCameraRotEv");
void THISCALL hook_camera_rot(u32 self) {
    Frame fr(self);
    if (handle(town::camera_rot, fr, O_CAMERA_ROT, "TownPlayerManager::setCameraRot")) real(O_CAMERA_ROT, fr);
}

// TownActionCalculate::normalMove(position, dirIdx, speed) (static; speed a
// Fix32 by value: a pointer to the caller's copy) (ov001: town::normal_move,
// the run; only TownActionWalk::execute's call)
void hook_normal_move(u32 pos, u32 dir, u32 speed) HOOK("_ZN19TownActionCalculate10normalMoveERN3dss12Fix32Vector3ERsNS0_5Fix32E");
void hook_normal_move(u32 pos, u32 dir, u32 speed) {
    Frame fr(pos, dir, speed);
    if (CALLED_FROM(g_mark_walk)) fr.f.lr = WalkExecute_NormalMoveReturn;
    if (handle(town::normal_move, fr, O_NORMAL_MOVE, "TownActionCalculate::normalMove")) real(O_NORMAL_MOVE, fr);
}

// DqvFieldAction::move(speed, xSpeed, ySpeed) (three Fix32 by value: pointers
// to the caller's copies) (ov005: town::world_move, the run on the world map)
void THISCALL hook_world_move(u32 self, u32 speed, u32 x, u32 y) HOOK("_ZN14DqvFieldAction4moveEN3dss5Fix32ES1_S1_");
void THISCALL hook_world_move(u32 self, u32 speed, u32 x, u32 y) {
    Frame fr(self, speed, x, y);
    if (handle(town::world_move, fr, O_WORLD_MOVE, "DqvFieldAction::move")) real(O_WORLD_MOVE, fr);
}

// ---- the callers, passed through with their frames noted ----
void THISCALL hook_apply_camera(u32 self) HOOK("_ZN3dss6Camera11applyCameraEv");
void THISCALL hook_apply_camera(u32 self) {
    void* prev = g_mark_apply_camera;
    g_mark_apply_camera = __builtin_frame_address(0);
    real_apply_camera(self);
    g_mark_apply_camera = prev;
}
void THISCALL hook_base_calc_position(u32 self) HOOK("_ZN3dss14DualCameraBase12calcPositionEv");
void THISCALL hook_base_calc_position(u32 self) {
    void* prev = g_mark_camera_no;
    g_mark_camera_no = __builtin_frame_address(0);
    real_base_calc_position(self);
    g_mark_camera_no = prev;
}
void THISCALL hook_dual_calc_position(u32 self) HOOK("_ZN3dss10DualCamera12calcPositionEv");
void THISCALL hook_dual_calc_position(u32 self) {
    void* prev = g_mark_camera_no;
    g_mark_camera_no = __builtin_frame_address(0);
    real_dual_calc_position(self);
    g_mark_camera_no = prev;
}
void THISCALL hook_party_draw(u32 self) HOOK("_ZN13TownPartyDraw7executeEv");
void THISCALL hook_party_draw(u32 self) {
    void* prev = g_mark_party_draw;
    g_mark_party_draw = __builtin_frame_address(0);
    real_party_draw(self);
    g_mark_party_draw = prev;
}
// (their 2D pictures are the lower screen's: wide::lower_draw)
void THISCALL hook_board_draw(u32 self) HOOK("_ZN18DqvTownUnk0214baa84drawEv");
void THISCALL hook_board_draw(u32 self) {
    wide::lower_draw = wide::LOWER_BOARD;
    real_board_draw(self);
    wide::lower_draw = wide::LOWER_NONE;
}
void THISCALL hook_tombola_execute(u32 self) HOOK("_ZN18DqvTownUnk0214e56c7executeEv");
void THISCALL hook_tombola_execute(u32 self) {
    wide::lower_draw = wide::LOWER_OTHER;
    real_tombola_execute(self);
    wide::lower_draw = wide::LOWER_NONE;
}
void THISCALL hook_walk_execute(u32 self) HOOK("_ZN14TownActionWalk7executeEv");
void THISCALL hook_walk_execute(u32 self) {
    void* prev = g_mark_walk;
    g_mark_walk = __builtin_frame_address(0);
    real_walk_execute(self);
    g_mark_walk = prev;
}

}  // extern "C"
