// PC host: RetroAchievements (ra_pc.cpp)
#pragma once
#include "pc_host.h"

#include <string>

namespace pcra {
void start();  // after the settings are loaded: the client, its web worker, the saved login
void frame();  // once a game frame on the game thread (answers, rc_client's frame)
void login(const std::string& user, const std::string& password);  // the token is kept, not the password
void logout();
void idle();   // while the game waits (a screen open): answers, rc_client's idle work
}  // namespace pcra
