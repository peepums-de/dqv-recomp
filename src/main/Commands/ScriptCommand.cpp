// Dragon Quest V: from DQIV-DECOMP's src/main/Commands/ScriptCommand.cpp (checkCommandType,
// CommandFunction) and CommonCommand.cpp (the fades, the music commands,
// cmd_is_trigger_forward), changed to DQV's.
// DQV numbers its commands anew (0x1BC of them); the switch runs commands of
// main and of the town (ov001) and field (ov005) overlays.
#pragma ipa file
#pragma thumb on
#include "main/Commands/CommonCommand.hpp"
#pragma thumb off
#include "main/Commands/CommonScriptCommand.hpp"
#include "main/Commands/DqvScriptCommand.hpp"
#include "main/CommandParameter/CommandParameter.hpp"
#include "main/cmn/CommonCalculate.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/global/DqvGameEndCheck.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020d45f8.hpp"
#include "main/global/Global.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/script/ScriptBaseCommand.hpp"
#include "main/script/sys/PlacementParameter.hpp"
#include "main/sound/Sound.hpp"
#include "main/sound/SoundManager.hpp"
#include "ov000/Commands/TownCommand.hpp"
#include "ov000/Commands/TownScriptCommand.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov001/Commands/FieldCommand.hpp"
#include "ov001/Commands/FieldScriptCommand.hpp"

// The command objects the switch runs whose classes are not decompiled yet
// (the switch only calls ScriptCommand::exec on them).
struct DqvUnknownCommand : ScriptCommand {
    virtual void initialize(char* scriptParam);
    virtual int isEnd();
};
extern DqvUnknownCommand data_020d491c;
extern DqvUnknownCommand data_020d4920;
extern DqvUnknownCommand data_020d4924;
extern DqvUnknownCommand data_020d4a00;
// (the ten of TownCommand_02148f9c.cpp are in TownScriptCommand.hpp)

// Commands not decompiled yet (placeholders: main from 0x02030000, ov001, ov005)


THUMB int checkCommandType(CommandParameter* command)
{
    if (command->flag_ & 1) {
        if (command->flag_ & 0x40) {
            return 0;
        }
        command->flag_ |= 0x40;
    }
    return 1;
}

