// libdq5.so: JNI for MainActivity. The game runs on its own thread (it never
// returns); frames are drawn into the two surfaces with OpenGL ES
// (gl_present.cpp); the game thread paces itself to the DS's 59.83 Hz.
#include "rt.h"
#include "achievements.h"
#include "gx3d.h"
#include "dqv_eur.h"
#include "gl_present.h"
#include "describe.h"
#include "android_host.h"
#include "version.h"
#include "../pre/clear_of_messages.h"

namespace pcarm7 { void save_retry(); }  // (pc/host/pc_host.h)

#include <android/log.h>
#include <android/native_window.h>
#include <android/native_window_jni.h>
#include <jni.h>
#include <pthread.h>
#include <sched.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

#include <algorithm>
#include <sys/stat.h>
#include <atomic>
#include <condition_variable>
#include <cerrno>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>


namespace {

std::string g_dir;
std::mutex g_win_lock;
ANativeWindow* g_win[2];
std::atomic<u32> g_keys{0};
std::atomic<int> g_touch_x{-1}, g_touch_y{0};
u64 g_next_ns;
u64 g_wake_ns;  // when the last pacing sleep ended (0: none to time from)

u64 now_ns() {
    timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return static_cast<u64>(ts.tv_sec) * 1000000000ull + ts.tv_nsec;
}

std::atomic<bool> g_fast{false};
// Battle speed (L/R in a battle, HudView shows it): a battle's frames run this
// many times as fast, only every n-th drawn; fast-forward goes over it
std::atomic<int> g_battle_speed{1};
int speed_now() {
    if (g_fast) return 4;
    int n = g_battle_speed;
    return n > 1 && (wide::part() == dqv::PART_BATTLE || wide::part() == dqv::PART_BATTLE_MENU) ? n : 1;
}
std::mutex g_stop_lock;
std::string g_stop;  // why the game could not start (ahost::stop), "" while it runs
std::atomic<bool> g_paused{false};  // the app is not in front: the game waits
std::atomic<float> g_zoom_axis{0};  // right stick up/down
// HD window layer (HudView.java): the description of what it draws, made
// each frame, read by its thread
std::atomic<bool> g_dof{true};      // the HD-2D depth of field (the app's setting)
std::atomic<bool> g_top_map{true};  // the minimap also on the top screen (the panel's switch)
std::atomic<bool> g_game_info{false};  // the game's state shown over the game (Settings > Gameplay > Game info)
std::mutex g_hud_lock;
std::string g_hud_desc;
u32 g_hud_atlas[windows::ATLAS * windows::ATLAS];  // its sprites (nativeSprites)
u32 g_hud_win[256 * 384];  // the BG menus' contents (windows::window_picture)
u32 g_hud_pic[256 * 384];  // ... and the pictures in them
std::string trim(const std::string& t) {
    size_t a = t.find_first_not_of(' '), b = t.find_last_not_of(' ');
    return a == std::string::npos ? std::string() : t.substr(a, b - a + 1);
}
u32 g_debug_keys;  // files/keys.txt: DS keys (hex) held while it exists
u32 g_tap_keys, g_tap_frames;  // files/tap.txt
// Key presses queued by the app (battle touch buttons): each held for 4
// frames, then 4 frames released
std::mutex g_seq_lock;
std::vector<u32> g_seq;
size_t g_seq_pos;
int g_seq_phase;
u32 seq_keys() {
    std::lock_guard<std::mutex> l(g_seq_lock);
    if (g_seq_phase == 0) {
        if (g_seq_pos >= g_seq.size()) return 0;
        g_seq_phase = 8;
        g_seq_pos++;
    }
    g_seq_phase--;
    u32 k = g_seq_phase >= 4 ? g_seq[g_seq_pos - 1] : 0;
    if (g_seq_phase == 0 && g_seq_pos >= g_seq.size()) g_seq.clear(), g_seq_pos = 0;
    return k;
}

// The debug files in the app's files folder (adb shell touch/echo; docs/HANDOVER.md,
// "Debug files"), read once a second: requests (.req, done then deleted), keys
// and taps, a battle or the world map now, the logs and dumps of the 3D and
// sound. None in a release build (version.h).
void debug_files() {
    if (kRelease) return;
    // dump.req saves main RAM (mainram.bin)
    std::string req = g_dir + "/dump.req";
    if (access(req.c_str(), F_OK) == 0) {
        if (FILE* f = fopen((g_dir + "/mainram.bin").c_str(), "wb")) {
            fwrite(mem::ptr(mem::MAIN), 1, mem::MAIN_SIZE, f);
            fclose(f);
        }
        unlink(req.c_str());
        rt_log("dumped main RAM at frame %llu", static_cast<unsigned long long>(hw::frames()));
    }
    g_debug_keys = 0;
    if (FILE* f = fopen((g_dir + "/keys.txt").c_str(), "r")) {
        if (fscanf(f, "%x", &g_debug_keys) != 1) g_debug_keys = 0;
        fclose(f);
    }
    town::run_debug = g_debug_keys & 0x10000;  // (bit 16: the run button, town.cpp)
    g_debug_keys &= 0xffff;
    // files/tap.txt: DS keys (hex) pressed for 6 frames (or the decimal
    // count after them: "80 16" walks a tile down), once
    if (FILE* f = fopen((g_dir + "/tap.txt").c_str(), "r")) {
        u32 k = 0, n = 6;
        if (fscanf(f, "%x %u", &k, &n) >= 1) g_tap_keys = k, g_tap_frames = n;
        fclose(f);
        unlink((g_dir + "/tap.txt").c_str());
    }
    // Debug: files/battle.txt (an encounter table row, decimal) starts a battle
    // with that row's monsters once the hero is in the field
    if (FILE* f = fopen((g_dir + "/battle.txt").c_str(), "r")) {
        int tile = -1;
        if (fscanf(f, "%d", &tile) == 1 && tile >= 1) wide::force_battle = tile;  // (row 0: no monsters)
        fclose(f);
        unlink((g_dir + "/battle.txt").c_str());
    }
    // Debug: files/field.txt (a field type, 0: the world) takes the hero to the world map
    if (FILE* f = fopen((g_dir + "/field.txt").c_str(), "r")) {
        int type = 0;
        if (fscanf(f, "%d", &type) != 1) type = 0;
        fclose(f);
        unlink((g_dir + "/field.txt").c_str());
        wide::force_field = type;
    }
    // Debug: files/warp.txt (MAP EXIT, decimal: data/MAP's number) takes the hero into that map
    if (FILE* f = fopen((g_dir + "/warp.txt").c_str(), "r")) {
        int map = -1, exit = 0;
        int n = fscanf(f, "%d %d", &map, &exit);
        fclose(f);
        unlink((g_dir + "/warp.txt").c_str());
        if (n >= 1 && map >= 0) town::warp(map, exit);
    }
    // Debug: files/script.txt (a script command a line: its number in hex, its parameters as C
    // numbers), all run in one frame: story flags, the part of the story, the party, a map change
    if (FILE* f = fopen((g_dir + "/script.txt").c_str(), "r")) {
        char line[256];
        std::vector<std::vector<s32>> cmds;
        while (fgets(line, sizeof(line), f)) {
            std::vector<s32> w;
            const char* s = line;
            for (char* e = nullptr;; s = e) {
                long v = strtol(s, &e, w.empty() ? 16 : 0);
                if (e == s) break;
                w.push_back(static_cast<s32>(v));
            }
            if (!w.empty()) cmds.push_back(w);
        }
        fclose(f);
        unlink((g_dir + "/script.txt").c_str());
        town::script_cmds(cmds);
    }
    // Debug: files/shop.txt (a menu type, hex: 0 inn, 1 church, 2-5 shops, f bank) opens that
    // screen as the shopkeeper's script would (dqv::ShopMenuControl), in a town or the world map
    if (FILE* f = fopen((g_dir + "/shop.txt").c_str(), "r")) {
        unsigned type = 0;
        if (fscanf(f, "%x", &type) != 1) type = 0;
        fclose(f);
        unlink((g_dir + "/shop.txt").c_str());
        u32 c = dqv::ShopMenuControl;
        s32 state = mem::at<s32>(c + dqv::SHOPCTRL_STATE), part = wide::part();
        if (!mem::at<u32>(c) || (state != 0 && state != dqv::SHOPCTRL_DONE) ||
            (part != dqv::PART_TOWN && part != dqv::PART_FIELD)) {
            rt_log("shop: not now (vtable %08x, state %d, part %d)", mem::at<u32>(c), state, part);
        } else {
            mem::at<u32>(c + dqv::SHOPCTRL_TYPE) = type;
            mem::at<s32>(c + dqv::SHOPCTRL_STATE) = dqv::SHOPCTRL_REQUEST;
            rt_log("shop: menu type %#x opened", type);
        }
    }
    gx3d::debug_log = access((g_dir + "/gxlog.txt").c_str(), F_OK) == 0;
    gx3d::water_debug = 0;  // Debug: files/waterdebug.txt = a number: the HD water's debug view (-1: off)
    if (FILE* f = fopen((g_dir + "/waterdebug.txt").c_str(), "r")) {
        if (fscanf(f, "%d", &gx3d::water_debug) != 1) gx3d::water_debug = 0;
        fclose(f);
    }
    // Debug: files/gxids.txt = a name: the next HD frame's batches, each in its own colour,
    // to files/gxids_NAME.rgba, .txt and _tex.bin (gx3d::ids_dump)
    if (FILE* f = fopen((g_dir + "/gxids.txt").c_str(), "r")) {
        char name[32] = "x";
        if (fscanf(f, "%31s", name) < 1) strcpy(name, "x");
        fclose(f);
        unlink((g_dir + "/gxids.txt").c_str());
        gx3d::ids_dump = g_dir + "/gxids_" + name;
    }
    // Debug: files/gxdump.txt = a name: the next frame's 3D commands (after the next swap) to files/gxdump_NAME.txt
    if (FILE* f = fopen((g_dir + "/gxdump.txt").c_str(), "r")) {
        char name[32] = "x";
        int frames = 1;
        if (fscanf(f, "%31s %d", name, &frames) < 1) strcpy(name, "x");
        gx3d::dump_frames = frames > 0 ? frames : 1;
        fclose(f);
        unlink((g_dir + "/gxdump.txt").c_str());
        if (!gx3d::dump_file) gx3d::dump_file = fopen((g_dir + "/gxdump_" + name + ".txt").c_str(), "w");
    }
    sound::log_effects = access((g_dir + "/selog.txt").c_str(), F_OK) == 0;
}


// The game thread on the big cores: the system gives the app cores 0-2 and
// 5-6 (7, the prime core, is refused), shared with the audio, render and
// binder threads and the 1 ms tick, whose wakeups preempt it (slow frames:
// busy up to 26 ms for 9 ms of CPU). Our helper threads go to the little
// cores (set_cores(0x07)).
}  // namespace
// The calling thread's cores (bit n: core n); false when the system refuses
bool set_cores(u32 mask) {
    cpu_set_t set;
    CPU_ZERO(&set);
    for (int c = 0; c < 8; c++)
        if (mask & (1u << c)) CPU_SET(c, &set);
    return sched_setaffinity(0, sizeof(set), &set) == 0;
}
namespace {

void pin_game_thread() {
    u32 mask = 0x60;  // the big cores the app may use (5, 6): the little ones (0-2) are a third as fast
    int r = set_cores(mask) ? 0 : -1;
    int err = errno;
    char allowed[64] = "?";
    char path[64];
    snprintf(path, sizeof(path), "/proc/self/task/%ld/status", static_cast<long>(syscall(SYS_gettid)));
    if (FILE* f = fopen(path, "r")) {
        char line[128];
        while (fgets(line, sizeof(line), f))
            if (strncmp(line, "Cpus_allowed_list:", 18) == 0) {
                snprintf(allowed, sizeof(allowed), "%s", line + 18 + strspn(line + 18, " \t"));
                allowed[strcspn(allowed, "\n")] = 0;
            }
        fclose(f);
    }
    rt_log("game thread: cores %02x %s (%s), now allowed %s", mask, r == 0 ? "set" : "refused", r == 0 ? "ok" : strerror(err),
           allowed);
}

void* game_thread(void*) {
    thor::run(g_dir);
}

}  // namespace


