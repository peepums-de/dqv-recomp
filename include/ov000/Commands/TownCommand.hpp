#pragma once
#include "main/cmn/ActionBase.hpp"
#include "main/text/TextAPI.hpp"
#include "main/cmn/CommonCalculate.hpp"
#include "main/script/ScriptBaseCommand.hpp"
#include "main/window/CommandWindow.hpp"
#include "globaldefs.h"
#include "GameInfo.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/UnkLanguage.hpp"
#include "main/dss/ModelResource.hpp"
#include "main/global/StageLink.hpp"
#include "ov000/town/TownCharacterManager.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownDoorAction.hpp"
#include "main/Commands/CommonCommand.hpp"
#include "main/menu/MenuManager.hpp"
#include "main/cmn/CommonEffectLocation.hpp"
#include "ov016/casino/MaterielMenu_SLOT/MaterielMenu_SLOT.hpp"
#include "main/profile/Profile.hpp"
#include "main/dss/PaletteEffect.hpp"

struct TownPartyDraw;
struct TownFurnitureManager;
struct TownStageManager;
struct TownPlayerManager;

struct TownCharaMoveParam {
    dss::Fix32Vector3 pos_[4];
    dss::Fix32 speed_;
    int frame_;
    int counter_;
};

void searchItem(int index, int* found, int* items);
int cmd_enable_event_item(int* param);
int cmn_set_event_door(int* param);
int cmd_map_change_timezone(int* param);
int cmd_map_effect_sepia();
int cmd_character_not_change_direction(int* param);
int cmd_player_action_not_change_direction(int* param);
int cmd_is_character_direction(int* param);
int cmd_is_player_direction(int* param);
int cmd_map_animation(int* param);
int cmd_is_party_item(int* param);
int cmd_is_not_party_item(int* param);
int cmd_set_hostage();
int cmd_set_party_reserve_order(int* param);
int cmd_map_texture(int* param);
int cmd_set_map_texture(int* param);
int cmd_map_shake(int* param);
int cmd_effect_blur(int* param);
int cmd_party_display(int* param);
int cmd_is_character_front(int* param);
int cmd_is_talked_at_shop(int* param);
int cmd_search_map_object(int* param);
int cmd_set_floor_map_object(int* param);
int cmd_character_move_passive(int* param);
int cmd_character_move_random(int* param);
int cmd_character_move_reverse(int* param);
int cmd_is_trigger_distance(int* param);
int cmd_character_set_coll_stage(int* param);
int cmd_party_redisplay(int* param);

int cmd_party_display2(int* param);
int cmn_camera_lock_pov(int* param);
int cmd_furniture_fadeout(int* param);
int cmd_effect_dream(int* param);
int cmd_set_script_object_direction(int* param);
int cmd_charcter_3d_rotate(int* param);
int cmd_effect_transfer(int* param);
int cmd_character_pose_change(int* param);
int cmd_player_action_dance(int* param);
int cmd_map_camera_lock_target_player(int* param);
int cmd_player_set_coll(int* param);
int cmd_map_clipping(int* param);
int cmd_camera_clip_distance(int* param);
int cmd_map_camera_near(int* param);
int cmd_disable_demolition();
int cmd_set_camera_target(int* param);
int cmd_character_swing_round(int* param);
int cmd_character_anim(int* param);
int cmd_party_copy_character(int* param);
int cmd_is_map_treasure(int* param);
int cmd_set_furniture_position(int* param);
int cmd_is_doorway(int* param);
int cmd_copy_party_chara(int* param);
int cmd_chara_shadow(int* param);
int cmd_chara_alpha(int* param);
int cmd_ikada_set_position(int* param);
int cmd_crack_key_by_orin(int* param);
int cmd_set_big_rock_move(int* param);
int cmd_set_monster_talk(int* param);
int cmd_set_monster_talk_all(int* param);
int cmd_set_chara_map_uid(int* param);
int cmd_change_surechigai_part(int* param);
int cmd_check_surechigai_success(int* param);
int cmd_set_default_map_name(int* param);
int cmd_set_ikada_info(int* param);
int cmd_set_player_sleep(int* param);
int cmd_is_open_door(int* param);
int cmd_chara_lock_move(int* param);
int cmd_get_reward_tom(int* param);
int cmd_check_hit_surface(int* param);
int cmd_set_door_close(int* param);
int cmd_start_game(int* param);
int cmd_opening_backcolor(int* param);
int cmd_set_camera_limit(int* param);
int cmd_set_van_and_basha(int* param);
int cmd_set_basha_go_into(int* param);
int cmd_chara_voice(int* param);
int cmd_check_player_item(int* param);
int cmd_save_last_party();
int cmd_set_chara_motion2(int* param);
int cmd_set_unused_extra_chara(int* param);
int cmd_check_shoplist(int* param);
int cmd_is_not_go_into_tenku(int* param);
int cmd_set_end_roll_clear(int* param);

