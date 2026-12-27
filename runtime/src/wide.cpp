// Widescreen field. The field (DisplayPlugin_DOUBLE3D) draws its 3D on
// alternate frames with two cameras, one per DS screen, and shows the other
// screen from a capture. Here both cameras become one: camera 0 (the lower
// screen's, centred on the hero) with its view widened to 16:9 and zoomed
// out by `zoom`, copied over camera 1 before each use, and camera 1's offset
// from camera 0 set to none (the game recomputes camera 1 from it). The real
// cameras are changed, not a copy: the field also culls and turns its
// sprites with the frame's camera (the pointer at 0x021025d0). The presenter shows the 3D
// render alone on the top display (gl_present.cpp).
#include "rt.h"
#include <cctype>
#include <mutex>
#include <string>
#include "dqv_eur.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace wide {

std::atomic<int> tilt{0};  // degrees added to the field camera's pitch (the app's setting)
u32 original;  // the hooked function's own code (pc/host/hooks_pc.cpp: a marker)

namespace {
float g_zoom = 1.0f;  // > 1: wider field of view

// Camera 0's perspective as the game set it, and what we wrote over it
struct Persp {
    s32 sin, cos, aspect;
};
u32 g_cam;  // the DualCameraBase last widened
Persp g_base, g_written;
s32 g_offset;  // its m_offset and m_dirOffset as the game set them
s16 g_dir_offset;

Persp read(u32 cam) {
    using namespace dqv;
    return {mem::at<s32>(cam + CAM_FOVY_SIN), mem::at<s32>(cam + CAM_FOVY_COS), mem::at<s32>(cam + CAM_ASPECT)};
}
void write(u32 cam, const Persp& p) {
    using namespace dqv;
    mem::at<s32>(cam + CAM_FOVY_SIN) = p.sin;
    mem::at<s32>(cam + CAM_FOVY_COS) = p.cos;
    mem::at<s32>(cam + CAM_ASPECT) = p.aspect;
}
bool same(const Persp& a, const Persp& b) { return a.sin == b.sin && a.cos == b.cos && a.aspect == b.aspect; }

Persp widen(const Persp& b) {
    Persp w = b;
    w.aspect = b.aspect * 4 / 3;  // 4:3 -> 16:9
    if (g_zoom != 1.0f) {
        double t = static_cast<double>(b.sin) / b.cos * g_zoom, r = 4096.0 / std::sqrt(1.0 + t * t);
        w.sin = static_cast<s32>(t * r);
        w.cos = static_cast<s32>(r);
    }
    return w;
}

// The field overlay (ov001) is loaded: its camera function is in place.
// (The intro and title also use the two-screen 3D, with their own cameras.)
bool town_overlay() {
    return mem::at<u32>(dqv::FieldCamera_Update) == dqv::FIELD_CAMERA_CODE0 &&
           mem::at<u32>(dqv::FieldCamera_Update + 8) == dqv::FIELD_CAMERA_CODE2;
}
// The world map's overlay (ov005)
bool world_overlay() {
    return mem::at<u32>(dqv::WorldSystem_Execute) == dqv::WORLD_CODE0 &&
           mem::at<u32>(dqv::WorldSystem_Execute + 4) == dqv::WORLD_CODE1;
}
bool field_overlay() { return town_overlay() || world_overlay(); }
}  // namespace

namespace {
float g_world_zoom = 1.0f;
}

#if 0  // Parked 2026-11-05 (docs/REVIEW.md WASTE-2): files/wide.txt's tuning (the wide view off,
       // its zoom), a finished bring-up tool. Out of the build, kept for reference.
void configure(float shift, float zoom) {
    (void)shift;
    zoom = zoom > 0.1f ? zoom : 1.0f;
    if (world()) g_world_zoom = std::fmin(std::fmax(zoom, 1.0f), WORLD_ZOOM_MAX);  // (on the world map: its zoom)
    else g_zoom = zoom;
}
#endif