THUMB int CommandFunction(CommandParameter* arg0)
{
    int var_r4;

    var_r4 = 1;
    switch (arg0->command_) {
    case 0x0:
        checkCommandType(arg0);
        break;
    case 0x1:
        if (checkCommandType(arg0) == 0) {
            var_r4 = 1;
        }
        break;
    case 0x2:
        if (checkCommandType(arg0) == 0) {
            var_r4 = 1;
        }
        break;
    case 0x3:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_get_flag(arg0->param_);
        }
        break;
    case 0x4:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e1e0(arg0->param_);
        }
        break;
    case 0x5:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_setup(arg0->param_);
        }
        break;
    case 0xB:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_is_speaked(arg0->param_);
        }
        break;
    case 0xD:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_is_talked_at_shop(arg0->param_);
        }
        break;
    case 0x169:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202693c(arg0->param_);
        }
        break;
    case 0x16:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_character_not_change_direction(arg0->param_);
        }
        break;
    case 0x17:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_character_swing_round(arg0->param_);
        }
        break;
    case 0x11:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_character_action_stepping(arg0->param_);
        }
        break;
    case 0x12:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_character_action_still(arg0->param_);
        }
        break;
    case 0x13:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_character_action_wriggle(arg0->param_);
        }
        break;
    case 0x14:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_character_action_sleep(arg0->param_);
        }
        break;
    case 0x15:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_character_move_roam(arg0->param_);
        }
        break;
    case 0x18:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_character_position(arg0->param_);
        }
        break;
    case 0x19:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_character_direction(arg0->param_);
        }
        break;
    case 0x6:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e260(arg0->param_);
        }
        break;
    case 0xC:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_021316f4(arg0->param_);
        }
        break;
    case 0x1F:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_player_position(arg0->param_);
        }
        break;
    case 0x20:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_player_direction(arg0->param_);
        }
        break;
    case 0x1A:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_player_action_wriggle(arg0->param_);
        }
        break;
    case 0x1B:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_player_action_stepping(arg0->param_);
        }
        break;
    case 0x1C:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_player_action_still(arg0->param_);
        }
        break;
    case 0x28:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_character_action_near(arg0->param_);
        }
        break;
    case 0x31:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_character_collision(arg0->param_);
        }
        break;
    case 0x2F:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_chara_shadow(arg0->param_);
        }
        break;
    case 0x30:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_chara_alpha(arg0->param_);
        }
        break;
    case 0x32:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_player_sleep(arg0->param_);
        }
        break;
    case 0x151:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02131bb4(arg0->param_);
        }
        break;
    case 0x34:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e334(arg0->param_);
        }
        break;
    case 0x35:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202c194(arg0->param_);
        }
        break;
    case 0x36:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202ed28(arg0->param_);
        }
        break;
    case 0x37:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e338(arg0->param_);
        }
        break;
    case 0x38:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e574(arg0->param_);
        }
        break;
    case 0x39:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e5a8(arg0->param_);
        }
        break;
    case 0x3A:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_random(arg0->param_);
        }
        break;
    case 0x3B:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_random2(arg0->param_);
        }
        break;
    case 0x3C:
        // DQV falls through to 0x3D once the command has run
        if (checkCommandType(arg0) == 0) {
            break;
        }
        var_r4 = cmd_dqv_0202eb44(arg0->param_);
    case 0x3D:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202ebc0(arg0->param_);
        }
        break;
    case 0x3E:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_ruura_lock(arg0->param_);
        }
        break;
    case 0x3F:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e658(arg0->param_);
        }
        break;
    case 0x40:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e66c(arg0->param_);
        }
        break;
    case 0x41:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e698(arg0->param_);
        }
        break;
    case 0x42:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e6ac(arg0->param_);
        }
        break;
    case 0x43:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e6bc(arg0->param_);
        }
        break;
    case 0x44:
        var_r4 = g_cmd_key_wait_type_b.exec(arg0);
        break;
    case 0x45:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_day_count(arg0->param_);
        }
        break;
    case 0x46:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e6f8(arg0->param_);
        }
        break;
    case 0x47:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_is_day_count(arg0->param_);
        }
        break;
    case 0x4D:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202c3f4();
        }
        break;
    case 0x4E:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202c410();
        }
        break;
    case 0x4F:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202c4dc(arg0->param_);
        }
        break;
    case 0x50:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202c6c8(arg0->param_);
        }
        break;
    case 0x49:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e708(arg0->param_);
        }
        break;
    case 0x4A:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e900(arg0->param_);
        }
        break;
    case 0x4B:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e93c(arg0->param_);
        }
        break;
    case 0x4C:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e940(arg0->param_);
        }
        break;
    case 0x51:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202ee5c(arg0->param_);
        }
        break;
    case 0x52:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e944(arg0->param_);
        }
        break;
    case 0x53:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e97c(arg0->param_);
        }
        break;
    case 0x14E:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02030198(arg0->param_);
        }
        break;
    case 0x54:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_0214aad8();
        }
        break;
    case 0x18B:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202ee60(arg0->param_);
        }
        break;
    case 0x18D:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202eeac(arg0->param_);
        }
        break;
    case 0x192:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202eebc(arg0->param_);
        }
        break;
    case 0x193:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202eedc(arg0->param_);
        }
        break;
    case 0x18C:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e9bc();
        }
        break;
    case 0x55:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_map_black(arg0->param_);
        }
        break;
    case 0x56:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202ea4c(arg0->param_);
        }
        break;
    case 0x1B3:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202ea84(arg0->param_);
        }
        break;
    case 0x57:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202eae0(arg0->param_);
        }
        break;
    case 0x58:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202eb1c(arg0->param_);
        }
        break;
    case 0x2C:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_character_action_display(arg0->param_);
        }
        break;
    case 0x66:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_character_set_coll_stage(arg0->param_);
        }
        break;
    case 0x64:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_character_move_passive(arg0->param_);
        }
        break;
    case 0x63:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_character_move_reverse(arg0->param_);
        }
        break;
    case 0x62:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_character_move_random(arg0->param_);
        }
        break;
    case 0x61:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_character_action_pursue(arg0->param_);
        }
        break;
    case 0x67:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_is_character_direction(arg0->param_);
        }
        break;
    case 0x68:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_is_character_front(arg0->param_);
        }
        break;
    case 0x69:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_is_trigger_distance(arg0->param_);
        }
        break;
    case 0x6C:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_character_pose_change(arg0->param_);
        }
        break;
    case 0x72:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_copy_party_chara(arg0->param_);
        }
        break;
    case 0x73:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02131ae4(arg0->param_);
        }
        break;
    case 0x6A:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_chara_voice(arg0->param_);
        }
        break;
    case 0x70:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_character_anim(arg0->param_);
        }
        break;
    case 0x71:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02131b80(arg0->param_);
        }
        break;
    case 0x7E:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f910(arg0->param_);
        }
        break;
    case 0x7F:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f948(arg0->param_);
        }
        break;
    case 0x162:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f9d0(arg0->param_);
        }
        break;
    case 0x15A:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202fa30(arg0->param_);
        }
        break;
    case 0x8A:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149fa4(arg0->param_);
        }
        break;
    case 0x8B:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_0214a088(arg0->param_);
        }
        break;
    case 0x88:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202fafc(arg0->param_);
        }
        break;
    case 0x89:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202fa70(arg0->param_);
        }
        break;
    case 0x8F:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202fbe8(arg0->param_);
        }
        break;
    case 0x90:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202fc58(arg0->param_);
        }
        break;
    case 0x1BA:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202fc7c(arg0->param_);
        }
        break;
    case 0x7D:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202fca0(arg0->param_);
        }
        break;
    case 0x8D:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202fcec();
        }
        break;
    case 0x7A:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_player_action_not_change_direction(arg0->param_);
        }
        break;
    case 0x7C:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_is_player_direction(arg0->param_);
        }
        break;
    case 0x81:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202fd14(arg0->param_);
        }
        break;
    case 0x8C:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202fd88(arg0->param_);
        }
        break;
    case 0x84:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0203036c(arg0->param_);
        }
        break;
    case 0x85:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_020303e0(arg0->param_);
        }
        break;
    case 0x86:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_020304b0(arg0->param_);
        }
        break;
    case 0x7B:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_player_set_coll(arg0->param_);
        }
        break;
    case 0x8E:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202fd04(arg0->param_);
        }
        break;
    case 0x82:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_party_mark(arg0->param_);
        }
        break;
    case 0x87:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_0214a1c4(arg0->param_);
        }
        break;
    case 0x9F:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02034aac(arg0->param_);
        }
        break;
    case 0xA3:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_map_animation_a(arg0->param_);
        }
        break;
    case 0xA6:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_map_collision(arg0->param_);
        }
        break;
    case 0x9D:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02034af0(arg0->param_);
        }
        break;
    case 0x9E:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02034b28(arg0->param_);
        }
        break;
    case 0xA2:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202d1ac(arg0->param_);
        }
        break;
    case 0x91:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202d56c(arg0->param_);
        }
        break;
    case 0x92:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_is_party_ride_carriage(arg0->param_);
        }
        break;
    case 0x93:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202d208(arg0->param_);
        }
        break;
    case 0x94:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202d2d0(arg0->param_);
        }
        break;
    case 0xA0:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02034b70();
        }
        break;
    case 0xAF:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02148ff8(arg0->param_);
        }
        break;
    case 0xAD:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02030224(arg0->param_);
        }
        break;
    case 0x9B:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_encount_disable(arg0->param_);
        }
        break;
    case 0x9C:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_encount_stage_disable(arg0->param_);
        }
        break;
    case 0xA1:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02034bb8(arg0->param_);
        }
        break;
    case 0xAB:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_floor_map_object(arg0->param_);
        }
        break;
    case 0x1A9:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202694c(arg0->param_);
        }
        break;
    case 0x1AA:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_furniture_flag(arg0->param_);
        }
        break;
    case 0xA9:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_furniture_move_request(arg0->param_);
        }
        break;
    case 0x99:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202d2e4(arg0->param_);
        }
        break;
    case 0x9A:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202d3b8(arg0->param_);
        }
        break;
    case 0xAE:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149158(arg0->param_);
        }
        break;
    case 0xAA:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_furniture_position(arg0->param_);
        }
        break;
    case 0xA5:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_furniture_fadeout(arg0->param_);
        }
        break;
    case 0x95:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202d4c4(arg0->param_);
        }
        break;
    case 0xB7:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_020305fc(arg0->param_);
        }
        break;
    case 0xB8:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0203069c(arg0->param_);
        }
        break;
    case 0xCC:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202eee8(arg0->param_);
        }
        break;
    case 0xCB:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e128();
        }
        break;
    case 0x149:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e114(arg0->param_);
        }
        break;
    case 0x196:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_overview_point(arg0->param_);
        }
        break;
    case 0x197:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_overview_point2(arg0->param_);
        }
        break;
    case 0xD0:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_se(arg0->param_);
        }
        break;
    case 0xD1:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_cut_se(arg0->param_);
        }
        break;
    case 0x19B:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_sub_bgm(arg0->param_);
        }
        break;
    case 0x19C:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_cut_sub_bgm(arg0->param_);
        }
        break;
    case 0xB9:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02030720(arg0->param_);
        }
        break;
    case 0xBA:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02030784(arg0->param_);
        }
        break;
    case 0xCF:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_map_texture(arg0->param_);
        }
        break;
    case 0xBB:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02030858(arg0->param_);
        }
        break;
    case 0xBC:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02030898(arg0->param_);
        }
        break;
    case 0xBD:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_020307b0(arg0->param_);
        }
        break;
    case 0xBF:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_field_symbol_disp(arg0->param_);
        }
        break;
    case 0x17E:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_020308e8(arg0->param_);
        }
        break;
    case 0xCD:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_map_texture(arg0->param_);
        }
        break;
    case 0xBE:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_020308bc(arg0->param_);
        }
        break;
    case 0xD9:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202ef08(arg0->param_);
        }
        break;
    case 0xD8:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_is_doorway(arg0->param_);
        }
        break;
    case 0xDE:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202b8b0(arg0->param_);
        }
        break;
    case 0xDF:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202bc04(arg0->param_);
        }
        break;
    case 0xB5:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_is_open_door(arg0->param_);
        }
        break;
    case 0xB4:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_show_map_objects(arg0->param_);
        }
        break;
    case 0xB6:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_map_animation(arg0->param_);
        }
        break;
    case 0xC5:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_map_shake(arg0->param_);
        }
        break;
    case 0xC4:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_effect_blur(arg0->param_);
        }
        break;
    case 0xC1:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_effect_transfer(arg0->param_);
        }
        break;
    case 0x166:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_effect_dream(arg0->param_);
        }
        break;
    case 0xD2:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_music(arg0->param_);
        }
        break;
    case 0xD6:
        var_r4 = g_cmd_play_music.exec(arg0);
        break;
    case 0xD3:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_music_pause(arg0->param_);
        }
        break;
    case 0xD7:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_play_music_now_map(arg0->param_);
        }
        break;
    case 0xD5:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_not_play_normal_sound(arg0->param_);
        }
        break;
    case 0x83:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02026908(arg0->param_);
        }
        break;
    case 0xFC:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202d5e4(arg0->param_);
        }
        break;
    case 0x100:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202d7e8(arg0->param_);
        }
        break;
    case 0x105:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202bc18(arg0->param_);
        }
        break;
    case 0x103:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202ef6c(arg0->param_);
        }
        break;
    case 0x102:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202fe20(arg0->param_);
        }
        break;
    case 0x104:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202fe74(arg0->param_);
        }
        break;
    case 0x11A:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202eff8(arg0->param_);
        }
        break;
    case 0x167:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f04c(arg0->param_);
        }
        break;
    case 0x11B:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f0c0(arg0->param_);
        }
        break;
    case 0x120:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202c6fc();
        }
        break;
    case 0x11C:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_021496e0(arg0->param_);
        }
        break;
    case 0x11D:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149704(arg0->param_);
        }
        break;
    case 0x11E:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149718(arg0->param_);
        }
        break;
    case 0x122:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_0214972c(arg0->param_);
        }
        break;
    case 0x145:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149740(arg0->param_);
        }
        break;
    case 0x79:
        var_r4 = g_cmd_ikada_move2_player_get_on.exec(arg0);
        break;
    case 0x78:
        var_r4 = g_cmd_ikada_move_player_get_on.exec(arg0);
        break;
    case 0x10B:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149220(arg0->param_);
        }
        break;
    case 0x158:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_021329c0(arg0->param_);
        }
        break;
    case 0x159:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_021329f4(arg0->param_);
        }
        break;
    case 0x164:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149b80(arg0->param_);
        }
        break;
    case 0x17C:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02131bf4(arg0->param_);
        }
        break;
    case 0x7:
        var_r4 = g_cmd_message1.exec(arg0);
        break;
    case 0x8:
        var_r4 = g_cmd_message2.exec(arg0);
        break;
    case 0x9:
        var_r4 = g_cmd_speak_to_player.exec(arg0);
        break;
    case 0xA:
        var_r4 = g_cmd_speak_to_player2.exec(arg0);
        break;
    case 0x10:
        var_r4 = g_cmd_character_wait.exec(arg0);
        break;
    case 0xE:
        var_r4 = g_cmd_character_move_to.exec(arg0);
        break;
    case 0xF:
        var_r4 = g_cmd_character_move2_to.exec(arg0);
        break;
    case 0x1D:
        var_r4 = g_cmd_player_move_to.exec(arg0);
        break;
    case 0x1E:
        var_r4 = g_cmd_player_move2_to.exec(arg0);
        break;
    case 0x27:
        var_r4 = g_cmd_player_rot.exec(arg0);
        break;
    case 0x29:
        var_r4 = g_cmd_character_action_tremble.exec(arg0);
        break;
    case 0x2A:
        var_r4 = g_cmd_character_action_jump.exec(arg0);
        break;
    case 0x2B:
        var_r4 = g_cmd_character_action_gaze.exec(arg0);
        break;
    case 0x2D:
        var_r4 = g_cmd_fadein_character.exec(arg0);
        break;
    case 0x2E:
        var_r4 = g_cmd_fadeout_character.exec(arg0);
        break;
    case 0x33:
        var_r4 = g_cmd_dqv_0214a378.exec(arg0);
        break;
    case 0x48:
        var_r4 = g_cmd_riseup_move.exec(arg0);
        break;
    case 0x59:
        var_r4 = g_cmd_character_effect_mark.exec(arg0);
        break;
    case 0x5A:
        var_r4 = g_cmd_set_chara_rot.exec(arg0);
        break;
    case 0x5B:
        var_r4 = g_cmd_character_action_turn.exec(arg0);
        break;
    case 0x65:
        var_r4 = g_cmd_character_normal_jump.exec(arg0);
        break;
    case 0x60:
        var_r4 = g_cmd_chara_move_line_to_player.exec(arg0);
        break;
    case 0x5F:
        var_r4 = g_cmd_character_move2_player.exec(arg0);
        break;
    case 0x5C:
        var_r4 = g_cmd_character_move_party.exec(arg0);
        break;
    case 0x5D:
        var_r4 = g_cmd_character_move2_party.exec(arg0);
        break;
    case 0x5E:
        var_r4 = g_cmd_character_move_player.exec(arg0);
        break;
    case 0x14D:
        var_r4 = g_cmd_dqv_02132978.exec(arg0);
        break;
    case 0xC0:
        var_r4 = g_cmd_effect_wait.exec(arg0);
        break;
    case 0xC2:
        var_r4 = g_cmd_effect_move.exec(arg0);
        break;
    case 0xC3:
        var_r4 = g_cmd_effect_fade.exec(arg0);
        break;
    case 0x6D:
        var_r4 = g_cmd_character_rgb_anim2.exec(arg0);
        break;
    case 0x6F:
        var_r4 = g_cmd_charcter_3d_motion.exec(arg0);
        break;
    case 0x6B:
        var_r4 = g_cmd_set_camera_target_chara_frame.exec(arg0);
        break;
    case 0x80:
        var_r4 = g_cmd_player_wait.exec(arg0);
        break;
    case 0x76:
        var_r4 = g_cmd_player_move_jump.exec(arg0);
        break;
    case 0x77:
        var_r4 = g_cmd_player_move2_jump.exec(arg0);
        break;
    case 0x74:
        var_r4 = g_cmd_player_line_move.exec(arg0);
        break;
    case 0x75:
        var_r4 = g_cmd_player_line_move2.exec(arg0);
        break;
    case 0xA4:
        var_r4 = g_cmd_map_animation_b.exec(arg0);
        break;
    case 0xA7:
        var_r4 = g_cmd_furniture_move.exec(arg0);
        break;
    case 0xA8:
        var_r4 = g_cmd_furniture_move2.exec(arg0);
        break;
    case 0x11F:
        var_r4 = g_cmd_dqv_021493b8.exec(arg0);
        break;
    case 0x12E:
        var_r4 = g_cmd_dqv_0214944c.exec(arg0);
        break;
    case 0x12F:
        var_r4 = g_cmd_dqv_021494ac.exec(arg0);
        break;
    case 0xAC:
        var_r4 = g_cmd_furniture_open.exec(arg0);
        break;
    case 0x97:
        var_r4 = g_cmd_set_party_order.exec(arg0);
        break;
    case 0x98:
        var_r4 = g_cmd_dqv_0214a644.exec(arg0);
        break;
    case 0x96:
        var_r4 = g_cmd_party_move2_formation.exec(arg0);
        break;
    case 0xB0:
        var_r4 = g_cmd_menu_shop.exec(arg0);
        break;
    case 0xB1:
        var_r4 = g_cmd_menu_yes_no.exec(arg0);
        break;
    case 0xB2:
        var_r4 = g_cmd_dqv_0202c8bc.exec(arg0);
        break;
    case 0xDA:
        var_r4 = g_cmd_dqv_0202c354.exec(arg0);
        break;
    case 0xDB:
        var_r4 = g_cmd_dqv_0202c3a4.exec(arg0);
        break;
    case 0xDC:
        var_r4 = g_cmd_dqv_0214aae4.exec(arg0);
        break;
    case 0xDD:
        var_r4 = g_cmd_dqv_0214ab18.exec(arg0);
        break;
    case 0xF9:
        var_r4 = g_cmd_dqv_0202f2b4.exec(arg0);
        break;
    case 0xFB:
        var_r4 = data_020d4a00.exec(arg0);
        break;
    case 0xE0:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_is_trigger_forward(arg0->param_);
        }
        break;
    case 0xE3:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_is_trigger_character(arg0->param_);
        }
        break;
    case 0xE4:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_is_trigger2_character(arg0->param_);
        }
        break;
    case 0xE1:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_is_trigger2(arg0->param_);
        }
        break;
    case 0xE9:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmn_camera_lock_pov(arg0->param_);
        }
        break;
    case 0xF3:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_camera_limit(arg0->param_);
        }
        break;
    case 0xF0:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_camera_clip_distance(arg0->param_);
        }
        break;
    case 0xEC:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_map_camera_lock_target_player(arg0->param_);
        }
        break;
    case 0xF1:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_map_camera_near(arg0->param_);
        }
        break;
    case 0xE2:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_is_trigger3(arg0->param_);
        }
        break;
    case 0xF2:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_camera_default_angle(arg0->param_);
        }
        break;
    case 0xF4:
        var_r4 = g_cmd_fade_in.exec(arg0);
        break;
    case 0xF5:
        var_r4 = g_cmd_fade_out.exec(arg0);
        break;
    case 0xF6:
        var_r4 = g_cmd_fade_in2.exec(arg0);
        break;
    case 0xF7:
        var_r4 = g_cmd_fade_out2.exec(arg0);
        break;
    case 0x14A:
        var_r4 = g_cmd_dqv_021495d0.exec(arg0);
        break;
    case 0x14B:
        var_r4 = g_cmd_dqv_02149660.exec(arg0);
        break;
    case 0xE5:
        var_r4 = g_cmd_map_camera_position.exec(arg0);
        break;
    case 0xEA:
        var_r4 = g_cmd_camera_move_abs.exec(arg0);
        break;
    case 0xE6:
        var_r4 = g_cmd_map_camera_angle.exec(arg0);
        break;
    case 0xE7:
        var_r4 = g_cmd_map_camera_gaze.exec(arg0);
        break;
    case 0xEF:
        var_r4 = g_cmd_map_event_camera.exec(arg0);
        break;
    case 0xE8:
        var_r4 = g_cmd_camera_change_distance.exec(arg0);
        break;
    case 0xED:
        var_r4 = g_cmd_camera_reset_distance.exec(arg0);
        break;
    case 0xD4:
        var_r4 = g_cmd_music_volume.exec(arg0);
        break;
    case 0xF8:
        var_r4 = g_cmd_camera_move_pov.exec(arg0);
        break;
    case 0xEB:
        var_r4 = g_cmd_camera_move_to_player.exec(arg0);
        break;
    case 0xEE:
        var_r4 = g_cmd_set_camera_angle_abs.exec(arg0);
        break;
    case 0x143:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02030158(arg0->param_);
        }
        break;
    case 0x112:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_field_player_set_ship(arg0->param_);
        }
        break;
    case 0x115:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_field_player_pos(arg0->param_);
        }
        break;
    case 0x10D:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202cac8(arg0->param_);
        }
        break;
    case 0x113:
        var_r4 = g_cmd_field_get_down_ship.exec(arg0);
        break;
    case 0x12B:
        var_r4 = g_cmd_field_dqv_021286c8.exec(arg0);
        break;
    case 0x184:
        var_r4 = g_cmd_field_dqv_02128700.exec(arg0);
        break;
    case 0x10C:
        var_r4 = g_cmd_speak_to_player_self_closing.exec(arg0);
        break;
    case 0x10F:
        var_r4 = g_cmd_message_with_sound.exec(arg0);
        break;
    case 0x117:
        var_r4 = g_cmd_field_move_line.exec(arg0);
        break;
    case 0x116:
        var_r4 = g_cmd_field_player_move_to.exec(arg0);
        break;
    case 0x10E:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_message_sound(arg0->param_);
        }
        break;
    case 0x118:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_ikada_info(arg0->param_);
        }
        break;
    case 0x110:
        var_r4 = g_cmd_character_line_move.exec(arg0);
        break;
    case 0x111:
        var_r4 = g_cmd_character_line_move2.exec(arg0);
        break;
    case 0x119:
        var_r4 = g_cmd_message1_self_closing.exec(arg0);
        break;
    case 0x121:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_021497a8(arg0->param_);
        }
        break;
    case 0x123:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202bc40(arg0->param_);
        }
        break;
    case 0x124:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202bc5c(arg0->param_);
        }
        break;
    case 0x125:
        var_r4 = g_cmd_menu_event_imuru.exec(arg0);
        break;
    case 0x126:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202d8c4(arg0->param_);
        }
        break;
    case 0x127:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202da04(arg0->param_);
        }
        break;
    case 0x128:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202db80(arg0->param_);
        }
        break;
    case 0x129:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202dd9c(arg0->param_);
        }
        break;
    case 0x12A:
        var_r4 = g_cmd_dqv_0202f0f8.exec(arg0);
        break;
    case 0xB3:
        var_r4 = g_cmd_door_action.exec(arg0);
        break;
    case 0xFD:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202fffc(arg0->param_);
        }
        break;
    case 0xFE:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0203000c(arg0->param_);
        }
        break;
    case 0xC6:
        var_r4 = g_cmd_map_flash.exec(arg0);
        break;
    case 0x12D:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_field_dqv_02128838(arg0->param_);
        }
        break;
    case 0x12C:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f138(arg0->param_);
        }
        break;
    case 0x132:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f148(arg0->param_);
        }
        break;
    case 0x108:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202bcac(arg0->param_);
        }
        break;
    case 0x101:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202bcd8(arg0->param_);
        }
        break;
    case 0x133:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202da18(arg0->param_);
        }
        break;
    case 0x134:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202dadc(arg0->param_);
        }
        break;
    case 0x136:
        var_r4 = g_cmd_dqv_0214a6c8.exec(arg0);
        break;
    case 0x137:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f69c(arg0->param_);
        }
        break;
    case 0x138:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f2d8(arg0->param_);
        }
        break;
    case 0x106:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202de08(arg0->param_);
        }
        break;
    case 0x135:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f1fc(arg0->param_);
        }
        break;
    case 0x10A:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202dea4(arg0->param_);
        }
        break;
    case 0xC7:
        var_r4 = g_cmd_map_blend_color.exec(arg0);
        break;
    case 0xC8:
        var_r4 = g_cmd_map_blend_init.exec(arg0);
        break;
    case 0xC9:
        var_r4 = g_cmd_map_set_back_color.exec(arg0);
        break;
    case 0xCA:
        var_r4 = g_cmd_map_restore_back_color.exec(arg0);
        break;
    case 0x139:
        var_r4 = g_cmd_world_image_map_open.exec(arg0);
        break;
    case 0x13A:
        var_r4 = g_cmd_world_image_map_close.exec(arg0);
        break;
    case 0x13B:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_world_image_map_mark(arg0->param_);
        }
        break;
    case 0x107:
        var_r4 = g_cmd_dqv_0214ac74.exec(arg0);
        break;
    case 0x130:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e09c(arg0->param_);
        }
        break;
    case 0x131:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202e0e4(arg0->param_);
        }
        break;
    case 0x144:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f2ec(arg0->param_);
        }
        break;
    case 0x14C:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149e24(arg0->param_);
        }
        break;
    case 0x148:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_0214985c(arg0->param_);
        }
        break;
    case 0x146:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149840(arg0->param_);
        }
        break;
    case 0x147:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149810(arg0->param_);
        }
        break;
    case 0x14F:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f344(arg0->param_);
        }
        break;
    case 0x150:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f3ac(arg0->param_);
        }
        break;
    case 0xFF:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149e44(arg0->param_);
        }
        break;
    case 0x155:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149afc(arg0->param_);
        }
        break;
    case 0x156:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149b2c(arg0->param_);
        }
        break;
    case 0x15B:
        var_r4 = g_cmd_dqv_021287d0.exec(arg0);
        break;
    case 0x15C:
        var_r4 = g_cmd_dqv_02128870.exec(arg0);
        break;
    case 0x15D:
        var_r4 = g_cmd_dqv_021288b0.exec(arg0);
        break;
    case 0x163:
        var_r4 = g_cmd_dqv_0202ce50.exec(arg0);
        break;
    case 0x161:
        var_r4 = g_cmd_dqv_0212922c.exec(arg0);
        break;
    case 0x152:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_021498b0(arg0->param_);
        }
        break;
    case 0x160:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149954(arg0->param_);
        }
        break;
    case 0x165:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_020302ac(arg0->param_);
        }
        break;
    case 0x168:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_021499ac(arg0->param_);
        }
        break;
    case 0x16A:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02128a0c(arg0->param_);
        }
        break;
    case 0x16B:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02128a8c(arg0->param_);
        }
        break;
    case 0x16C:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02128b78(arg0->param_);
        }
        break;
    case 0x16D:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02128bd8(arg0->param_);
        }
        break;
    case 0x16E:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02128ce4(arg0->param_);
        }
        break;
    case 0x16F:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02128d2c(arg0->param_);
        }
        break;
    case 0x170:
        var_r4 = g_cmd_dqv_02128950.exec(arg0);
        break;
    case 0x171:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02128980(arg0->param_);
        }
        break;
    case 0x172:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02128d3c(arg0->param_);
        }
        break;
    case 0x15E:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02128f44(arg0->param_);
        }
        break;
    case 0x173:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02129018(arg0->param_);
        }
        break;
    case 0x174:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f0a8(arg0->param_);
        }
        break;
    case 0x175:
        var_r4 = g_cmd_dqv_0202cef4.exec(arg0);
        break;
    case 0x176:
        var_r4 = g_cmd_dqv_0214acb8.exec(arg0);
        break;
    case 0x177:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_021289cc(arg0->param_);
        }
        break;
    case 0x178:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149bb0(arg0->param_);
        }
        break;
    case 0x179:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149bec(arg0->param_);
        }
        break;
    case 0x17A:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149c30(arg0->param_);
        }
        break;
    case 0x17D:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02030330(arg0->param_);
        }
        break;
    case 0x17F:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f3fc(arg0->param_);
        }
        break;
    case 0x180:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f4ac(arg0->param_);
        }
        break;
    case 0x181:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_0214a758(arg0->param_);
        }
        break;
    case 0x182:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_set_bgm(arg0->param_);
        }
        break;
    case 0x183:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149c4c(arg0->param_);
        }
        break;
    case 0x18A:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202ef84(arg0->param_);
        }
        break;
    case 0x185:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f4c0(arg0->param_);
        }
        break;
    case 0x186:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f528(arg0->param_);
        }
        break;
    case 0x187:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f544(arg0->param_);
        }
        break;
    case 0x188:
        var_r4 = g_cmd_dqv_0202f5cc.exec(arg0);
        break;
    case 0x189:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f58c(arg0->param_);
        }
        break;
    case 0xFA:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02030350(arg0->param_);
        }
        break;
    case 0x191:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_021290c4(arg0->param_);
        }
        break;
    case 0x18E:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_0214a788(arg0->param_);
        }
        break;
    case 0x18F:
        var_r4 = g_cmd_dqv_0214a7b4.exec(arg0);
        break;
    case 0x190:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_020304e8(arg0->param_);
        }
        break;
    case 0x194:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02030598(arg0->param_);
        }
        break;
    case 0x198:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149c90(arg0->param_);
        }
        break;
    case 0x199:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149c9c(arg0->param_);
        }
        break;
    case 0x1B1:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149cb0(arg0->param_);
        }
        break;
    case 0x195:
        if (checkCommandType(arg0) != 0) {
            var_r4 = unkfunc_dqv_02149cc4(arg0->param_);
        }
        break;
    case 0x19D:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f5ac(arg0->param_);
        }
        break;
    case 0x19E:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202c4f0(arg0->param_);
        }
        break;
    case 0x19F:
        var_r4 = g_cmd_dqv_0202cfd4.exec(arg0);
        break;
    case 0x1A0:
        var_r4 = g_cmd_dqv_0202d06c.exec(arg0);
        break;
    case 0x1A1:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202c56c(arg0->param_);
        }
        break;
    case 0x1A2:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02132a30(arg0->param_);
        }
        break;
    case 0x1AE:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02132a70(arg0->param_);
        }
        break;
    case 0x1B8:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02132a90(arg0->param_);
        }
        break;
    case 0x1A4:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202c67c(arg0->param_);
        }
        break;
    case 0x1A5:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f6b0(arg0->param_);
        }
        break;
    case 0x1A6:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f710(arg0->param_);
        }
        break;
    case 0x1A7:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202c7b4(arg0->param_);
        }
        break;
    case 0x1AD:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202d69c(arg0->param_);
        }
        break;
    case 0x1A3:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f71c(arg0->param_);
        }
        break;
    case 0x1B7:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f760(arg0->param_);
        }
        break;
    case 0x1AF:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0212921c(arg0->param_);
        }
        break;
    case 0x1A8:
        var_r4 = g_cmd_dqv_0202f774.exec(arg0);
        break;
    case 0x157:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202bddc(arg0->param_);
        }
        break;
    case 0x1B2:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202c6b4(arg0->param_);
        }
        break;
    case 0x1B4:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202c58c(arg0->param_);
        }
        break;
    case 0x1B5:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202be68(arg0->param_);
        }
        break;
    case 0x1B6:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f8d8(arg0->param_);
        }
        break;
    case 0x1B9:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202bfc4(arg0->param_);
        }
        break;
    case 0x1BB:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_field_dqv_021288e4(arg0->param_);
        }
        break;
    case 0x1BC:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_0202f8e4(arg0->param_);
        }
        break;
    case 0x13C:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02034be0(arg0->param_);
        }
        break;
    case 0x13E:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02034c40(arg0->param_);
        }
        break;
    case 0x13F:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02034c54(arg0->param_);
        }
        break;
    case 0x140:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02034c6c(arg0->param_);
        }
        break;
    case 0x141:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02034cbc(arg0->param_);
        }
        break;
    case 0x142:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_check_member_type(arg0->param_);
        }
        break;
    case 0x13D:
        var_r4 = data_020d491c.exec(arg0);
        break;
    case 0x19A:
        var_r4 = data_020d4920.exec(arg0);
        break;
    case 0x154:
        var_r4 = data_020d4924.exec(arg0);
        break;
    case 0x153:
        var_r4 = data_ov001_0216bbfc.exec(arg0);
        break;
    case 0x15F:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02034d08(arg0->param_);
        }
        break;
    case 0x17B:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02034d7c(arg0->param_);
        }
        break;
    case 0x1AB:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02034dc4(arg0->param_);
        }
        break;
    case 0x1AC:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02034e18(arg0->param_);
        }
        break;
    case 0x1B0:
        if (checkCommandType(arg0) != 0) {
            var_r4 = cmd_dqv_02034e58(arg0->param_);
        }
        break;
    default:
        if (checkCommandType(arg0) != 0) {
            var_r4 = 1;
        }
        break;
    }
    return var_r4;
}

