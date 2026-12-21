// RetroAchievements (rcheevos' rc_client), casual mode only: achievements.cpp
#pragma once
#include <string>

namespace ra {
void init(const std::string& dir);  // before the game thread starts
void frame();                       // once a game frame, on the game thread
void idle();                        // while the game waits (paused): pings, retries
// the app's services (the Thor's JNI functions in achievements.cpp wrap them)
void set_rom(const std::string& path);  // the cartridge dump rc_client hashes (after init; the PC's --rom)
void login(const std::string& user, const std::string& password);
void login_token(const std::string& user, const std::string& token);
void logout();
std::string status();  // "state \t user \t token \t message \t game"; state 0 out, 1 logging in, 2 in, 3 failed
bool next_request(int& id, std::string& url, std::string& post, std::string& type);  // waits up to 1 s
void response(int id, int status, const std::string& body);  // on the game thread
std::string take_events();  // the HUD's lines since the last call
// The User-Agent of every request to RetroAchievements: "DQVRecompiled/0.1.0
// (Windows 11) rcheevos/x.y" (RetroAchievements' rules for recompilations,
// 2026-12-06: casual only, their set for the original game as it is, and a
// clear User-Agent "Name/Version (System)"). os: "Windows 11", "Android 13"
std::string user_agent(const std::string& os);
}  // namespace ra