// The zoom is kept until it is changed (the owner, 2026-11-12): what the
// stick or Settings last set is written to <files>/zoom.txt (the field's and
// the world map's, a moment after the last change) and read back when the
// app starts, after the starting zoom from Settings.
namespace {
bool g_zoom_loaded;
u32 g_zoom_changed;  // the frame of the last change not yet written (0: none)
void load_zoom() {
    if (g_zoom_loaded) return;
    g_zoom_loaded = true;
    if (FILE* f = fopen((rt_dir() + "/zoom.txt").c_str(), "r")) {
        float z = 0, wz = 0;
        if (fscanf(f, "%f %f", &z, &wz) == 2) {
            g_zoom = std::fmin(std::fmax(z, ZOOM_MIN), ZOOM_MAX);
            g_world_zoom = std::fmin(std::fmax(wz, 1.0f), WORLD_ZOOM_MAX);
            rt_log("wide: zoom %.2f (world map %.2f) as it was left", g_zoom, g_world_zoom);
        }
        fclose(f);
    }
}
void keep_zoom() {
    if (!g_zoom_changed || hw::frames() - g_zoom_changed < 90) return;
    g_zoom_changed = 0;
    if (FILE* f = fopen((rt_dir() + "/zoom.txt").c_str(), "w")) {
        fprintf(f, "%.4f %.4f\n", g_zoom, g_world_zoom);
        fclose(f);
    }
}
}  // namespace

void set_zoom(float zoom) {
    g_zoom = std::fmin(std::fmax(zoom, ZOOM_MIN), ZOOM_MAX);
    if (g_zoom_loaded) g_zoom_changed = hw::frames() | 1;  // (changed in Settings while playing; at the start the kept one comes after)
}

float world_zoom() { return g_world_zoom; }
float view_aspect = 16.0f / 9.0f;

void zoom_by(float axis) {
    load_zoom();
    keep_zoom();
    if (axis > -0.2f && axis < 0.2f) return;  // stick at rest
    if (worldmap::zoom_by(axis)) return;  // the large map's viewer: its own zoom
    g_zoom_changed = hw::frames() | 1;
    if (world()) {  // the world map: its own zoom (flat, from the DS's scale out)
        g_world_zoom = std::fmin(std::fmax(g_world_zoom * std::exp(axis * 0.015f), 1.0f), WORLD_ZOOM_MAX);
        return;
    }
    g_zoom *= std::exp(axis * 0.015f);
    g_zoom = std::fmin(std::fmax(g_zoom, ZOOM_MIN), ZOOM_MAX);
}

namespace {
u32 plugin_type() {
    u32 p = mem::at<u32>(dqv::g_DisplayPlugin);
    if (!mem::in_main(p, 12)) return ~0u;
    return mem::at<u32>(p + 8);
}
bool g_was_live;  // the wide view was on before a menu or dialogue
}  // namespace

// Menus and dialogues in the field (the CAPTURE display): the DS shows captures
// of the 3D there, but the field still draws its 3D every frame (paused, the
// characters included), so the wide view stays live under the windows.
bool capture_mode() { return plugin_type() == dqv::DISPLAY_CAPTURE; }
bool field() {
    if (book() || two_screens()) return false;
    u32 type = plugin_type();
    return (type == dqv::DISPLAY_DOUBLE3D || type == dqv::DISPLAY_CAPTURE) && field_overlay();
}

// The intro: the two-screen 3D outside the field. It places its objects
// for each screen's camera on that screen's frames (the logo goes from one
// to the other), so the screens stay two: each camera is widened to 32:9 and
// the presenter stacks the last frame of each into one 16:9 picture.
// The game's own part number tells a town or world map whose overlay is not
// in yet (the frames of a part change) from the intro.
bool intro() {
    s32 p = part();
    return plugin_type() == dqv::DISPLAY_DOUBLE3D && !field_overlay() && p != dqv::PART_TOWN && p != dqv::PART_FIELD &&
           p != dqv::PART_BOOK && p != dqv::PART_CASINO && p != dqv::PART_SLIME_RACE && p != dqv::PART_WIRELESS;
}

// The Big Book of Beasts (src/main/part/BookPart.cpp), opened from the world map only. Its
// overlay (ov009) is short: the world map's code stays in memory past its end, so
// field_overlay() still finds it there (issue 11: the book shown as the world map, the
// minimap over it).
bool book() { return part() == dqv::PART_BOOK && plugin_type() == dqv::DISPLAY_DOUBLE3D; }

// The casino's games (src/main/part/CasinoPart.cpp), the slime races
// (DqvSlimeRacePart.cpp) and Bruise the Ooze (DqvWirelessPart.cpp: a stylus game, its
// score on the upper screen): a different 3D picture on each DS screen, both needed to play
// (the poker's cards are on the upper one, the slimes run from the lower into the upper).
// The town's code stays in memory, so field_overlay() finds it: taken for the field, the
// view showed the two pictures in turn, a flash on every frame.
bool two_screens() {
    s32 p = part();
    return (p == dqv::PART_CASINO || p == dqv::PART_SLIME_RACE || p == dqv::PART_WIRELESS) && plugin_type() == dqv::DISPLAY_DOUBLE3D;
}