THUMB void __cmd_fade_in::initialize(char* scriptParam)
{
    PARAM_FADEIN* param = (PARAM_FADEIN*)scriptParam;
    data_0209d6cc.fadeIn(param->frame);
    count_ = 0;
    countFrame_ = param->frame;
}

THUMB void __cmd_fade_in::execute()
{
    count_++;
}

THUMB int __cmd_fade_in::isEnd()
{
    if (count_ >= countFrame_) {
        return true;
    }
    return false;
}

__cmd_fade_in g_cmd_fade_in;

THUMB void __cmd_fade_out::initialize(char* scriptParam)
{
    PARAM_FADEOUT* param = (PARAM_FADEOUT*)scriptParam;
    if (param->type == 0) {
        data_0209d6cc.fadeOutBlack(param->frame, 1);
    } else {
        data_0209d6cc.fadeOutWhite(param->frame, 1);
    }
    count_ = 0;
    countFrame_ = param->frame;
}

THUMB void __cmd_fade_out::execute()
{
    count_++;
}

THUMB int __cmd_fade_out::isEnd()
{
    if (count_ >= countFrame_) {
        return true;
    }
    return false;
}

__cmd_fade_out g_cmd_fade_out;

THUMB void __cmd_fade_in2::initialize(char* scriptParam)
{
    PARAM_FADEIN* param = (PARAM_FADEIN*)scriptParam;
    int frame = param->frame;
    switch (g_SpriteFade.state_) {
        case GlobalFade::FADE_NONE:
            g_SpriteFade.state_ = GlobalFade::FADE_OUT_BLACK;
            break;
        case GlobalFade::FADE_IN_BLACK:
            g_SpriteFade.state_ = GlobalFade::FADE_OUT_WHITE;
            break;
        default:
            g_SpriteFade.state_ = GlobalFade::FADE_OUT_BLACK;
            break;
    }
    g_SpriteFade.count_ = 0;
    g_SpriteFade.frames_ = frame;
    g_GlobalGamePartManager.unkfunc_02058294(&g_SpriteFade);
    count_ = 0;
    countFrame_ = param->frame;
}

