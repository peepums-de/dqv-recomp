// PC host: dq_call_game (rt.h), the Thor runtime's calls into the game by
// retail address. On the Thor the handlers run the game's ARM code at that
// address; here each address the runtime calls maps to the native function
// (its symbol: the same name as in config/eur/arm9/symbols.txt) and its
// convention (members thiscall, `this` the first argument word; static and
// free functions cdecl). Arguments: args[0..3] are r0-r3, a fifth one and on
// are the words at sp (as the handlers lay them out). A hooked function's
// *_original (pc_hooks.h) runs its real function.
//
// Callers (runtime/src): wide.cpp, party.cpp, town.cpp, turns.cpp,
// sound.cpp. A new call site needs its address here.
#include "pc_host.h"
#include "pc_hooks.h"
#include "pc_plat.h"

#include "rt.h"
#include "dqv_eur.h"

#define GAME(sym) PC_GAME_SYM(sym)
#define THISCALL PC_THISCALL

// ------------------------------------------------ the game's functions
extern "C" {
// encount (wide.cpp's forced battle, party.cpp's fight again)
u32 g_encount_getSingleton() GAME("_ZN7encount7Encount12getSingletonEv");
void THISCALL g_encount_forceBrew(u32 self, u32 tile) GAME("_ZN7encount7Encount9forceBrewEi");
bool THISCALL g_encount_brew(u32 self) GAME("_ZN7encount7Encount4brewEv");
void THISCALL g_encount_setMonsterCountName(u32 self) GAME("_ZN7encount7Encount19setMonsterCountNameEv");
void THISCALL g_tile_setup(u32 self, u32 tile) GAME("_ZN7encount7Encount4Tile5setupEi");
void THISCALL g_thinning_setup(u32 self, u32 index, u32 count) GAME("_ZN7encount15EncountThinning5setupEPiS1_");
void THISCALL g_thinning_exec(u32 self) GAME("_ZN7encount15EncountThinning12execThinningEv");
void THISCALL g_global_acceptBattle(u32 self) GAME("_ZN9DqvGlobal12acceptBattleEv");
// the town's edge to the world map (wide.cpp, debug)
u32 g_townPlayerManager_getSingleton() GAME("_ZN17TownPlayerManager12getSingletonEv");
void THISCALL g_townPlayerManager_setRemote(u32 self, u32 flag) GAME("_ZN17TownPlayerManager9setRemoteEi");
void THISCALL g_global_startPart10(u32 self) GAME("_ZN9DqvGlobal20unkfunc_dqv_02009cacEv");
int g_cmd_minigame(u32 param) GAME("_Z16cmd_dqv_0202ed28Pi");
int g_script_command(u32 param) GAME("_Z15CommandFunctionP16CommandParameter");
void THISCALL g_global_startPart7(u32 self) GAME("_ZN9DqvGlobal20unkfunc_dqv_02009c3cEv");
void THISCALL g_global_startPart9(u32 self) GAME("_ZN9DqvGlobal20unkfunc_dqv_02009c70Ev");
void THISCALL g_global_startPart8(u32 self) GAME("_ZN9DqvGlobal20unkfunc_dqv_02009ce8Ev");
void THISCALL g_global_startPart22(u32 self) GAME("_ZN9DqvGlobal20unkfunc_dqv_02009d1cEv");
void THISCALL g_gameStart_setExtraExitTown(u32 self, u32 map, u32 exit) GAME("_ZN12DqvGameStart16setExtraExitTownEii");
void THISCALL g_gameStart_setExtraExitField(u32 self, u32 map, u32 pos) GAME("_ZN12DqvGameStart17setExtraExitFieldEiPN3dss12Fix32Vector3E");
// texts and data tables (party.cpp, town.cpp)
int THISCALL g_extract_text(u32 self, u32 dst, u32 size, u32 type, u32 no, u32 ex, u32 plural) GAME("_ZN13TextExtractor12extract_textEPciiiii");
u32 THISCALL g_levelDataTable_get(u32 self, u32 index, u32 buffer, u32 file, u32 arg) GAME("_ZN14LevelDataTable3getEiPvPKci");
int g_useItem_getItemType(u32 item) GAME("_ZN6status7UseItem11getItemTypeEi");
int g_useAction_getWordDBIndex(u32 action) GAME("_ZN6status9UseAction14getWordDBIndexEi");
u32 g_haveStatus_getLevelupInfo(u32 chara, u32 level) GAME("_ZN6status10HaveStatus14getLevelupInfoEii");
int g_saveLoad_getPlaceNameNo(u32 chapter, u32 name) GAME("_ZN7profile8SaveLoad14getPlaceNameNoEiPc");
// the monster book (party.cpp)
int THISCALL g_battleResult_getMonsterNo(u32 self, u32 entry) GAME("_ZN6status12BattleResult12getMonsterNoEj");
u32 THISCALL g_battleResult_getMaxExp(u32 self, u32 entry) GAME("_ZN6status12BattleResult9getMaxExpEj");
u32 THISCALL g_battleResult_getMaxGold(u32 self, u32 entry) GAME("_ZN6status12BattleResult10getMaxGoldEj");
// the party (party.cpp, town.cpp, turns.cpp)
bool THISCALL g_hsi_isEquipEnable(u32 self, u32 item) GAME("_ZN6status14HaveStatusInfo13isEquipEnableEi");
unsigned char THISCALL g_hsi_getChangeStrength(u32 self, u32 item) GAME("_ZN6status14HaveStatusInfo17getChangeStrengthEi");
short THISCALL g_hsi_getChangeAttack(u32 self, u32 item) GAME("_ZN6status14HaveStatusInfo15getChangeAttackEi");
short THISCALL g_hsi_getChangeDefence(u32 self, u32 item) GAME("_ZN6status14HaveStatusInfo16getChangeDefenceEi");
unsigned char THISCALL g_hsi_getChangeAgility(u32 self, u32 item) GAME("_ZN6status14HaveStatusInfo16getChangeAgilityEi");
unsigned char THISCALL g_hsi_getChangeWisdom(u32 self, u32 item) GAME("_ZN6status14HaveStatusInfo15getChangeWisdomEi");
unsigned char THISCALL g_hsi_getChangeLuck(u32 self, u32 item) GAME("_ZN6status14HaveStatusInfo13getChangeLuckEi");
bool THISCALL g_hsi_isDeath(u32 self) GAME("_ZN6status14HaveStatusInfo7isDeathEv");
int THISCALL g_hsi_getIconIndex(u32 self) GAME("_ZN6status14HaveStatusInfo12getIconIndexEv");
int THISCALL g_haveItemSack_adds(u32 self, u32 item, u32 count) GAME("_ZN6status12HaveItemSack4addsEii");
int THISCALL g_party_getSortIndex(u32 self, u32 player) GAME("_ZN6status11PartyStatus12getSortIndexEi");
u32 THISCALL g_party_getPlayerStatus(u32 self, u32 index) GAME("_ZN6status11PartyStatus15getPlayerStatusEi");
void THISCALL g_party_setDisplayMode(u32 self) GAME("_ZN6status11PartyStatus14setDisplayModeEv");
int THISCALL g_party_getCarriageOutCount(u32 self) GAME("_ZN6status11PartyStatus19getCarriageOutCountEv");
// the town (town.cpp)
void THISCALL g_camera_setAngle(u32 self, u32 angle) GAME("_ZN3dss6Camera8setAngleERKNS_12Vector3shortE");
void THISCALL g_townActionWalk_clearSearch(u32 self) GAME("_ZN14TownActionWalk11clearSearchEv");
int THISCALL g_charaData_getVehiclesRecordBySymbol(u32 self, u32 symbol) GAME("_ZN9CharaData25getVehiclesRecordBySymbolEi");
void THISCALL g_global_getMapNameOf(u32 self, u32 dst, u32 map) GAME("_ZN9DqvGlobal12getMapNameOfEPci");
int THISCALL g_global_getFieldType(u32 self) GAME("_ZN9DqvGlobal12getFieldTypeEv");
bool THISCALL g_gameFlag_check(u32 self, u32 index) GAME("_ZN6status8GameFlag5checkEj");
void THISCALL g_stageFlags_setRura(u32 self, u32 field) GAME("_ZN13DqvStageFlags20unkfunc_dqv_02032474Ei");
void THISCALL g_partyTalk_collect(u32 self) GAME("_ZN3cmn9PartyTalk20unkfunc_dqv_02016f84Ev");
void THISCALL g_partyTalk_reset(u32 self) GAME("_ZN3cmn9PartyTalk14resetPartyTalkEv");
void g_talkYounen_load() GAME("_ZN15PartyTalkYounen4loadEv");
void g_talkYounen_unload() GAME("_ZN15PartyTalkYounen6unloadEv");
void g_talkYounenIndex_load() GAME("_ZN24PartyTalkYounenIndexData4loadEv");
void g_talkYounenIndex_unload() GAME("_ZN24PartyTalkYounenIndexData6unloadEv");
void g_talkSeinen_load() GAME("_ZN15PartyTalkSeinen4loadEv");
void g_talkSeinen_unload() GAME("_ZN15PartyTalkSeinen6unloadEv");
void g_talkSeinenIndex_load() GAME("_ZN24PartyTalkSeinenIndexData4loadEv");
void g_talkSeinenIndex_unload() GAME("_ZN24PartyTalkSeinenIndexData6unloadEv");
void g_talkSounen_load() GAME("_ZN15PartyTalkSounen4loadEv");
void g_talkSounen_unload() GAME("_ZN15PartyTalkSounen6unloadEv");
void g_talkSounenIndex_load() GAME("_ZN24PartyTalkSounenIndexData4loadEv");
void g_talkSounenIndex_unload() GAME("_ZN24PartyTalkSounenIndexData6unloadEv");
void g_talkEnding_load() GAME("_ZN15PartyTalkEnding4loadEv");
void g_talkEnding_unload() GAME("_ZN15PartyTalkEnding6unloadEv");
void g_talkEndingIndex_load() GAME("_ZN24PartyTalkEndingIndexData4loadEv");
void g_talkEndingIndex_unload() GAME("_ZN24PartyTalkEndingIndexData6unloadEv");
// the game's own settings (party.cpp settings_frame: the Thor app's Settings rows)
void THISCALL g_option_setBgmVolume(u32 self, u32 v) GAME("_ZN6status12OptionStatus12setBgmVolumeEc");
void THISCALL g_option_setSeVolume(u32 self, u32 v) GAME("_ZN6status12OptionStatus11setSeVolumeEc");
void THISCALL g_option_setBattleSpeed(u32 self, u32 v) GAME("_ZN6status12OptionStatus14setBattleSpeedEc");
// sound (sound.cpp): NNS_SndPlayerSetVolume(handle, volume)
void g_snd_setVolume(u32 handle, u32 volume) GAME("func_020734cc");
}