s32 part() { return mem::at<s32>(dqv::g_GlobalDQ4 + dqv::GLOBALDQ4_PART); }

// The world map (its field shows on the lower screen's frames only)
bool world() { return field() && world_overlay(); }

// Its large map (Y): FieldImageMap (src/ov005/window/FieldImageMap.cpp) fading it in,
// showing it or fading it out; the upper screen's frames show it
bool large_map() {
    if (!world()) return false;
    s32 phase = mem::at<s32>(dqv::FieldImageMap_phase);
    return phase >= 5 && phase <= 8;
}

namespace {
bool g_intro_single;  // the last intro camera's two cameras were the same
}  // namespace
bool intro_single() { return intro() && g_intro_single; }

bool start_menus() {
    return plugin_type() != dqv::DISPLAY_DOUBLE3D && mem::at<u32>(dqv::OpeningOverlay) == dqv::OPENING_CODE0 &&
           mem::at<u32>(dqv::OpeningOverlay + 8) == dqv::OPENING_CODE2;
}



// Once per frame: the wide view is on in the field. The party (the hero
// first) is shown on the lower screen's frames only; with one camera it is
// shown every frame (its getDisplayFrame call reads odd: display_frame). Props
// outside the DS view's cone, and characters outside its planes, range or
// box test (one check per camera mode), and characters outside the DS
// camera's cone or box test, are drawn too. A menu or dialogue in the field
// (the CAPTURE display) keeps the view, live.
View update() {
    bool on = field();
    // the props' view test is hooked: prop_view; the map objects' view tests (FLDObject::draw's) are hooked: map_view, town_view, box_view
    // and the characters' (DisplayCharacter::draw's): chara_cone, chara_box
    // and the party shows every frame (display_frame)
    field_on = on;
    View v = on || intro() || book() || two_screens() ? VIEW_LIVE : battle() ? VIEW_BATTLE : VIEW_DS;
    // menus and dialogues (CAPTURE), and the frames between display modes
    // (closing one): the field stays, still, while its overlay is there
    if (!on && v == VIEW_DS && g_was_live && field_overlay() && plugin_type() != dqv::DISPLAY_SINGLE3D)
        v = VIEW_STILL;
    g_was_live = v != VIEW_DS;
    return v;
}

