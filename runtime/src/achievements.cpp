// RetroAchievements: rcheevos' rc_client checks the achievement sets' memory
// conditions once a game frame. The game's memory is where the DS has it
// (main RAM at 0x02000000, DTCM at 0x027E0000: rt.h), so the sets made for
// the DS read the same values here. Casual mode (softcore) only.
//
// The web requests go through Java (MainActivity's RA thread):
// nativeRaNextRequest hands one over, nativeRaResponse brings its answer
// back and calls rc_client's callback on that thread. Events for the HUD
// (unlocks, the game's summary) wait in a list HudView takes each frame.
#include "achievements.h"
#include "version.h"
#include "rt.h"

#ifndef DQ5_PC_HOST
#include <jni.h>
#endif

#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <deque>
#include <map>
#include <mutex>
#include <string>

#include <unistd.h>

#include "rc_client.h"
#include "rc_consoles.h"

namespace {

rc_client_t* g_client;
std::string g_rom;

// the requests Java has not taken yet, and those waiting for their answer
struct Request {
    int id;
    std::string url, post, type;
    rc_client_server_callback_t callback;
    void* data;
};
std::mutex g_req_lock;
std::condition_variable g_req_cv;
std::deque<Request> g_queue;
std::map<int, Request> g_waiting;
int g_next_id = 1;

// the state the Settings page shows, and the HUD's events
std::mutex g_state_lock;
int g_state;  // 0 logged out, 1 logging in, 2 logged in, 3 login failed
std::string g_message, g_game;
std::string g_events;

void set_state(int state, const std::string& message) {
    std::lock_guard<std::mutex> l(g_state_lock);
    g_state = state;
    g_message = message;
}

// a line for HudView: kind, title, text, image URL, points (tabs and line ends taken out)
void push_event(const char* kind, const char* title, const char* text, const char* image, const char* points = "") {
    auto clean = [](const char* s) {
        std::string o = s ? s : "";
        for (char& ch : o)
            if (ch == '\t' || ch == '\n' || ch == '\r') ch = ' ';
        return o;
    };
    std::lock_guard<std::mutex> l(g_state_lock);
    g_events += std::string(kind) + "\t" + clean(title) + "\t" + clean(text) + "\t" + clean(image) + "\t" +
                clean(points) + "\n";
}

// rcheevos' DS addresses: 0-0x3FFFFF main RAM, 0x1000000-0x1003FFF DTCM
uint32_t read_memory(uint32_t address, uint8_t* buffer, uint32_t num_bytes, rc_client_t*) {
    u32 base, size, off;
    if (address < mem::MAIN_SIZE) {
        base = mem::MAIN, size = mem::MAIN_SIZE, off = address;
    } else if (address >= 0x1000000 && address < 0x1000000 + mem::DTCM_SIZE) {
        base = mem::DTCM, size = mem::DTCM_SIZE, off = address - 0x1000000;
    } else {
        return 0;
    }
    u32 n = num_bytes < size - off ? num_bytes : size - off;
    memcpy(buffer, mem::ptr(base + off), n);
    return n;
}

void server_call(const rc_api_request_t* request, rc_client_server_callback_t callback, void* data, rc_client_t*) {
    std::lock_guard<std::mutex> l(g_req_lock);
    Request r{g_next_id++, request->url ? request->url : "", request->post_data ? request->post_data : "",
              request->content_type ? request->content_type : "", callback, data};
    g_queue.push_back(r);
    g_req_cv.notify_one();
}

void log_message(const char* message, const rc_client_t*) { rt_log("ra: %s", message); }

void game_summary() {
    const rc_client_game_t* game = rc_client_get_game_info(g_client);
    if (!game || !game->id) return;
    rc_client_user_game_summary_t s;
    rc_client_get_user_game_summary(g_client, &s);
    char line[160], url[256] = "";
    snprintf(line, sizeof(line), "%u of %u achievements unlocked", s.num_unlocked_achievements,
             s.num_core_achievements);
    rc_client_game_get_image_url(game, url, sizeof(url));
    {
        std::lock_guard<std::mutex> l(g_state_lock);
        g_game = std::string(game->title) + ": " + line;
    }
    push_event("game", game->title, line, url);
}

void on_event(const rc_client_event_t* e, rc_client_t*) {
    char url[256] = "", text[160];
    switch (e->type) {
        case RC_CLIENT_EVENT_ACHIEVEMENT_TRIGGERED:
            rc_client_achievement_get_image_url(e->achievement, RC_CLIENT_ACHIEVEMENT_STATE_UNLOCKED, url, sizeof(url));
            snprintf(text, sizeof(text), "%u", e->achievement->points);
            push_event("unlock", e->achievement->title, e->achievement->description, url, text);
            rt_log("ra: unlocked %u %s", e->achievement->id, e->achievement->title);
            game_summary();
            break;
        case RC_CLIENT_EVENT_ACHIEVEMENT_PROGRESS_INDICATOR_SHOW:
        case RC_CLIENT_EVENT_ACHIEVEMENT_PROGRESS_INDICATOR_UPDATE:
            rc_client_achievement_get_image_url(e->achievement, RC_CLIENT_ACHIEVEMENT_STATE_ACTIVE, url, sizeof(url));
            push_event("progress", e->achievement->title, e->achievement->measured_progress, url);
            break;
        case RC_CLIENT_EVENT_GAME_COMPLETED: {
            const rc_client_game_t* game = rc_client_get_game_info(g_client);
            if (game) rc_client_game_get_image_url(game, url, sizeof(url));
            push_event("mastered", game ? game->title : "", "Every achievement unlocked", url);
            break;
        }
        case RC_CLIENT_EVENT_SERVER_ERROR:
            push_event("error", "RetroAchievements", e->server_error->error_message, "");
            break;
        case RC_CLIENT_EVENT_DISCONNECTED:
            push_event("error", "RetroAchievements", "Offline: unlocks will be sent when the connection is back", "");
            break;
        case RC_CLIENT_EVENT_RECONNECTED:
            push_event("info", "RetroAchievements", "Back online: unlocks sent", "");
            break;
        default:
            break;
    }
}

void on_game_loaded(int result, const char* error, rc_client_t* client, void*) {
    if (result == RC_OK) {
        game_summary();
        return;
    }
    const rc_client_game_t* game = rc_client_get_game_info(client);
    std::string m = error ? error : "the game could not be loaded";
    if (result == RC_NO_GAME_LOADED && game && game->hash)
        m = std::string("this ROM is not in RetroAchievements' list (hash ") + game->hash + ")";
    rt_log("ra: game: %s", m.c_str());
    std::lock_guard<std::mutex> l(g_state_lock);
    g_game = "No achievements: " + m;
}

void on_login(int result, const char* error, rc_client_t* client, void*) {
    if (result != RC_OK) {
        set_state(3, error ? error : "login failed");
        rt_log("ra: login failed: %s", error ? error : "?");
        return;
    }
    const rc_client_user_t* user = rc_client_get_user_info(client);
    char m[128];
    snprintf(m, sizeof(m), "%u points (casual)", user ? user->score_softcore : 0);
    set_state(2, m);
    rt_log("ra: logged in as %s", user ? user->display_name : "?");
    {
        std::lock_guard<std::mutex> l(g_state_lock);
        g_game = "Looking up the game...";
    }
    rc_client_begin_identify_and_load_game(client, RC_CONSOLE_NINTENDO_DS, g_rom.c_str(), nullptr, 0,
                                           on_game_loaded, nullptr);
}

// Debug: files/ra_preview.req shows the pop-ups (the game's summary, then the
// first locked achievement as if unlocked): the HUD only, nothing is sent
std::string g_preview;

void preview() {
    game_summary();
    rc_client_achievement_list_t* list = rc_client_create_achievement_list(
        g_client, RC_CLIENT_ACHIEVEMENT_CATEGORY_CORE, RC_CLIENT_ACHIEVEMENT_LIST_GROUPING_LOCK_STATE);
    if (!list) return;
    for (uint32_t b = 0; b < list->num_buckets; b++)
        for (uint32_t i = 0; i < list->buckets[b].num_achievements; i++) {
            const rc_client_achievement_t* a = list->buckets[b].achievements[i];
            if (a->unlocked) continue;
            char url[256] = "", points[16];
            rc_client_achievement_get_image_url(a, RC_CLIENT_ACHIEVEMENT_STATE_UNLOCKED, url, sizeof(url));
            snprintf(points, sizeof(points), "%u", a->points);
            push_event("unlock", a->title, a->description, url, points);
            rc_client_destroy_achievement_list(list);
            return;
        }
    rc_client_destroy_achievement_list(list);
}

#ifndef DQ5_PC_HOST
std::string jstr(JNIEnv* env, jstring s) {
    if (!s) return "";
    const char* c = env->GetStringUTFChars(s, nullptr);
    std::string o = c;
    env->ReleaseStringUTFChars(s, c);
    return o;
}

// UTF-8 for Java (NewStringUTF takes modified UTF-8: an emoji in a title would break it)
jbyteArray bytes(JNIEnv* env, const std::string& s) {
    jbyteArray a = env->NewByteArray(static_cast<jsize>(s.size()));
    env->SetByteArrayRegion(a, 0, static_cast<jsize>(s.size()), reinterpret_cast<const jbyte*>(s.data()));
    return a;
}
#endif

}  // namespace

