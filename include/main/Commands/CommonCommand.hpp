#pragma once
#include "main/text/TextAPI.hpp"
#include "main/global/GlobalDQ4.hpp"
struct TownPartyDraw;
#include "main/cmn/CommonCalculate.hpp"
#include "main/script/ScriptBaseCommand.hpp"
#include "main/window/CommandWindow.hpp"
#include "globaldefs.h"
#include "GameInfo.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/object/DisplayCharacter.hpp"
#include "main/encount/Encount.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/script/ScriptSystem.hpp"
#include "ov000/town/TownSystem.hpp"
#include "ov001/fld/FieldSystem.hpp"

struct FieldPlayerManager;
struct TownPlayerManager;
struct TownCharacterManager;
struct TownStageManager;

struct CommandParameter;

struct ScriptCommand {
    virtual void initialize(char* scriptParam) = 0;
    virtual void execute() {}   
    virtual void terminate() {} 
    virtual int isEnd() = 0;
    ScriptCommand() {}
    ~ScriptCommand() {}
    int exec(CommandParameter* command);
};
int checkCommandType(CommandParameter* command);

enum TriggerCheck {
    TRIGGER_CHECK_0,
    TRIGGER_CHECK_1,
    TRIGGER_CHECK_2,
    TRIGGER_CHECK_3,
    TRIGGER_CHECK_4,
    TRIGGER_CHECK_5,
};

int cmd_setup(int* param);
int cmd_message1(int* param);
int cmd_message2(int* param);
int cmd_random_message(int* param);
int cmd_is_timezone(int* param);
int cmd_set_timezone(int* param);
int cmd_is_player_status_dead(int* param);
int cmd_is_party_ride_carriage(int* param);
int cmd_is_party_member(int* param);
int cmd_is_party_order(int* param);
int cmd_set_party_total_recovery(int* param);

int cmd_get_flag(int* param);
int cmd_set_flag(int* param);
int cmd_encount(int* param);
int cmd_encount_set_flag(int* param);
int cmd_encount_first_strike(int* param);
int cmd_set_party_join_carriage();
int cmd_set_town_to_field_link(int* param);
int cmn_set_field_to_town_link(int* param);
int cmd_is_trigger_forward(int* param);
int cmd_set_encount_disable(int* param);
int cmd_set_encount_stage_disable(int* param);
int cmd_set_demolition_fightingarena(int* param);
int cmd_event_chapter_end(int* param);
int cmd_chapter_restore(int* param);
int cmd_chapter_restore_coin(int* param);
int cmd_is_battle_turn(int* param);
int cmd_set_random(int* param);
int cmd_set_random2(int* param);
int cmd_set_music(int* param);
int cmd_music_pause(int* param);
int cmd_play_music_now_map(int* param);
int cmd_set_wait_counter(int* param);
int cmd_is_wait_counter(int* param);
int cmd_is_push_key(int* param);
int cmd_wait_operation(int* param);
int cmd_set_day_count(int* param);
int cmd_is_day_count(int* param);
int cmd_add_nene_count(int* param);
int cmd_set_chapter(int* param);
int cmd_chapter_store(int* param);
int cmd_map_link_field_direct(int* param);
int cmd_floor_change(int* param);
int cmd_floor_exit(int* param);
int cmd_set_map_link_on_off(int* param);
int cmd_change_map_link(int* param);
int cmd_set_vehicle(int* param);
int cmd_not_play_normal_sound(int* param);
int cmd_check_member_type(int* param);
int cmd_check_member_num(int* param);
int cmd_set_sleep_near(int* param);
int cmd_string_print(int* param);
int cmd_player_lock(int* param);
int cmd_set_macro_actor();
int cmd_set_macro_target();
int cmd_set_macro_target_index(int* param);
int cmd_set_macro_prisoner();
int cmd_set_macro_x_item1(int* param);
int cmd_set_macro_i_name(int* param);
int cmd_barrier_disruption(int* param);
int cmd_is_barrier_disruption(int* param);
int cmd_set_party_join(int* param);
int cmd_set_party_quit(int* param);
int cmd_party_del2(int* param);
int cmd_battle_end_flag_set(int* param);
int cmd_not_use_load_message();
int cmd_set_message_sound(int* param);
int cmd_is_monster(int* param);
int cmd_set_party_mark(int* param);
int cmd_set_player_henge_endless(int* param);
int cmd_set_party_call_carriage(int* param);
int cmd_set_forward_counter(int* param);
int cmd_setup_music(int* param);
int cmd_check_hero_sex(int* param);
int cmd_stream_play(int* param);
int cmd_is_load_init(int* param);
int cmd_check_search_action(int* param);
int cmd_set_no_search_message(int* param);
int cmd_set_timezone_pause(int* param);
int cmd_is_party_top(int* param);
int cmd_is_not_party_top(int* param);
int cmd_is_party_all(int* param);
int cmd_is_not_party_all(int* param);
int cmd_is_party_head_count(int* param);
int cmd_is_not_party_head_count(int* param);
int cmd_set_se(int* param);
int cmd_cut_se(int* param);
int cmd_set_bgm(int* param);           // DQV: main 0x02035A58 (DqvSoundCommand.cpp)
int cmd_set_sub_bgm(int* param);       // DQV
int cmd_cut_sub_bgm(int* param);       // DQV
int cmd_set_player_recovery(int* param);
int cmd_set_player_in_carriage(int* param);
int cmd_set_player_ride_on(int* param);
int cmd_set_ship_pos(int* param);
int cmd_set_title_part(int* param);