namespace ahost {
const std::string& dir() { return g_dir; }
int speed_now() { return ::speed_now(); }
bool fast() { return g_fast; }
float zoom_axis() { return g_zoom_axis; }
bool dof() { return g_dof; }
bool top_map() { return g_top_map; }
bool game_info() { return g_game_info; }
u32 keys() {
    u32 tap = g_tap_frames ? g_tap_keys : 0;
    if (g_tap_frames) g_tap_frames--;
    return g_keys.load() | g_debug_keys | tap | seq_keys();
}
bool touch(int& x, int& y) {
    int tx = g_touch_x.load();
    x = tx, y = g_touch_y.load();
    return tx >= 0;
}
void publish_hud(std::string& desc, const u32* atlas, bool hud) {
    std::lock_guard<std::mutex> l(g_hud_lock);
    g_hud_desc.swap(desc);
    if (hud) memcpy(g_hud_atlas, atlas, sizeof(g_hud_atlas));
    if (hud && !windows::window_picture(g_hud_win, g_hud_pic)) {
        memset(g_hud_win, 0, sizeof(g_hud_win));
        memset(g_hud_pic, 0, sizeof(g_hud_pic));
    } else if (hud) {
        describe::mend_text(g_hud_win);
    }
}
void debug_files() { ::debug_files(); }
void pause_wait() {
    if (!g_paused) return;
    rt_log("paused at frame %llu", static_cast<unsigned long long>(hw::frames()));
    while (g_paused) {
        timespec ts{0, 50000000};
        nanosleep(&ts, nullptr);
        ra::idle();  // (its pings and retries)
        pcarm7::save_retry();
    }
    rt_log("resumed");
}
void stop(const char* why) {
    {
        std::lock_guard<std::mutex> l(g_stop_lock);
        g_stop = why;
    }
    for (;;) {  // (the app ends the process: MainActivity.stopMessage)
        timespec ts{1, 0};
        nanosleep(&ts, nullptr);
    }
}
void pin_game_thread() { ::pin_game_thread(); }
}  // namespace ahost
extern "C" {

JNIEXPORT jboolean JNICALL Java_com_dq5thor_app_MainActivity_nativeStart(JNIEnv* env, jclass, jstring dir) {
    const char* d = env->GetStringUTFChars(dir, nullptr);
    g_dir = d;
    env->ReleaseStringUTFChars(dir, d);
    rt_log("Dragon Quest V Recompiled %s", DQV_VERSION_TEXT);
    ra::init(g_dir);
    pthread_attr_t attr;
    pthread_attr_init(&attr);
    // the game thread's stack clear of the game's message numbers (a menu
    // text on it is told from one: runtime/pre/clear_of_messages.h), with a
    // guard page below
    const size_t stack = 16 << 20, guard = 0x4000;
    char* mem = static_cast<char*>(dq5_map_clear_of_messages(stack + guard, PROT_READ | PROT_WRITE));
    if (mem == MAP_FAILED) {
        rt_log("no memory for the game thread's stack");
        return JNI_FALSE;
    }
    mprotect(mem, guard, PROT_NONE);
    pthread_attr_setstack(&attr, mem + guard, stack);
    pthread_t t;
    bool ok = pthread_create(&t, &attr, game_thread, nullptr) == 0;
    pthread_attr_destroy(&attr);
    return ok ? JNI_TRUE : JNI_FALSE;
}

JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetSurface(JNIEnv* env, jclass, jint which,
                                                                          jobject surface) {
    std::lock_guard<std::mutex> l(g_win_lock);
    if (which < 0 || which > 1) return;
    if (g_win[which]) ANativeWindow_release(g_win[which]);
    g_win[which] = surface ? ANativeWindow_fromSurface(env, surface) : nullptr;
    glp::set_window(which, g_win[which]);
    if (g_win[which] && which == 1) {
        int w = ANativeWindow_getWidth(g_win[which]), h = ANativeWindow_getHeight(g_win[which]);
        ANativeWindow_setBuffersGeometry(g_win[which], w, h, WINDOW_FORMAT_RGBX_8888);
    }
}

// Party for the panel (describe.cpp; read straight from game memory: a torn read
// only shows one odd number for half a second)
JNIEXPORT jintArray JNICALL Java_com_dq5thor_app_MainActivity_nativeParty(JNIEnv* env, jclass, jobjectArray names) {
    std::string n[4];
    std::vector<s32> out = describe::party(n);
    for (int i = 0; i < out[0]; i++) env->SetObjectArrayElement(names, i, env->NewStringUTF(n[i].c_str()));
    jintArray a = env->NewIntArray(static_cast<jsize>(out.size()));
    env->SetIntArrayRegion(a, 0, static_cast<jsize>(out.size()), reinterpret_cast<const jint*>(out.data()));
    return a;
}

// The member's equipment (the n-th shown, as nativeParty): "type	name	cursed" lines
// The monster book: "entry\tname\tkills\tdrops\texp\tgold\tdrop\tmet" lines (drop "?": not known yet)
JNIEXPORT jstring JNICALL Java_com_dq5thor_app_MainActivity_nativeBestiary(JNIEnv* env, jclass) {
    return env->NewStringUTF(party::bestiary().c_str());
}

JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetPlay(JNIEnv*, jclass, jint encounters, jint exp,
                                                                       jint gold, jboolean heal) {
    play::heal_on_level = heal;
    play::encounters = std::max(0, std::min(3, static_cast<int>(encounters)));
    play::exp_mult = std::max(1, std::min(10, static_cast<int>(exp)));
    play::gold_mult = std::max(1, std::min(10, static_cast<int>(gold)));
}

JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetCheats(JNIEnv*, jclass, jint flags) {
    play::set_cheats(flags);
}

JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeCheatAction(JNIEnv*, jclass, jint what) {
    play::action(what);
}

JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeRename(JNIEnv* env, jclass, jstring name) {
    const char* s = env->GetStringUTFChars(name, nullptr);
    std::string n;
    for (const char* c = s; *c && n.size() < 8; c++)
        if (*c >= 32 && *c < 127) n += *c;
    env->ReleaseStringUTFChars(name, s);
    while (!n.empty() && n.back() == ' ') n.pop_back();
    if (!n.empty()) play::rename(n);
}

// The app's Settings asked for from inside the game (Misc > Settings, the
// title menu's Settings row): "" none, else the game's words for its own
// three rows, "speed\tbgm\tse\tfast\tslow\tlow\thigh" (once per request)
JNIEXPORT jstring JNICALL Java_com_dq5thor_app_MainActivity_nativeTakeSettings(JNIEnv* env, jclass) {
    return env->NewStringUTF(party::take_settings().c_str());
}

// The game's own settings (0 battle message speed, 1 BGM volume, 2 SE volume;
// 0-4): value -1 reads, else sets (applied on the game thread)
JNIEXPORT jint JNICALL Java_com_dq5thor_app_MainActivity_nativeGameOption(JNIEnv*, jclass, jint which, jint value) {
    return party::game_option(which, value);
}

JNIEXPORT jstring JNICALL Java_com_dq5thor_app_MainActivity_nativeHeroName(JNIEnv* env, jclass) {
    return env->NewStringUTF(play::hero_name().c_str());
}

JNIEXPORT jstring JNICALL Java_com_dq5thor_app_MainActivity_nativeItems(JNIEnv* env, jclass) {
    return env->NewStringUTF(party::items().c_str());
}

JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeGiveItem(JNIEnv*, jclass, jint item, jint count) {
    party::give(item, count);
}

JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeFightAgain(JNIEnv*, jclass, jint entry) {
    party::fight_again(entry);
}

JNIEXPORT jstring JNICALL Java_com_dq5thor_app_MainActivity_nativeStopMessage(JNIEnv* env, jclass) {
    std::lock_guard<std::mutex> l(g_stop_lock);
    return env->NewStringUTF(g_stop.c_str());
}

JNIEXPORT jstring JNICALL Java_com_dq5thor_app_MainActivity_nativeCheatResult(JNIEnv* env, jclass) {
    return env->NewStringUTF(party::take_result().c_str());
}

JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetItems(JNIEnv*, jclass, jboolean alwaysDrops,
                                                                        jboolean equipSort) {
    party::always_drops = alwaysDrops;
    party::equip_sort = equipSort ? 1 : 0;
}

// The panel's extras (party::extras): status, next actions, walking effects, item previews
JNIEXPORT jstring JNICALL Java_com_dq5thor_app_MainActivity_nativeExtras(JNIEnv* env, jclass) {
    return env->NewStringUTF(((describe::has_map() ? "G\t1\n" : "") + party::extras()).c_str());
}

JNIEXPORT jstring JNICALL Java_com_dq5thor_app_MainActivity_nativeEquipment(JNIEnv* env, jclass, jint member) {
    return env->NewStringUTF(party::equipment(member).c_str());
}

// The panel's info line: [gold, play time in seconds]; empty before an adventure log is loaded
JNIEXPORT jintArray JNICALL Java_com_dq5thor_app_MainActivity_nativeInfo(JNIEnv* env, jclass) {
    if (!hw::frames() || !dqv::adventure_loaded()) return env->NewIntArray(0);
    jint out[2] = {static_cast<jint>(mem::at<u32>(dqv::g_Party + dqv::PARTY_GOLD)),
                   static_cast<jint>(mem::at<u32>(dqv::GamePlayTime) / 60)};
    jintArray a = env->NewIntArray(2);
    env->SetIntArrayRegion(a, 0, 2, out);
    return a;
}

// The monster name file ("MPT0", 246 entries of 6 bytes: id, length,
// offset/4 into the text after the table; "@4" singular "@5" ...). It is
// loaded on the heap: found by scanning, then re-checked.
u32 monster_names() {
    static u32 cached;
    auto ok = [](u32 a) {
        return mem::at<u32>(a) == 0x3054504D && mem::at<u32>(a + 0x10) == dqv::MONSTER_NAMES_COUNT &&
               mem::at<u32>(a + 0x14) == 0x20;
    };
    if (cached && ok(cached)) return cached;
    cached = 0;
    // (not found: not looked for again for a second; the panel asks for each
    // monster three times a second, and a scan reads all 4 MB)
    static u64 s_failed_at;
    static bool s_failed;
    if (s_failed && hw::frames() - s_failed_at < 60) return 0;
    for (u32 a = mem::MAIN; a < mem::MAIN + mem::MAIN_SIZE; a += 4)
        if (ok(a)) return s_failed = false, cached = a;
    s_failed = true, s_failed_at = hw::frames();
    return 0;
}

void monster_name(u32 entry, char* out, int size) {
    out[0] = 0;
    u32 m = monster_names();
    if (!m || entry >= dqv::MONSTER_NAMES_COUNT) return;
    u32 e = m + 0x20 + 6 * entry;
    u32 len = mem::at<u16>(e + 2), text = m + 0x20 + dqv::MONSTER_NAMES_COUNT * 6 + mem::at<u16>(e + 4) * 4;
    int n = 0;
    bool in = false;
    for (u32 k = 0; k + 1 < len && n < size - 1; k++) {
        char c = static_cast<char>(mem::at<u8>(text + k)), c2 = static_cast<char>(mem::at<u8>(text + k + 1));
        if (c == '@') {
            if (in) break;
            if (c2 == '4') in = true;
            k++;
            continue;
        }
        if (in && c != ';' && c >= 32 && c < 127) out[n++] = c;
    }
    out[n] = 0;
}

// Battle for the panel: [count, then per monster: hp, hpMax] and names;
// count -1 when not in a battle.
JNIEXPORT jintArray JNICALL Java_com_dq5thor_app_MainActivity_nativeBattle(JNIEnv* env, jclass, jobjectArray names) {
    jint out[1 + 2 * dqv::MONSTER_MAX];
    out[0] = -1;
    int n = 0;
    // A monster's maximum is the HP it began the battle with: the game rolls each
    // one's HP below its table value (+2 at MONSTER_HP), which the bar used to take,
    // so enemies looked hurt from the start. Kept per slot (and species) while the
    // battle lasts; a heal past it raises it.
    static u32 s_species[dqv::MONSTER_MAX], s_max[dqv::MONSTER_MAX];
    if (hw::frames() && mem::at<u32>(dqv::g_Monsters) == game_vtable(dqv::MONSTERS_VTABLE)) {
        out[0] = 0;
        for (u32 k = 0; k < dqv::MONSTER_MAX; k++) {
            u32 m = dqv::MONSTER_SLOTS + k * dqv::MONSTER_SIZE;
            u32 species = mem::at<u32>(m + dqv::MONSTER_SPECIES);
            u32 hp = mem::at<u16>(m + dqv::MONSTER_HP), hpTable = mem::at<u16>(m + dqv::MONSTER_HP + 2);
            if (!species || species > dqv::MONSTER_NAMES_COUNT || !hpTable || hpTable > 60000) {
                s_species[k] = 0;
                continue;
            }
            if (s_species[k] != species) s_species[k] = species, s_max[k] = hp;
            s_max[k] = std::max(s_max[k], hp);
            char name[40];
            monster_name(species - 1, name, sizeof(name));
            env->SetObjectArrayElement(names, n, env->NewStringUTF(name));
            out[1 + 2 * n] = hp;
            out[2 + 2 * n] = std::max<u32>(s_max[k], 1);
            n++;
        }
        out[0] = n;
    } else {
        for (u32 k = 0; k < dqv::MONSTER_MAX; k++) s_species[k] = 0;  // the next battle starts afresh
    }
    int size = 1 + 2 * n;
    jintArray a = env->NewIntArray(size);
    env->SetIntArrayRegion(a, 0, size, out);
    return a;
}

JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetFast(JNIEnv*, jclass, jboolean fast) {
    g_fast = fast;
    sound::fast = fast;
}

// Battle speed: 1 normal, 2 fast, 3 very fast, 4 ultra-fast
JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetBattleSpeed(JNIEnv*, jclass, jint speed) {
    g_battle_speed = std::max(1, std::min(4, static_cast<int>(speed)));
}

// The app's volume scales (percent): music, sound effects, music while fast-forwarding
JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetSound(JNIEnv*, jclass, jint music, jint effects,
                                                                        jint fast_music) {
    sound::music_percent = std::max(0, std::min(100, static_cast<int>(music)));
    sound::effects_percent = std::max(0, std::min(100, static_cast<int>(effects)));
    sound::fast_music_percent = std::max(0, std::min(100, static_cast<int>(fast_music)));
}

// Camera: starting zoom (percent field of view), tilt (degrees); the HD-2D depth of field
JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetCamera(JNIEnv*, jclass, jint zoom, jint tilt,
                                                                         jboolean dof) {
    if (zoom > 0) wide::set_zoom(zoom / 100.0f);  // 0: keep the stick's zoom
    wide::tilt = std::max(-30, std::min(40, static_cast<int>(tilt)));
    g_dof = dof;
}

// The town (town.cpp): free and eased camera turning, the party talk mark, the run's speed (percent)
JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetTown(JNIEnv*, jclass, jboolean freeTurn,
                                                                       jboolean smoothTurn, jboolean mark, jint run) {
    town::free_turn = freeTurn;
    town::smooth_turn = smoothTurn;
    town::mark_on = mark;
    town::run_percent = std::max(100, std::min(300, static_cast<int>(run)));
}

// The battle's turn order bar (turns.cpp)
JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetTurnOrder(JNIEnv*, jclass, jboolean on) {
    turns::on = on;
}

// A turn order portrait: w, h, then ARGB pixels; null: none
JNIEXPORT jintArray JNICALL Java_com_dq5thor_app_HudView_nativePortrait(JNIEnv* env, jclass, jstring key) {
    const char* k = env->GetStringUTFChars(key, nullptr);
    std::string s = k ? k : "";
    if (k) env->ReleaseStringUTFChars(key, k);
    std::vector<u32> px;
    int w = 0, h = 0;
    if (!turns::portrait(s, px, w, h)) return nullptr;
    jintArray out = env->NewIntArray(static_cast<jsize>(2 + px.size()));
    if (!out) return nullptr;
    jint wh[2] = {w, h};
    env->SetIntArrayRegion(out, 0, 2, wh);
    env->SetIntArrayRegion(out, 2, static_cast<jsize>(px.size()), reinterpret_cast<const jint*>(px.data()));
    return out;
}

// The run button held (or switched on)
JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetRun(JNIEnv*, jclass, jboolean on) {
    town::run_held = on;
}

// The version Settings shows (version.h)
JNIEXPORT jstring JNICALL Java_com_dq5thor_app_MainActivity_nativeVersion(JNIEnv* env, jclass) {
    return env->NewStringUTF(DQV_VERSION_TEXT);
}

// Travel (Settings > Cheats): the Zoom list, "destination\tname\tvisited" lines; a trip
JNIEXPORT jstring JNICALL Java_com_dq5thor_app_MainActivity_nativeTravelList(JNIEnv* env, jclass) {
    return env->NewStringUTF(town::places().c_str());
}
JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeTravel(JNIEnv*, jclass, jint dest) {
    town::travel(dest);
}

// HD water and its reflections (gx3d)
JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetWater(JNIEnv*, jclass, jboolean on, jboolean reflect) {
    gx3d::water_on = on;
    gx3d::water_reflect = reflect;
}

// The lighting (gx3d::hd_lighting): rooms by their windows and flames, the open air by a sun
JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetLighting(JNIEnv*, jclass, jboolean on) {
    gx3d::hd_lighting = on;
}

// The message text's speed: print steps a frame (1: the game's own, text::INSTANT: a line a frame)
JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetTextSpeed(JNIEnv*, jclass, jint speed) {
    text::speed = std::max(1, std::min(text::INSTANT, static_cast<int>(speed)));
}

// The sound effects the game started since the last call (SEQ_SE indices)
JNIEXPORT jint JNICALL Java_com_dq5thor_app_Haptics_nativeSoundEffects(JNIEnv* env, jclass, jintArray out) {
    u16 ids[64];
    int n = sound::effects(ids, std::min(64, static_cast<int>(env->GetArrayLength(out))));
    jint v[64];
    for (int k = 0; k < n; k++) v[k] = ids[k];
    if (n) env->SetIntArrayRegion(out, 0, n, v);
    return n;
}

JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetPaused(JNIEnv*, jclass, jboolean p) { g_paused = p; }

JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetZoom(JNIEnv*, jclass, jfloat axis) {
    g_zoom_axis = axis;
}

JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetTopMap(JNIEnv*, jclass, jboolean on) { g_top_map = on; }
JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetGameInfo(JNIEnv*, jclass, jboolean on) { g_game_info = on; }

// Queues DS key presses (one key mask each), pressed one after another
JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativePressKeys(JNIEnv* env, jclass, jintArray keys) {
    jsize n = env->GetArrayLength(keys);
    std::vector<jint> k(static_cast<size_t>(n));
    env->GetIntArrayRegion(keys, 0, n, k.data());
    std::lock_guard<std::mutex> l(g_seq_lock);
    for (jint v : k) g_seq.push_back(static_cast<u32>(v));
}

// The description with its frame's sprite sheet (ARGB, ATLAS x ATLAS)
JNIEXPORT jbyteArray JNICALL Java_com_dq5thor_app_HudView_nativeHudSprites(JNIEnv* env, jclass, jintArray atlas) {
    std::string d;
    {
        std::lock_guard<std::mutex> l(g_hud_lock);
        d = g_hud_desc;
        env->SetIntArrayRegion(atlas, 0, windows::ATLAS * windows::ATLAS, reinterpret_cast<const jint*>(g_hud_atlas));
    }
    jbyteArray a = env->NewByteArray(static_cast<jsize>(d.size()));
    env->SetByteArrayRegion(a, 0, static_cast<jsize>(d.size()), reinterpret_cast<const jbyte*>(d.data()));
    return a;
}

// The BG menus' contents (256x384 ARGB) into `px`, the pictures in them into `pictures`
JNIEXPORT void JNICALL Java_com_dq5thor_app_HudView_nativeHudWindows(JNIEnv* env, jclass, jintArray px,
                                                                    jintArray pictures) {
    std::lock_guard<std::mutex> l(g_hud_lock);
    env->SetIntArrayRegion(px, 0, 256 * 384, reinterpret_cast<const jint*>(g_hud_win));
    env->SetIntArrayRegion(pictures, 0, 256 * 384, reinterpret_cast<const jint*>(g_hud_pic));
}

// What the HD layer draws now (UTF-8 bytes: runtime/src/describe.cpp)
// A glyph of the game's own font (describe.cpp); null without a font
JNIEXPORT jintArray JNICALL Java_com_dq5thor_app_HudView_nativeGlyph(JNIEnv* env, jclass, jint code) {
    std::vector<u32> out;
    if (!describe::glyph(code, out)) return nullptr;
    jintArray a = env->NewIntArray(static_cast<jsize>(out.size()));
    env->SetIntArrayRegion(a, 0, static_cast<jsize>(out.size()), reinterpret_cast<const jint*>(out.data()));
    return a;
}

JNIEXPORT jbyteArray JNICALL Java_com_dq5thor_app_HudView_nativeHud(JNIEnv* env, jclass) {
    std::string d;
    {
        std::lock_guard<std::mutex> l(g_hud_lock);
        d = g_hud_desc;
    }
    jbyteArray a = env->NewByteArray(static_cast<jsize>(d.size()));
    env->SetByteArrayRegion(a, 0, static_cast<jsize>(d.size()), reinterpret_cast<const jbyte*>(d.data()));
    return a;
}

JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeSetKeys(JNIEnv*, jclass, jint keys) {
    g_keys = static_cast<u32>(keys);
}

JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeTouch(JNIEnv*, jclass, jboolean down, jint x,
                                                                     jint y) {
    g_touch_y = y;
    g_touch_x = down ? x : -1;
}

JNIEXPORT jint JNICALL Java_com_dq5thor_app_MainActivity_nativeReadAudio(JNIEnv* env, jclass, jshortArray buf,
                                                                         jint frames, jint queued) {
    static bool s_pinned;  // the audio thread off the game thread's cores
    if (!s_pinned) s_pinned = true, rt_log("audio thread: little cores %s", set_cores(0x07) ? "set" : "refused");
    jshort* p = env->GetShortArrayElements(buf, nullptr);
    int n = hw::read_audio(reinterpret_cast<s16*>(p), frames, queued);
    env->ReleaseShortArrayElements(buf, p, 0);
    return n;
}

}  // extern "C"