// dss::DualCameraBase::applyG3d(this): in the field, camera 0 widened and
// copied over camera 1 first; elsewhere the cameras the game set (a camera
// widened earlier gets its own perspective back).
u64 apply_g3d(HookFrame* f) {
    using namespace dqv;
    u32 self = f->r[0], c0 = self + DUALCAM_CAM0, c1 = self + DUALCAM_CAM1;
    Persp now = read(c0);
    bool widened = self == g_cam && same(now, g_written);
    if (field()) {
        if (!widened) {  // new camera, or the game set a new perspective
            if (self != g_cam) {
                g_offset = mem::at<s32>(self + DUALCAM_OFFSET);
                g_dir_offset = mem::at<s16>(self + DUALCAM_DIR_OFFSET);
            }
            g_cam = self;
            g_base = now;
        }
        g_written = widen(g_base);
        write(c0, g_written);
        mem::at<s32>(self + DUALCAM_OFFSET) = 0;
        mem::at<s16>(self + DUALCAM_DIR_OFFSET) = 0;
        memcpy(&mem::at<u8>(c1), &mem::at<u8>(c0), DUALCAM_CAM1 - DUALCAM_CAM0);
    }
    if (!(field()) && widened) {
        write(c0, g_base);
        mem::at<s32>(self + DUALCAM_OFFSET) = g_offset;
        mem::at<s16>(self + DUALCAM_DIR_OFFSET) = g_dir_offset;
        g_cam = 0;
    }
    u32 args[4] = {self, 0, 0, 0};
    if (intro()) {
        // the modded build (built from the decompilation) draws the intro as
        // one 16:9 picture with one camera: shown as it is
        g_intro_single = memcmp(&mem::at<u8>(c0), &mem::at<u8>(c1), DUALCAM_CAM1 - DUALCAM_CAM0) == 0;
        if (g_intro_single) {
            dq_call_game(original, os::game_sp(), args);
            return os::resume(f->lr, false);
        }
        // both cameras 32:9 for this call only (the game's values put back)
        s32 a0 = mem::at<s32>(c0 + CAM_ASPECT), a1 = mem::at<s32>(c1 + CAM_ASPECT);
        mem::at<s32>(c0 + CAM_ASPECT) = a0 * 8 / 3;
        mem::at<s32>(c1 + CAM_ASPECT) = a1 * 8 / 3;
        dq_call_game(original, os::game_sp(), args);
        mem::at<s32>(c0 + CAM_ASPECT) = a0;
        mem::at<s32>(c1 + CAM_ASPECT) = a1;
        return os::resume(f->lr, false);
    }
    if (field() && tilt != 0) {
        // both cameras raised or lowered around their target, the distance
        // kept, for this call only (it builds the view from their positions;
        // the game's put back)
        s32 saved[2][3];
        for (int c = 0; c < 2; c++) {
            u32 cam = c ? c1 : c0;
            s32 pos[3], tgt[3];
            for (int i = 0; i < 3; i++) {
                pos[i] = saved[c][i] = mem::at<s32>(cam + CAM_POS + 4 * i);
                tgt[i] = mem::at<s32>(cam + CAM_TARGET + 4 * i);
            }
            double dx = pos[0] - tgt[0], dy = pos[1] - tgt[1], dz = pos[2] - tgt[2];
            double h = std::sqrt(dx * dx + dz * dz), dist = std::sqrt(h * h + dy * dy);
            if (h < 1.0) continue;
            double pitch = std::atan2(dy, h) + tilt * (3.14159265358979 / 180.0);
            pitch = std::fmin(std::fmax(pitch, 0.1), 1.50);
            double nh = dist * std::cos(pitch), ny = dist * std::sin(pitch);
            mem::at<s32>(cam + CAM_POS) = tgt[0] + static_cast<s32>(dx / h * nh);
            mem::at<s32>(cam + CAM_POS + 4) = tgt[1] + static_cast<s32>(ny);
            mem::at<s32>(cam + CAM_POS + 8) = tgt[2] + static_cast<s32>(dz / h * nh);
        }
        dq_call_game(original, os::game_sp(), args);
        for (int c = 0; c < 2; c++)
            for (int i = 0; i < 3; i++) mem::at<s32>((c ? c1 : c0) + CAM_POS + 4 * i) = saved[c][i];
        return os::resume(f->lr, false);
    }
    dq_call_game(original, os::game_sp(), args);
    return os::resume(f->lr, false);
}

// ScreenEffectManager::draw(this), once a frame: notes the manager, whose
// current_ is set while an effect runs. The effects (the battle intro's
// swirl) draw a capture of the 3D, so the DS's own 3D picture is drawn meanwhile.
u32 effect_draw_original;
namespace {
u32 g_effect_mgr;
}
std::atomic<int> force_battle{-1};
std::atomic<int> force_field{-1};
u64 effect_draw(HookFrame* f) {
    g_effect_mgr = f->r[0];
    party::update();  // (a safe point to call the game's own text functions)
    town::update();
    worldmap::update();
    turns::note_icons();
    int tile = force_battle.exchange(-1);
    if (tile >= 0 && field_on) {  // debug: files/battle.txt
        u32 none[4] = {0, 0, 0, 0};
        u32 enc = dq_call_game(dqv::Encount_getSingleton | 1, os::game_sp(), none);
        u32 args[4] = {enc, static_cast<u32>(tile), 0, 0};
        dq_call_game(dqv::Encount_forceBrew | 1, os::game_sp(), args);
        rt_log("wide: battle forced, encounter row %d", tile);
    }
    int type = force_field.exchange(-1);
    if (type >= 0 && field_on) {  // debug: files/field.txt: out of this town as over its edge
        u32 map = mem::at<u32>(dqv::g_Stage + dqv::STAGE_MAP_NO), link = mem::at<u32>(dqv::g_Stage + dqv::STAGE_LINK);
        if (link != 999) {
            rt_log("wide: map %u is not a town with an edge to the world map (link %u)", map, link);
        } else {
            u32 sp = os::game_sp() - 0x20, offset = sp + 0x10;  // a zero offset under the game's stack
            for (u32 k = 0; k < 12; k += 4) mem::at<u32>(offset + k) = 0;
            u32 none[4] = {0, 0, 0, 0};
            u32 mgr = dq_call_game(dqv::ov001_playerManager | 1, sp, none);
            u32 stop[4] = {mgr, 0, 0, 0};
            dq_call_game(dqv::ov001_playerStop | 1, sp, stop);
            u32 args[4] = {dqv::g_MapLink, map, offset, 0};
            dq_call_game(dqv::MapLink_toField | 1, sp, args);
            rt_log("wide: out of map %u to the world map", map);
        }
    }
    return os::resume(effect_draw_original, false);
}
bool screen_effect() { return g_effect_mgr && mem::at<u32>(g_effect_mgr + dqv::SEM_CURRENT) != 0; }