THUMB void __cmd_fade_in2::execute()
{
    count_++;
}

THUMB int __cmd_fade_in2::isEnd()
{
    if (count_ >= countFrame_) {
        return true;
    }
    return false;
}

__cmd_fade_in2 g_cmd_fade_in2;

THUMB void __cmd_fade_out2::initialize(char* scriptParam)
{
    PARAM_FADEOUT* param = (PARAM_FADEOUT*)scriptParam;
    if (param->type == 0) {
        int frame = param->frame;
        g_SpriteFade.state_ = GlobalFade::FADE_NONE;
        g_SpriteFade.count_ = 0;
        g_SpriteFade.frames_ = frame;
        g_SpriteFade.sprite_[0].setColor(0, 0, 0);
        g_SpriteFade.sprite_[1].setColor(0, 0, 0);
        g_GlobalGamePartManager.unkfunc_02058294(&g_SpriteFade);
    } else {
        int frame = param->frame;
        g_SpriteFade.state_ = GlobalFade::FADE_IN_BLACK;
        g_SpriteFade.count_ = 0;
        g_SpriteFade.frames_ = frame;
        g_SpriteFade.sprite_[0].setColor(0x1f, 0x1f, 0x1f);
        g_SpriteFade.sprite_[1].setColor(0x1f, 0x1f, 0x1f);
        g_GlobalGamePartManager.unkfunc_02058294(&g_SpriteFade);
    }
    count_ = 0;
    countFrame_ = param->frame;
}