int cmd_set_my_taishi(int* param);
int cmd_check_taishi_max(int* param);
int cmd_map_camera_default_angle(int* param);
int cmd_chara_mortion_lock(int* param);
int cmd_set_fighting_colosseum_mode(int* param);
int cmd_map_black(int* param);

int cmd_debug_print(int* param);
int cmd_set_item(int* param);
int cmd_set_gold(int* param);
int cmd_set_coin(int* param);
int cmd_is_procure_item(int* param);
int cmd_mini_game(int* param);
int cmd_is_hostage(int* param);
int cmd_set_ruura_lock(int* param);
int cmd_set_ranaruta(int* param);
int cmd_invalidation_rula(int* param);
int cmd_check_money(int* param);
int cmd_check_hero_level(int* param);
int cmd_reset_sidejob_pay(int* param);
int cmd_get_sidejob_pay(int* param);
int cmd_check_sidejob_pay(int* param);
int cmd_set_endor_event_item(int* param);
int cmd_check_endor_event_item(int* param);
int cmd_furniture_move_request(int* param);

int cmd_set_overview_point(int* param);
int cmd_set_overview_point2(int* param);
int cmd_world_image_map_mark(int* param);
int cmd_show_map_objects(int* param);
int cmd_set_camera_default_angle(int* param);
int cmd_set_furniture_flag(int* param);
int cmd_set_player_position(int* param);
int cmd_set_player_direction(int* param);
int cmd_is_speaked(int* param);
int cmd_dqv_02128980(int* param);             // the envoy's object's picture into the museum (DqvTownCommand021287d0.cpp)
int cmd_dqv_021289cc(int* param);             // the envoy's name as user string 0
// DqvTownCommand02128a0c.cpp: the museum and envoy checks
int cmd_dqv_02128a0c(int* param);
int cmd_dqv_02128a8c(int* param);
int cmd_dqv_02128b78(int* param);
int cmd_dqv_02128bd8(int* param);
int cmd_dqv_02128ce4(int* param);
int cmd_dqv_02128d2c(int* param);
int cmd_dqv_02128d3c(int* param);
int cmd_dqv_02128f44(int* param);
int cmd_dqv_02129018(int* param);
int cmd_dqv_021290c4(int* param);
int cmd_dqv_0212921c(int* param);
int cmd_speak_to_player(int* param);
int cmd_speak_to_player2(int* param);
int cmd_set_x_wins(int* param);

int cmd_set_character_position(int* param);
int cmd_set_character_direction(int* param);
int cmd_character_action_sleep(int* param);
int cmd_character_action_display(int* param);
int cmd_character_action_near(int* param);
int cmd_map_animation_a(int* param);
int cmd_set_map_collision(int* param);
int cmd_chara_set_priority_sure_appointment(int* param);
int cmd_chara_set_normal_sure_appointment(int* param);
int cmd_chara_set_normal_sure(int* param);
int cmd_chara_talk_to_player_sure(int* param);
int cmd_set_surechigai_level(int* param);
int cmd_character_action_stepping(int* param);
int cmd_character_action_still(int* param);
int cmd_character_action_wriggle(int* param);
int cmd_player_action_stepping(int* param);
int cmd_player_action_still(int* param);
int cmd_player_action_wriggle(int* param);
int cmd_set_character_collision(int* param);
int cmd_is_trigger(int* param);
int cmd_is_trigger2(int* param);
int cmd_is_trigger3(int* param);
int cmd_character_action_pursue(int* param);
int cmd_character_move_roam(int* param);
int cmd_is_trigger_character(int* param);
int cmd_is_trigger2_character(int* param);
int cmd_party_join(int* param);
int cmd_party_quit(int* param);