// The minimap's view: from straight above the camera's target (the hero),
// the top of the map the way the camera faces. Eye space (the game's camera)
// to clip space, column-major; radius: world units from the centre to the
// map's edge, as a multiple of the camera's distance.
bool map_matrix(float* m, float radius) {
    using namespace dqv;
    if (!g_cam || !field()) return false;
    u32 c0 = g_cam + DUALCAM_CAM0;
    float d[3];
    for (int i = 0; i < 3; i++)
        d[i] = (mem::at<s32>(c0 + CAM_POS + 4 * i) - mem::at<s32>(c0 + CAM_TARGET + 4 * i)) / 4096.0f;
    float dist = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    if (dist < 1e-3f) return false;
    float sp = d[1] / dist, cp = std::sqrt(std::fmax(0.0f, 1.0f - sp * sp));  // the camera's pitch
    float R = dist * radius, Z = dist * 4.0f;
    float rows[4][4] = {
        {1.0f / R, 0, 0, 0},
        {0, sp / R, -cp / R, -dist * cp / R},
        {0, -cp / Z, -sp / Z, -dist * sp / Z},
        {0, 0, 0, 1},
    };
    for (int r = 0; r < 4; r++)
        for (int c = 0; c < 4; c++) m[c * 4 + r] = rows[r][c];
    return true;
}

// The hero's facing on the minimap, which turns with the camera: its angle
// (0 towards the camera at its default yaw) less the camera's yaw.
void map_heading(float* dir) {
    using namespace dqv;
    dir[0] = 0.0f, dir[1] = 1.0f;
    if (!g_cam || !field()) return;
    u32 c0 = g_cam + DUALCAM_CAM0;
    float dx = (mem::at<s32>(c0 + CAM_POS) - mem::at<s32>(c0 + CAM_TARGET)) / 4096.0f;
    float dz = (mem::at<s32>(c0 + CAM_POS + 8) - mem::at<s32>(c0 + CAM_TARGET + 8)) / 4096.0f;
    float yaw = std::atan2(dx, dz);
    float rel = mem::at<u16>(Hero_Angle) * (6.2831853f / 65536.0f) - yaw;
    dir[0] = std::sin(rel), dir[1] = -std::cos(rel);
}

bool map_world(float* m, float* target, float* dir) {
    using namespace dqv;
    if (!g_cam || !field()) return false;
    u32 c0 = g_cam + DUALCAM_CAM0;
    float P[3], T[3], d[3];
    for (int i = 0; i < 3; i++) {
        P[i] = mem::at<s32>(c0 + CAM_POS + 4 * i) / 4096.0f;
        T[i] = mem::at<s32>(c0 + CAM_TARGET + 4 * i) / 4096.0f;
        d[i] = P[i] - T[i];
    }
    float dist = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    if (dist < 1e-3f) return false;
    float b[3] = {d[0] / dist, d[1] / dist, d[2] / dist};  // eye +z: back from the camera
    float rl = std::sqrt(b[0] * b[0] + b[2] * b[2]);
    if (rl < 1e-3f) return false;
    float r[3] = {b[2] / rl, 0.0f, -b[0] / rl};  // eye +x: right (level)
    float u[3] = {b[1] * r[2] - b[2] * r[1], b[2] * r[0] - b[0] * r[2], b[0] * r[1] - b[1] * r[0]};  // b x r
    for (int i = 0; i < 3; i++) {
        m[0 + i] = r[i];
        m[4 + i] = u[i];
        m[8 + i] = b[i];
        m[12 + i] = P[i];
        target[i] = T[i];
    }
    m[3] = m[7] = m[11] = 0.0f, m[15] = 1.0f;
    float a = mem::at<u16>(Hero_Angle) * (6.2831853f / 65536.0f);
    dir[0] = std::sin(a), dir[1] = -std::cos(a);
    return true;
}