THUMB void __cmd_fade_out2::execute()
{
    count_++;
}

THUMB int __cmd_fade_out2::isEnd()
{
    if (count_ >= countFrame_) {
        return true;
    }
    return false;
}

__cmd_fade_out2 g_cmd_fade_out2;

THUMB int cmd_is_trigger_forward(int* param)
{
    dss::Fix32Vector3 pos = cmn::GameManager::getSingleton()->playerManager_->getPosition();
    short dir = cmn::GameManager::getSingleton()->playerManager_->getDirection();
    dss::Fix32Vector3 min;
    dss::Fix32Vector3 max;
    min.set(param[0], param[1], param[2]);
    max.set(param[3], param[4], param[5]);
    dss::Fix32Vector3 diff = (min + max) / 2 - pos;
    int type = param[6] == 0 ? 7 : 6;
    return cmn::CommonCalculate::areaCheck(pos, dir, min, max, TRIGGER_CHECK_0, type);
}

THUMB int cmd_set_music(int* param)
{
    SoundManager::play(param[0], 5);
    return 1;
}

THUMB int cmd_music_pause(int* param)
{
    if (param[0] == 1) {
        SoundManager::stop(5);
    }
    return 1;
}

THUMB int cmd_play_music_now_map(int* param)
{
    if (g_GlobalDQ4.isPartId(4) == 1) {
        SoundManager::townPlay(unkfunc_dqv_ov001_0213cdd0());
    } else if (g_GlobalDQ4.isPartId(6) == 1) {
        SoundManager::fieldPlay(7);
    }
    return 1;
}