namespace ra {

void init(const std::string& dir) {
    g_preview = dir + "/ra_preview.req";
    g_rom = dir + "/dqv.nds";  // the cartridge dump (dqv_mod.nds, the modded build, hashes differently)
    g_client = rc_client_create(read_memory, server_call);
    rc_client_enable_logging(g_client, RC_CLIENT_LOG_LEVEL_INFO, log_message);
    rc_client_set_event_handler(g_client, on_event);
    // casual only, never hardcore: RetroAchievements allows recompilations casual unlocks
    // alone (their announcement of 2026-12-06), and our cheats and fast-forward stay
    rc_client_set_hardcore_enabled(g_client, 0);
}

void frame() {
    if (!g_client) return;
    rc_client_do_frame(g_client);
    static unsigned s_frames;
    if (!kRelease && ++s_frames % 30 == 0 && access(g_preview.c_str(), F_OK) == 0) {
        unlink(g_preview.c_str());
        preview();
    }
}

void idle() {
    if (g_client) rc_client_idle(g_client);
}

}  // namespace ra

// The services the app (the Thor's Java below, the PC's pc/host/ra_pc.cpp) uses
namespace ra {

void set_rom(const std::string& path) { g_rom = path; }

void login(const std::string& user, const std::string& password) {
    if (!g_client) return;
    set_state(1, "Logging in...");
    rc_client_logout(g_client);
    rc_client_begin_login_with_password(g_client, user.c_str(), password.c_str(), on_login, nullptr);
}

void login_token(const std::string& user, const std::string& token) {
    if (!g_client) return;
    set_state(1, "Logging in...");
    rc_client_begin_login_with_token(g_client, user.c_str(), token.c_str(), on_login, nullptr);
}

void logout() {
    if (!g_client) return;
    rc_client_logout(g_client);
    set_state(0, "");
    std::lock_guard<std::mutex> l(g_state_lock);
    g_game.clear();
}

std::string status() {
    const rc_client_user_t* user = g_client ? rc_client_get_user_info(g_client) : nullptr;
    std::lock_guard<std::mutex> l(g_state_lock);
    return std::to_string(g_state) + "\t" + (user && g_state == 2 ? user->username : "") + "\t" +
           (user && g_state == 2 ? user->token : "") + "\t" + g_message + "\t" + g_game;
}

bool next_request(int& id, std::string& url, std::string& post, std::string& type) {
    std::unique_lock<std::mutex> l(g_req_lock);
    if (!g_req_cv.wait_for(l, std::chrono::seconds(1), [] { return !g_queue.empty(); })) return false;
    Request r = g_queue.front();
    g_queue.pop_front();
    g_waiting[r.id] = r;
    id = r.id, url = r.url, post = r.post, type = r.type;
    return true;
}

// (on the game thread: rc_client's callbacks run where the game reads memory)
void response(int id, int status, const std::string& body) {
    Request r;
    {
        std::lock_guard<std::mutex> l(g_req_lock);
        auto it = g_waiting.find(id);
        if (it == g_waiting.end()) return;
        r = it->second;
        g_waiting.erase(it);
    }
    rc_api_server_response_t resp;
    resp.body = body.c_str();
    resp.body_length = body.size();
    resp.http_status_code = status;
    r.callback(&resp, r.data);
}

std::string take_events() {
    std::lock_guard<std::mutex> l(g_state_lock);
    std::string e;
    e.swap(g_events);
    return e;
}

std::string user_agent(const std::string& os) {
    char clause[64] = "";  // "rcheevos/x.y": the client library's version, as their integrations send
    if (g_client) rc_client_get_user_agent_clause(g_client, clause, sizeof(clause));
    std::string a = "DQVRecompiled/" DQV_VERSION " (" + os + ")";  // (the plain number: no "(test build)")
    if (clause[0]) a += std::string(" ") + clause;
    rt_log("ra: User-Agent %s", a.c_str());
    return a;
}

}  // namespace ra