// A world point (units) in the wide view as gx3d draws it: x, y as fractions
// of the view from its top left. Camera 0 as widened (its perspective in
// memory is the wide one), with the camera angle setting's tilt as
// apply_g3d gives it; false behind the camera.
bool project(const float* world, float* out) {
    using namespace dqv;
    if (!g_cam || !field()) return false;
    u32 c0 = g_cam + DUALCAM_CAM0;
    double P[3], T[3];
    for (int i = 0; i < 3; i++) {
        P[i] = mem::at<s32>(c0 + CAM_POS + 4 * i) / 4096.0;
        T[i] = mem::at<s32>(c0 + CAM_TARGET + 4 * i) / 4096.0;
    }
    if (tilt != 0) {
        double dx = P[0] - T[0], dy = P[1] - T[1], dz = P[2] - T[2];
        double h = std::sqrt(dx * dx + dz * dz), dist = std::sqrt(h * h + dy * dy);
        if (h >= 1.0 / 4096) {
            double pitch = std::fmin(std::fmax(std::atan2(dy, h) + tilt * (3.14159265358979 / 180.0), 0.1), 1.50);
            double nh = dist * std::cos(pitch);
            P[0] = T[0] + dx / h * nh, P[1] = T[1] + dist * std::sin(pitch), P[2] = T[2] + dz / h * nh;
        }
    }
    double f[3] = {T[0] - P[0], T[1] - P[1], T[2] - P[2]};  // forward
    double fl = std::sqrt(f[0] * f[0] + f[1] * f[1] + f[2] * f[2]);
    if (fl < 1e-6) return false;
    for (double& v : f) v /= fl;
    double r[3] = {-f[2], 0.0, f[0]};  // right: forward x up (0, 1, 0)
    double rl = std::sqrt(r[0] * r[0] + r[2] * r[2]);
    if (rl < 1e-6) return false;
    r[0] /= rl, r[2] /= rl;
    double u[3] = {r[1] * f[2] - r[2] * f[1], r[2] * f[0] - r[0] * f[2], r[0] * f[1] - r[1] * f[0]};  // right x forward
    double d[3] = {world[0] - P[0], world[1] - P[1], world[2] - P[2]};
    double ex = d[0] * r[0] + d[1] * r[1] + d[2] * r[2], ey = d[0] * u[0] + d[1] * u[1] + d[2] * u[2];
    double ez = d[0] * f[0] + d[1] * f[1] + d[2] * f[2];
    if (ez < 0.1) return false;
    double s = mem::at<s32>(c0 + CAM_FOVY_SIN), c = mem::at<s32>(c0 + CAM_FOVY_COS);
    double aspect = mem::at<s32>(c0 + CAM_ASPECT) / 4096.0;
    if (s <= 0 || c <= 0 || aspect <= 0) return false;
    double t = s / c;  // tan of half the field of view
    out[0] = static_cast<float>(0.5 + 0.5 * ex / (ez * t * aspect));
    out[1] = static_cast<float>(0.5 - 0.5 * ey / (ez * t));
    return true;
}

// Battles: the battle cameras' perspective gets a 16:9 aspect.
u32 perspective_original;

bool battle() {
    return plugin_type() == dqv::DISPLAY_SINGLE3D && mem::at<u32>(dqv::BattleOverlay) == dqv::BATTLE_OVERLAY_CODE0;
}

u64 perspective(HookFrame* f) {
    if (f->lr == dqv::CameraApply_PerspectiveCall && battle())
        f->r[2] = f->r[2] * 4 / 3;  // aspect: 4:3 -> 16:9
    return os::resume(perspective_original, false);
}

// getDisplayFrame(): in the field, the camera number is always 1, so the
// props of both screens' areas are drawn every frame (found by forcing each
// caller: the bed and torches of the upper area came and went with it).
// (Parked 2026-11-05, docs/REVIEW.md OLD-7: the investigation's tools, a log of each
// new caller and files/parity.txt forcing callers; the two fixes found are below.)
#if 0
namespace {
u32 g_forced[64], g_nforced;
bool g_force_all;
u32 g_seen[256], g_nseen;
}  // namespace

void force_odd(const u32* lrs, int n, bool all) {
    g_nforced = 0;
    for (int k = 0; k < n && k < 64; k++) g_forced[g_nforced++] = lrs[k];
    g_force_all = all;
}
#endif

int lower_draw;
namespace {
u32 g_board_frame;  // the display frame that last drew the board's die or a picture
}
bool board_picture() { return field() && g_board_frame && mem::at<u32>(dqv::g_DisplayFrame) - g_board_frame < 4; }