THUMB int cmd_not_play_normal_sound(int* param)
{
    SoundManager::setTownPlayDisable();
    return 1;
}

THUMB void __cmd_music_volume::initialize(char* scriptParam)
{
    PARAM_MUSIC_VOLUME* param = (PARAM_MUSIC_VOLUME*)scriptParam;
    m_end_vol = param->volume * 0x7f / 100;
    dss::clamp<int>(0, m_end_vol, 0x7f);
    m_start_vol = Sound::getBgmVolume();
    m_frame = param->frame;
    m_add = (long)((m_end_vol - m_start_vol) / m_frame);
    m_counter = 0;
}

THUMB int __cmd_music_volume::isEnd()
{
    if (m_counter >= m_frame) {
        Sound::setBgmVolume(m_end_vol);
        return true;
    }
    int vol = m_start_vol + m_add.value * m_counter / 0x1000;
    dss::clamp<int>(0, vol, 0x7f);
    Sound::setBgmVolume(vol);
    m_counter++;
    return false;
}

__cmd_music_volume g_cmd_music_volume;

THUMB void __cmd_play_music::initialize(char* scriptParam)
{
    PARAM_PLAY_MUSIC* param = (PARAM_PLAY_MUSIC*)scriptParam;
    musicNo_ = param->musicNo;
    playTime_ = param->frame + STOP_WAIT_COUNT;
    flag_ = param->flag;
    soundCount_ = 0;
    playEnd_ = 0;
    SoundManager::stopBgm(0);
}