namespace {

typedef u32 (*Thunk)(const u32* a, const u32* s);
struct Entry {
    u32 addr;  // retail, Thumb bit clear
    Thunk fn;
    const char* name;
};

// a: r0-r3; s: the stack words (arguments five and on)
#define R(expr) [](const u32* a, const u32* s) -> u32 { (void)a, (void)s; return static_cast<u32>(expr); }
#define V(expr) [](const u32* a, const u32* s) -> u32 { (void)a, (void)s; expr; return 0; }

const Entry kGame[] = {
    // wide.cpp
    {0x02023b1c, R(g_encount_getSingleton()), "encount::Encount::getSingleton"},
    {0x02023dc0, V(g_encount_forceBrew(a[0], a[1])), "encount::Encount::forceBrew"},
    {0x0213cf04, R(g_townPlayerManager_getSingleton()), "TownPlayerManager::getSingleton"},
    {0x0213dadc, V(g_townPlayerManager_setRemote(a[0], a[1])), "TownPlayerManager::setRemote"},
    {0x02013a40, V(g_gameStart_setExtraExitField(a[0], a[1], a[2])), "DqvGameStart::setExtraExitField"},
    // party.cpp, town.cpp: texts, tables
    {0x0206cf40, R(g_extract_text(a[0], a[1], a[2], a[3], s[0], s[1], s[2])), "TextExtractor::extract_text"},
    {0x0206e36c, R(g_levelDataTable_get(a[0], a[1], a[2], a[3], s[0])), "LevelDataTable::get"},
    {0x020229cc, R(g_useItem_getItemType(a[0])), "status::UseItem::getItemType"},
    {0x02021c58, R(g_useAction_getWordDBIndex(a[0])), "status::UseAction::getWordDBIndex"},
    {0x0200d7c8, R(g_haveStatus_getLevelupInfo(a[0], a[1])), "status::HaveStatus::getLevelupInfo"},
    {0x020412dc, R(g_saveLoad_getPlaceNameNo(a[0], a[1])), "profile::SaveLoad::getPlaceNameNo"},
    // party.cpp: the monster book, previews, cheats
    {0x020310f8, R(g_battleResult_getMonsterNo(a[0], a[1])), "status::BattleResult::getMonsterNo"},
    {0x02030f2c, R(g_battleResult_getMaxExp(a[0], a[1])), "status::BattleResult::getMaxExp"},
    {0x02030f5c, R(g_battleResult_getMaxGold(a[0], a[1])), "status::BattleResult::getMaxGold"},
    {0x0200f314, R(g_hsi_isEquipEnable(a[0], a[1])), "status::HaveStatusInfo::isEquipEnable"},
    // (the first three are hooked: through the hook, as on the Thor)
    {0x0200eed8, R(static_cast<s32>(g_hsi_getChangeAttack(a[0], a[1]))), "status::HaveStatusInfo::getChangeAttack"},
    {0x0200ef7c, R(static_cast<s32>(g_hsi_getChangeDefence(a[0], a[1]))), "status::HaveStatusInfo::getChangeDefence"},
    {0x0200ec30, R(g_hsi_getChangeStrength(a[0], a[1])), "status::HaveStatusInfo::getChangeStrength"},
    {0x0200eccc, R(g_hsi_getChangeAgility(a[0], a[1])), "status::HaveStatusInfo::getChangeAgility"},
    {0x0200ed74, R(g_hsi_getChangeWisdom(a[0], a[1])), "status::HaveStatusInfo::getChangeWisdom"},
    {0x0200ee38, R(g_hsi_getChangeLuck(a[0], a[1])), "status::HaveStatusInfo::getChangeLuck"},
    {0x02010a30, R(g_haveItemSack_adds(a[0], a[1], a[2])), "status::HaveItemSack::adds"},
    {0x020353c0, V(g_tile_setup(a[0], a[1])), "encount::Encount::Tile::setup"},
    {0x02023d60, R(g_encount_brew(a[0])), "encount::Encount::brew"},
    {0x02036fa4, V(g_thinning_setup(a[0], a[1], a[2])), "encount::EncountThinning::setup"},
    {0x02036fac, V(g_thinning_exec(a[0])), "encount::EncountThinning::execThinning"},
    {0x02023ed8, V(g_encount_setMonsterCountName(a[0])), "encount::Encount::setMonsterCountName"},
    {0x02009e54, V(g_global_acceptBattle(a[0])), "DqvGlobal::acceptBattle"},
    // town.cpp
    {0x02046a10, V(g_camera_setAngle(a[0], a[1])), "dss::Camera::setAngle"},
    {0x02133cf8, V(g_townActionWalk_clearSearch(a[0])), "TownActionWalk::clearSearch"},
    {0x02038b64, R(g_charaData_getVehiclesRecordBySymbol(a[0], a[1])), "CharaData::getVehiclesRecordBySymbol"},
    {0x02009dac, V(g_global_getMapNameOf(a[0], a[1], a[2])), "DqvGlobal::getMapNameOf"},
    {0x0203133c, R(g_gameFlag_check(a[0], a[1])), "status::GameFlag::check"},
    {0x0200be88, R(g_party_getSortIndex(a[0], a[1])), "status::PartyStatus::getSortIndex"},
    {0x0200bd90, R(g_party_getPlayerStatus(a[0], a[1])), "status::PartyStatus::getPlayerStatus"},
    {0x0200f05c, R(g_hsi_isDeath(a[0])), "status::HaveStatusInfo::isDeath"},
    {0x0200c060, V(g_party_setDisplayMode(a[0])), "status::PartyStatus::setDisplayMode"},
    {0x0200c8dc, R(g_party_getCarriageOutCount(a[0])), "status::PartyStatus::getCarriageOutCount"},
    {0x02009e18, R(g_global_getFieldType(a[0])), "DqvGlobal::getFieldType"},
    {0x02009cac, V(g_global_startPart10(a[0])), "DqvGlobal::unkfunc_dqv_02009cac"},
    {0x0202ed28, R(g_cmd_minigame(a[0])), "cmd_dqv_0202ed28"},
    {0x02024120, R(g_script_command(a[0])), "CommandFunction"},
    {0x02009c3c, V(g_global_startPart7(a[0])), "DqvGlobal::unkfunc_dqv_02009c3c"},
    {0x02009c70, V(g_global_startPart9(a[0])), "DqvGlobal::unkfunc_dqv_02009c70"},
    {0x02009ce8, V(g_global_startPart8(a[0])), "DqvGlobal::unkfunc_dqv_02009ce8"},
    {0x02009d1c, V(g_global_startPart22(a[0])), "DqvGlobal::unkfunc_dqv_02009d1c"},
    {0x0201379c, V(g_gameStart_setExtraExitTown(a[0], a[1], a[2])), "DqvGameStart::setExtraExitTown"},
    {0x02032474, V(g_stageFlags_setRura(a[0], a[1])), "DqvStageFlags::unkfunc_dqv_02032474"},
    {0x02016f84, V(g_partyTalk_collect(a[0])), "cmn::PartyTalk::unkfunc_dqv_02016f84"},
    {0x02016e58, V(g_partyTalk_reset(a[0])), "cmn::PartyTalk::resetPartyTalk"},
    {0x02039b30, V(g_talkYounen_load()), "PartyTalkYounen::load"},
    {0x0204382c, V(g_talkYounenIndex_load()), "PartyTalkYounenIndexData::load"},
    {0x02039b74, V(g_talkYounen_unload()), "PartyTalkYounen::unload"},
    {0x02043884, V(g_talkYounenIndex_unload()), "PartyTalkYounenIndexData::unload"},
    {0x02039a78, V(g_talkSeinen_load()), "PartyTalkSeinen::load"},
    {0x0204374c, V(g_talkSeinenIndex_load()), "PartyTalkSeinenIndexData::load"},
    {0x02039abc, V(g_talkSeinen_unload()), "PartyTalkSeinen::unload"},
    {0x020437a4, V(g_talkSeinenIndex_unload()), "PartyTalkSeinenIndexData::unload"},
    {0x02039ad4, V(g_talkSounen_load()), "PartyTalkSounen::load"},
    {0x020437bc, V(g_talkSounenIndex_load()), "PartyTalkSounenIndexData::load"},
    {0x02039b18, V(g_talkSounen_unload()), "PartyTalkSounen::unload"},
    {0x02043814, V(g_talkSounenIndex_unload()), "PartyTalkSounenIndexData::unload"},
    {0x02039a1c, V(g_talkEnding_load()), "PartyTalkEnding::load"},
    {0x0204389c, V(g_talkEndingIndex_load()), "PartyTalkEndingIndexData::load"},
    {0x02039a60, V(g_talkEnding_unload()), "PartyTalkEnding::unload"},
    {0x020438f4, V(g_talkEndingIndex_unload()), "PartyTalkEndingIndexData::unload"},
    // turns.cpp
    {0x0200e1d0, R(g_hsi_getIconIndex(a[0])), "status::HaveStatusInfo::getIconIndex"},
    // party.cpp: the game's own settings
    {0x02031494, V(g_option_setBgmVolume(a[0], a[1])), "status::OptionStatus::setBgmVolume"},
    {0x020314b8, V(g_option_setSeVolume(a[0], a[1])), "status::OptionStatus::setSeVolume"},
    {0x020314dc, V(g_option_setBattleSpeed(a[0], a[1])), "status::OptionStatus::setBattleSpeed"},
    // sound.cpp
    {dqv::NNS_SndPlayerSetVolume, V(g_snd_setVolume(a[0], a[1])), "NNS_SndPlayerSetVolume (func_020734cc)"},
};

#undef R
#undef V

}  // namespace