u64 display_frame(HookFrame* f) {
    u32 frame = mem::at<u32>(dqv::g_DisplayFrame), lr = f->lr;
    // the world map's hooks (world_block, world_symbols): the game calls this
    // before it draws, never inside the instructions they replace
    // (and the town's: town.cpp)
    if (field_overlay()) hooks::attach_overlays();
    if (field()) {
        if (lr == dqv::UpdateCameraNo_FrameRead) frame &= ~1u;
        // the party: every frame is the lower screen's (shown, one animation step)
        if (lr == dqv::PartyDraw_FrameRead) frame |= 1;
        // the die, the tombola's ball: the same (drawn on alternate frames they flickered;
        // the board asks only when it has one to draw)
        if (lower_draw == LOWER_BOARD) g_board_frame = frame;
        if (lower_draw != LOWER_NONE) frame |= 1;
    }
    f->r[0] = frame;
    return os::resume(lr, false);
}

// FLDObject::draw's view tests (src/main/fld/FLDObject.cpp), one per camera
// mode: isMapObjInView (distance and the DS view's side planes),
// isMapObjInTownView (a box round the target and the side planes),
// boxTestMapObj (the DS GPU's box test against the DS camera). All pass in the
// wide field (the DS view is narrower than 16:9 and does not follow the zoom)
// and while the area map takes in a new room. Objects behind the camera are
// still clipped by the projection.
int full_room;
volatile bool field_on;
u32 map_view_original, town_view_original, box_view_original;

namespace {
u64 all_in_view(HookFrame* f, u32 original) {
    if (full_room <= 0 && !field_on) return os::resume(original, false);
    f->r[0] = 1;
    return os::resume(f->lr, false);
}
}  // namespace

u64 map_view(HookFrame* f) { return all_in_view(f, map_view_original); }
// the props' (func_0204556c: a cone around the DS camera's direction), in the wide field only
u32 prop_view_original;
u64 prop_view(HookFrame* f) {
    if (!field_on) return os::resume(prop_view_original, false);
    f->r[0] = 1;
    return os::resume(f->lr, false);
}
u64 town_view(HookFrame* f) { return all_in_view(f, town_view_original); }
u64 box_view(HookFrame* f) { return all_in_view(f, box_view_original); }

// DisplayCharacter::draw's view tests (src/main/object/DisplayCharacter.cpp):
// a cone of about 10 degrees around the DS camera's direction, then the DS GPU's
// box test; each returns 1 for a character outside, which is then not drawn. In
// the wide field neither culls (the DS view is narrower than 16:9).
u32 chara_cone_original, chara_box_original;

namespace {
u64 none_culled(HookFrame* f, u32 original) {
    if (!field_on) return os::resume(original, false);
    f->r[0] = 0;
    return os::resume(f->lr, false);
}
}  // namespace

u64 chara_cone(HookFrame* f) { return none_culled(f, chara_cone_original); }
u64 chara_box(HookFrame* f) { return none_culled(f, chara_box_original); }

// FldStage::load(this, name): the room loading (setPath's folder in the object)
namespace {
std::mutex g_stage_lock;
std::string g_stage_path, g_stage_name;
unsigned g_stage_count;

std::string game_string(u32 a, u32 max) {
    std::string r;
    for (u32 k = 0; a && k < max; k++) {
        char c = static_cast<char>(mem::at<u8>(a + k));
        if (!c) break;
        r += c;
    }
    return r;
}
}  // namespace

u32 stage_load_original;

std::string stage(unsigned* count) {
    std::lock_guard<std::mutex> l(g_stage_lock);
    if (count) *count = g_stage_count;
    std::string r = g_stage_path + "_" + g_stage_name;
    for (char& c : r)
        if (!std::isalnum(static_cast<unsigned char>(c))) c = '_';
    return r;
}

// The world map in the wide view (src/ov005/fld/FieldData.cpp): the view is
// the DS screen (256x192 from position_, widened by offset_ on every side) at
// 4:3 in the middle, shown 16:9 and zoomed out by world_zoom (gx3d). The
// hero is in the DS screen's middle. Its half size in world pixels:
namespace {
void world_half_view(u32 self, float* hw, float* hh) {
    float off = static_cast<float>(mem::at<s32>(self + dqv::FIELDDATA_OFFSET));
    *hw = (128.0f + off) * view_aspect * 0.75f * g_world_zoom;
    *hh = (96.0f + off) * g_world_zoom;
}
int floor16(float v) { return static_cast<int>(std::floor(v / 16.0f)); }
}  // namespace