THUMB void __cmd_play_music::execute()
{
    if (soundCount_ == -1) {
        playEnd_ = 1;
    }
    if (soundCount_ == STOP_WAIT_COUNT) {
        SoundManager::play(musicNo_, 5);
        soundCount_++;
    } else if (soundCount_ < playTime_) {
        soundCount_++;
    } else if (soundCount_ == playTime_) {
        SoundManager::stopBgm(0);
        soundCount_++;
    } else if (soundCount_ > playTime_) {
        if (flag_ == 0) {
            if (g_GlobalDQ4.isPartId(4) == 1) {
                SoundManager::townPlay(unkfunc_dqv_ov001_0213cdd0());
            } else if (g_GlobalDQ4.isPartId(6) == 1) {
                SoundManager::fieldPlay(7);
            }
        }
        soundCount_ = -1;
    }
}

THUMB int __cmd_play_music::isEnd()
{
    return playEnd_;
}

__cmd_play_music g_cmd_play_music;

// DQV: the world map place a church sets after a wipe-out (in 16ths)
THUMB int cmd_dqv_02026908(int* param)
{
    dss::Fix32Vector3 pos;
    pos.vx.value = param[0];
    pos.vy.value = param[1];
    pos.vz.value = param[2];
    pos *= 16;
    data_020d4608[0] = pos;
    return 1;
}

THUMB int cmd_dqv_0202693c(int* param)
{
    data_020d45f8.unk_5c = param[0];
    return 1;
}

THUMB int cmd_dqv_0202694c(int* param)
{
    return data_020d4718.isMedalExplained();
}