extern "C" u32 dq_call_game(u32 pc, u32 sp, const u32* args) {
    static const u32 kNone[4] = {0, 0, 0, 0};
    const u32* a = args ? args : kNone;
    const u32* s = reinterpret_cast<const u32*>(static_cast<uintptr_t>(sp));
    u32 addr = pc & ~1u;
    u32 r = 0;
    if (addr >= pchooks::ORIGINAL_BASE && addr < pchooks::ORIGINAL_END && pchooks::call_original(addr, a, s, &r))
        return r;
    for (const Entry& e : kGame)
        if (e.addr == addr) return e.fn(a, s);
    static u32 s_logged[32];
    static int s_count;
    for (int k = 0; k < s_count; k++)
        if (s_logged[k] == addr) return 0;
    if (s_count < 32) s_logged[s_count++] = addr;
    pc_log("dq_call_game: %08x not in the PC's table (pc/host/callgame_pc.cpp): returns 0", pc);
    return 0;
}

// The retail vtables the runtime compares objects' first word with (party.cpp,
// enhance.cpp): on the PC objects hold the native vtables (the
// vtable symbol + 8, past the offset and type words, as on the DS)
extern "C" {
extern const u8 g_vt_HaveItem[] GAME("_ZTVN6status8HaveItemE");
extern const u8 g_vt_MonsterPartyWithDraw[] GAME("_ZTVN6status20MonsterPartyWithDrawE");
}

u32 pc_vtable(u32 retail) {
    auto at = [](const u8* vt) { return static_cast<u32>(reinterpret_cast<uintptr_t>(vt + 8)); };
    switch (retail) {
        case 0x02093ed4: return at(g_vt_HaveItem);               // status::HaveItem (+8)
        case 0x0213cf7c: return at(g_vt_MonsterPartyWithDraw);   // status::MonsterPartyWithDraw (+8)
        default: break;
    }
    static u32 s_logged[16];
    static int s_count;
    for (int k = 0; k < s_count; k++)
        if (s_logged[k] == retail) return retail;
    if (s_count < 16) s_logged[s_count++] = retail;
    pc_log("pc_vtable: %08x not in the PC's table (pc/host/callgame_pc.cpp)", retail);
    return retail;
}