int cmd_field_symbol_disp(int* param);  // DQV: main 0x020308D0

// DQV: commands only DQV has (the script command switch calls them; named by
// address until their DQIV counterparts or names are known)
int cmd_dqv_02026908(int* param);
int cmd_dqv_0202693c(int* param);
int cmd_dqv_0202694c(int* param);
int cmd_dqv_0202b8b0(int* param);
int cmd_dqv_0202bc04(int* param);
int cmd_dqv_0202bc18(int* param);
int cmd_dqv_0202bc40(int* param);
int cmd_dqv_0202bc5c(int* param);
int cmd_dqv_0202bcac(int* param);
int cmd_dqv_0202bcd8(int* param);
int cmd_dqv_0202bddc(int* param);
int cmd_dqv_0202be68(int* param);
int cmd_dqv_0202bfc4(int* param);
int cmd_dqv_0202c194(int* param);
int cmd_dqv_0202c3f4();
int cmd_dqv_0202c410();
int cmd_dqv_0202c4dc(int* param);
int cmd_dqv_0202c4f0(int* param);
int cmd_dqv_0202c56c(int* param);
int cmd_dqv_0202c58c(int* param);
int cmd_dqv_0202c67c(int* param);
int cmd_dqv_0202c6b4(int* param);
int cmd_dqv_0202c6c8(int* param);
int cmd_dqv_0202c6fc();
int cmd_dqv_0202c7b4(int* param);
int cmd_dqv_0202cac8(int* param);
int cmd_dqv_0202d1ac(int* param);
int cmd_dqv_0202d208(int* param);
int cmd_dqv_0202d2d0(int* param);
int cmd_dqv_0202d2e4(int* param);
int cmd_dqv_0202d3b8(int* param);
int cmd_dqv_0202d4c4(int* param);
int cmd_dqv_0202d56c(int* param);
int cmd_dqv_0202d5e4(int* param);
int cmd_dqv_0202d69c(int* param);
int cmd_dqv_0202d7e8(int* param);
int cmd_dqv_0202d8c4(int* param);
int cmd_dqv_0202da04(int* param);
int cmd_dqv_0202da18(int* param);
int cmd_dqv_0202dadc(int* param);
int cmd_dqv_0202db80(int* param);
int cmd_dqv_0202dd9c(int* param);
int cmd_dqv_0202de08(int* param);
int cmd_dqv_0202dea4(int* param);
int cmd_dqv_0202e09c(int* param);
int cmd_dqv_0202e0e4(int* param);
int cmd_dqv_0202e114(int* param);
int cmd_dqv_0202e128();
int cmd_dqv_0202e1e0(int* param);
int cmd_dqv_0202e260(int* param);
int cmd_dqv_0202e334(int* param);
int cmd_dqv_0202e338(int* param);
int cmd_dqv_0202e574(int* param);
int cmd_dqv_0202e5a8(int* param);
int cmd_dqv_0202e658(int* param);
int cmd_dqv_0202e66c(int* param);
int cmd_dqv_0202e698(int* param);
int cmd_dqv_0202e6ac(int* param);
int cmd_dqv_0202e6bc(int* param);
int cmd_dqv_0202e6f8(int* param);
int cmd_dqv_0202e708(int* param);
int cmd_dqv_0202e900(int* param);
int cmd_dqv_0202e93c(int* param);
int cmd_dqv_0202e940(int* param);
int cmd_dqv_0202e944(int* param);
int cmd_dqv_0202e97c(int* param);
int cmd_dqv_0202e9bc();
int cmd_dqv_0202ea4c(int* param);
int cmd_dqv_0202ea84(int* param);
int cmd_dqv_0202eae0(int* param);
int cmd_dqv_0202eb1c(int* param);
int cmd_dqv_0202eb44(int* param);
int cmd_dqv_0202ebc0(int* param);
int cmd_dqv_0202ed28(int* param);
int cmd_dqv_0202ee5c(int* param);
int cmd_dqv_0202ee60(int* param);
int cmd_dqv_0202eeac(int* param);
int cmd_dqv_0202eebc(int* param);
int cmd_dqv_0202eedc(int* param);
int cmd_dqv_0202eee8(int* param);
int cmd_dqv_0202ef08(int* param);
int cmd_dqv_0202ef6c(int* param);
int cmd_dqv_0202ef84(int* param);
int cmd_dqv_0202eff8(int* param);
int cmd_dqv_0202f04c(int* param);
int cmd_dqv_0202f0a8(int* param);
int cmd_dqv_0202f0c0(int* param);
int cmd_dqv_0202f138(int* param);
int cmd_dqv_0202f148(int* param);
int cmd_dqv_0202f1fc(int* param);
int cmd_dqv_0202f2d8(int* param);
int cmd_dqv_0202f2ec(int* param);
int cmd_dqv_0202f344(int* param);
int cmd_dqv_0202f3ac(int* param);
int cmd_dqv_0202f3fc(int* param);
int cmd_dqv_0202f4ac(int* param);
int cmd_dqv_0202f4c0(int* param);
int cmd_dqv_0202f528(int* param);
int cmd_dqv_0202f544(int* param);
int cmd_dqv_0202f58c(int* param);
int cmd_dqv_0202f5ac(int* param);
int cmd_dqv_0202f69c(int* param);
int cmd_dqv_0202f6b0(int* param);
int cmd_dqv_0202f710(int* param);
int cmd_dqv_0202f71c(int* param);
int cmd_dqv_0202f760(int* param);
int cmd_dqv_0202f8d8(int* param);
int cmd_dqv_0202f8e4(int* param);
int cmd_dqv_0202f910(int* param);
int cmd_dqv_0202f948(int* param);
int cmd_dqv_0202f9d0(int* param);
int cmd_dqv_0202fa30(int* param);
int cmd_dqv_0202fa70(int* param);
int cmd_dqv_0202fafc(int* param);
int cmd_dqv_0202fbe8(int* param);
int cmd_dqv_0202fc58(int* param);
int cmd_dqv_0202fc7c(int* param);
int cmd_dqv_0202fca0(int* param);
int cmd_dqv_0202fcec();
int cmd_dqv_0202fd04(int* param);
int cmd_dqv_0202fd14(int* param);
int cmd_dqv_0202fd88(int* param);
int cmd_dqv_0202fe20(int* param);
int cmd_dqv_0202fe74(int* param);
int cmd_dqv_0202fffc(int* param);
void unkfunc_dqv_0202feec(int index, int type, int item);   // DQV: a member equips an item of a kind
int cmd_dqv_0203000c(int* param);
int cmd_dqv_02030158(int* param);
int cmd_dqv_02030198(int* param);
int cmd_dqv_02030224(int* param);
int cmd_dqv_020302ac(int* param);
int cmd_dqv_02030330(int* param);
int cmd_dqv_02030350(int* param);
int cmd_dqv_0203036c(int* param);
int cmd_dqv_020303e0(int* param);
int cmd_dqv_020304b0(int* param);
int cmd_dqv_020304e8(int* param);
int cmd_dqv_02030598(int* param);
int cmd_dqv_020305fc(int* param);
int cmd_dqv_0203069c(int* param);
int cmd_dqv_02030720(int* param);
int cmd_dqv_02030784(int* param);
int cmd_dqv_020307b0(int* param);
int cmd_dqv_02030858(int* param);
int cmd_dqv_02030898(int* param);
int cmd_dqv_020308bc(int* param);
int cmd_dqv_020308e8(int* param);
int cmd_dqv_02034aac(int* param);
int cmd_dqv_02034af0(int* param);
int cmd_dqv_02034b28(int* param);
int cmd_dqv_02034b70();
int cmd_dqv_02034bb8(int* param);
int cmd_dqv_02034be0(int* param);
int cmd_dqv_02034c40(int* param);
int cmd_dqv_02034c54(int* param);
int cmd_dqv_02034c6c(int* param);
int cmd_dqv_02034cbc(int* param);
int cmd_dqv_02034d08(int* param);
int cmd_dqv_02034d7c(int* param);
int cmd_dqv_02034dc4(int* param);
int cmd_dqv_02034e18(int* param);
int cmd_dqv_02034e58(int* param);


short getPartyHeadCount(int* param);
short selectHeadCount(short count, short alive, int mode);
int unkfunc_020254b8(int index, int type);
int isMemberSexMatch(int index, int type);
int isMemberAliveMatch(int index, int type);