// drawBlock draws the tiles from baseBlock_ - 4 while x - baseBlock_ <= 20
// (y: <= 16): baseBlock_ moved to the first tile needed and the loop's two
// ends patched (cmp r0, #imm8) cover the view, never less than its own
u32 world_block_original;
u32 world_field_data;
u64 world_block(HookFrame* f) {
    u32 self = f->r[0];
    world_field_data = self;
    float hw, hh;
    world_half_view(self, &hw, &hh);
    // tiles from the corner's (its pixel within the tile: 0 to 15)
    int x0 = std::min(floor16(128.0f - hw), -4), x1 = std::max(floor16(144.0f + hw), 20);
    int y0 = std::min(floor16(96.0f - hh), -4), y1 = std::max(floor16(112.0f + hh), 16);
#ifdef DQ5_NATIVE  // (the game built from source: the PC, the Thor's native build)
    // The PC runs drawBlock natively: its loop ends are not code to patch.
    // It runs once per 25 x 21 tiles of the view instead (baseBlock_ moved
    // for each: the tiles are placed by their own numbers, not baseBlock_'s).
    {
        s32& bx = mem::at<s32>(self + dqv::FIELDDATA_BASE_BLOCK);
        s32& by = mem::at<s32>(self + dqv::FIELDDATA_BASE_BLOCK + 4);
        s32 sx = bx, sy = by;
        u32 args[4] = {self, 0, 0, 0};
        for (int ty = y0; ty <= y1; ty += 21)
            for (int tx = x0; tx <= x1; tx += 25) {
                bx = sx + tx + 4, by = sy + ty + 4;
                dq_call_game(world_block_original, os::game_sp(), args);
            }
        bx = sx, by = sy;
        return os::resume(f->lr, false);
    }
#endif
    int ex = std::min(x1 - (x0 + 4), 255), ey = std::min(y1 - (y0 + 4), 255);
    u16& cx = mem::at<u16>(dqv::DrawBlock_EndX);
    u16& cy = mem::at<u16>(dqv::DrawBlock_EndY);
    if ((cx & 0xFF00) != 0x2800 || (cy & 0xFF00) != 0x2800) {
        rt_log("wide: world map drawBlock's loop ends not found (%04x %04x)", cx, cy);
        return os::resume(world_block_original, false);
    }
    if ((cx & 0xFF) != ex || (cy & 0xFF) != ey) {
        cx = static_cast<u16>(0x2800 | ex);
        cy = static_cast<u16>(0x2800 | ey);
        mem::flush_code(dqv::DrawBlock_EndX, dqv::DrawBlock_EndY + 2);
    }
    s32& bx = mem::at<s32>(self + dqv::FIELDDATA_BASE_BLOCK);
    s32& by = mem::at<s32>(self + dqv::FIELDDATA_BASE_BLOCK + 4);
    s32 sx = bx, sy = by;
    bx = sx + x0 + 4, by = sy + y0 + 4;
    u32 args[4] = {self, 0, 0, 0};
    dq_call_game(world_block_original, os::game_sp(), args);
    bx = sx, by = sy;
    return os::resume(f->lr, false);
}

// drawSymbol draws a symbol whose top-left corner is within 64 pixels
// left of / above the DS screen to its right / bottom edge, each widened by
// offset_: offset_ raised for the call to the view's edges (and 16 more)
u32 world_symbols_original;
u64 world_symbols(HookFrame* f) {
    u32 self = f->r[0];
    float hw, hh;
    world_half_view(self, &hw, &hh);
    s32& off = mem::at<s32>(self + dqv::FIELDDATA_OFFSET);
    s32 own = off;
    off = std::max(own, static_cast<s32>(std::ceil(std::max(hw - 128.0f, hh - 96.0f))) + 16);
    u32 args[4] = {self, 0, 0, 0};
    dq_call_game(world_symbols_original, os::game_sp(), args);
    off = own;
    return os::resume(f->lr, false);
}

u64 stage_load(HookFrame* f) {
    {
        std::lock_guard<std::mutex> l(g_stage_lock);
        g_stage_path = game_string(f->r[0] + dqv::FLDSTAGE_PATH, 32);
        g_stage_name = game_string(f->r[1], 64);
        g_stage_count++;
        rt_log("stage: %s/%s", g_stage_path.c_str(), g_stage_name.c_str());
    }
    return os::resume(stage_load_original, false);
}

}  // namespace wide
