#pragma once
#include "globaldefs.h"
#include "GameInfo.hpp"
#include "main/dss/DssUtils.hpp"

// DQV's (ov005): the world map's script functions (DQIV's erase_symbol and
// symbol_disp are not here)
int cmd_field_player_set_ship(int* param);
int cmd_set_field_player_pos(int* param);
int cmd_field_dqv_02128838(int* param);        // in the area param[0..3] (param[4]: the check)
int cmd_field_dqv_021288e4(int* param);        // the party member's place by two directions