#ifndef DQ5_PC_HOST
// The Thor app's JNI functions (MainActivity.nativeRa*, Achievements.java):
// the services above, Java's strings and arrays converted
extern "C" {

JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeRaLogin(JNIEnv* env, jclass, jstring user,
                                                                        jstring password) {
    ra::login(jstr(env, user), jstr(env, password));
}

JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeRaLoginToken(JNIEnv* env, jclass, jstring user,
                                                                             jstring token) {
    ra::login_token(jstr(env, user), jstr(env, token));
}

JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeRaLogout(JNIEnv*, jclass) { ra::logout(); }

// "state 	 user name 	 token 	 message 	 game line"
JNIEXPORT jbyteArray JNICALL Java_com_dq5thor_app_MainActivity_nativeRaStatus(JNIEnv* env, jclass) {
    return bytes(env, ra::status());
}

// the next web request (id, URL, POST data, content type), or null after a second without one
JNIEXPORT jobjectArray JNICALL Java_com_dq5thor_app_MainActivity_nativeRaNextRequest(JNIEnv* env, jclass) {
    int id;
    std::string url, post, type;
    if (!ra::next_request(id, url, post, type)) return nullptr;
    jobjectArray a = env->NewObjectArray(4, env->FindClass("java/lang/String"), nullptr);
    env->SetObjectArrayElement(a, 0, env->NewStringUTF(std::to_string(id).c_str()));
    env->SetObjectArrayElement(a, 1, env->NewStringUTF(url.c_str()));
    env->SetObjectArrayElement(a, 2, env->NewStringUTF(post.c_str()));
    env->SetObjectArrayElement(a, 3, env->NewStringUTF(type.c_str()));
    return a;
}

// a request's answer: HTTP status (negative: no connection, try again), body
JNIEXPORT void JNICALL Java_com_dq5thor_app_MainActivity_nativeRaResponse(JNIEnv* env, jclass, jint id, jint status,
                                                                           jbyteArray body) {
    std::string b;
    if (body) {
        jsize n = env->GetArrayLength(body);
        b.resize(n);
        env->GetByteArrayRegion(body, 0, n, reinterpret_cast<jbyte*>(&b[0]));
    }
    ra::response(id, status, b);
}

// the HUD's events since the last call, a line each (UTF-8), or null: none
JNIEXPORT jbyteArray JNICALL Java_com_dq5thor_app_MainActivity_nativeRaEvents(JNIEnv* env, jclass) {
    std::string e = ra::take_events();
    return e.empty() ? nullptr : bytes(env, e);
}

// os: "Android 13"
JNIEXPORT jstring JNICALL Java_com_dq5thor_app_MainActivity_nativeRaUserAgent(JNIEnv* env, jclass, jstring os) {
    const char* o = env->GetStringUTFChars(os, nullptr);
    std::string a = ra::user_agent(o);
    env->ReleaseStringUTFChars(os, o);
    return env->NewStringUTF(a.c_str());
}

}  // extern "C"
#endif