extern "C" {
}

// DQV: the map commands of TownCommand_02148f9c.cpp
int unkfunc_dqv_02148ff8(int* param);         // an event door (its message when shut)
int unkfunc_dqv_02149158(int* param);         // is the coffer opened
int unkfunc_dqv_02149220(int* param);         // the camera lock
int unkfunc_dqv_021496e0(int* param);         // an event item usable
int unkfunc_dqv_02149704(int* param);
int unkfunc_dqv_02149718(int* param);         // the sliding block puzzle reset
int unkfunc_dqv_0214972c(int* param);         // and set up
int unkfunc_dqv_02149740(int* param);         // a map object faces the player
int unkfunc_dqv_021497a8(int* param);         // is the sugoroku's state the one asked
int unkfunc_dqv_02149810(int* param);         // the rails: a switch's pair
int unkfunc_dqv_02149840(int* param);         // the pairs of an object thrown
int unkfunc_dqv_0214985c(int* param);         // a collision surface erased, marked, put back
int unkfunc_dqv_021498b0(int* param);         // is the map object searched a new one
int unkfunc_dqv_02149954(int* param);         // the map uids the search accepts
int unkfunc_dqv_021499ac(int* param);         // is the surface hit the one asked
int unkfunc_dqv_02149afc(int* param);         // a sliding map object added
int unkfunc_dqv_02149b2c(int* param);         // the raft put where the party stands
int unkfunc_dqv_02149b80(int* param);         // a map object's collision moved
int unkfunc_dqv_02149bb0(int* param);         // the placed character follows a map object
int unkfunc_dqv_02149bec(int* param);         // the second cart moves on
int unkfunc_dqv_02149c30(int* param);         // has it stopped
int unkfunc_dqv_02149c4c(int* param);         // a cart put at a position
int unkfunc_dqv_02149c90(int* param);
int unkfunc_dqv_02149c9c(int* param);         // a cart passed by
int unkfunc_dqv_02149cb0(int* param);
int unkfunc_dqv_02149cc4(int* param);         // the ship put on a map
int unkfunc_dqv_02149e24(int* param);         // the party's places kept for the map
int unkfunc_dqv_02149e44(int* param);         // the hero's equipment put away (0) or given back (1)
int unkfunc_dqv_02149fa4(int* param);         // a placed character joins the party
int unkfunc_dqv_0214a088(int* param);         // a member leaves the party, placed where it stood
int unkfunc_dqv_0214a1c4(int* param);         // the wagon and the carriage placed
int unkfunc_dqv_0214a758(int* param);         // the party's script collision bit 4
int unkfunc_dqv_0214a788(int* param);         // the player follows a map object at an offset
int cmd_set_party_mark(int* param);           // DQIV's (CommonCommand.cpp), ov001's in DQV
int unkfunc_dqv_0214aad8();                      // DQV: ov001, data_020d4678.unk_58 = 1 (no parameters)
// DQV: TownCommand_021314a8.cpp's own commands
int cmd_dqv_021316f4(int* param);              // the character's event lock off, stepping if asked
int cmd_dqv_02131ae4(int* param);              // its map object (setMapUid)
int cmd_dqv_02131b80(int* param);              // a motion, looped unless the second word is set
int cmd_dqv_02131bb4(int* param);              // its scale
int cmd_dqv_02131bf4(int* param);              // setBoxTestOff
int cmd_dqv_021329c0(int* param);              // to one of the ten places kept with the stage flags
int cmd_dqv_021329f4(int* param);              // its place kept in one of the ten
int cmd_dqv_02132a30(int* param);              // it and another character talk to each other
int cmd_dqv_02132a70(int* param);              // flag 0x8000 (unkfunc_dqv_0213a12c)
int cmd_dqv_02132a90(int* param);              // an extra collision box
