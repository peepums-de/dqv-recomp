#pragma once
#include <globaldefs.h>
#include "main/status/MemberStore.hpp"

// DQV: checks of a name typed in (the name entry menus in the overlays call them)
bool isDefaultName(const char* name);              // any character's default name
int isNameOf(const char* name, int playerIndex);   // this character's default name
bool isRepeatedChar(const char* name);             // Japanese: the first character four times
int isNameUsed(const char* name);                  // a party member's or a stored member's name

// DQV (0x0203EA30, 0x0203EA68): a member store record's flags (data_020df6d4)
