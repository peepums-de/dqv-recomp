// Dragon Quest V: from DQIV-DECOMP's src/main/global/GameApplication.cpp, changed to DQV's
// (main 0x0200861C-0x02008F30): DQV takes the language from the ROM's region
// and the owner's setting, gives SoundManager its sound data and volumes,
// registers its own parts and prints no build date.
#pragma ipa file
#include "main/global/GameApplication.hpp"
#include "main/global/Global.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/global/StageLink.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/btl/BattleMapList.hpp"
#include "main/data/FileLoader.hpp"
#include "main/debug/DebugConsole.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/ArrayErrorLog.hpp"
#include "main/dss/BgText.hpp"
#include "main/dss/Fog.hpp"
#include "main/dss/UnkLanguage.hpp"
#include "main/dss/UnkMemory.hpp"
#include "main/dss/SystemText.hpp"
#include "main/dss/TextConvert.hpp"
#include "main/dss/VramManager.hpp"
#include "main/encount/Encount.hpp"
#include "main/menu/MenuSystem.hpp"
#include "main/object/GameMonsterData.hpp"
#include "main/part/BattleMenuPart.hpp"
#include "main/part/BattlePart.hpp"
#include "main/part/BookPart.hpp"
#include "main/part/CardCheckPart.hpp"
#include "main/part/CasinoPart.hpp"
#include "main/part/FieldPart.hpp"
#include "main/part/GameEndPart.hpp"
#include "main/part/GameStartPart.hpp"
#include "main/part/MenuPart.hpp"
#include "main/part/TitlePart.hpp"
#include "main/part/TownPart.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/GameStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/Status.hpp"
#include "main/text/TextAPI.hpp"
#include "main/text/TextHook.hpp"
#include "nitro/g2.hpp"
#include "nitro/g3.hpp"
#include "nitro/gx.h"
#include <nitro/os/os_owner.h>

extern "C" void func_02086df0();
struct DqvBattleTables;
extern DqvBattleTables data_020d3d40;
extern "C" void func_02030dc0(DqvBattleTables* tables);
#include "main/text/DqvTextHook.hpp"
// DQV's parts declared in their own files only (or not decompiled yet)
extern GlobalDQ4Task g_DqvSlimeRacePart;         // src/main/part/DqvSlimeRacePart.cpp
extern GlobalDQ4Task g_DqvWirelessPart;
extern GlobalDQ4Task g_DqvOpeningPart;           // src/main/part/DqvOpeningPart.cpp
extern GlobalDQ4Task g_MPExchangePart;          // src/main/part/MPExchangePart.cpp

// DQV: the music volumes SoundManager::initialize takes (by music number)
static unsigned char s_volumeTable[76] = {
    0x00, 0x00, 0x69, 0x6e, 0x50, 0x5c, 0x5a, 0x6c, 0x5a, 0x78, 0x64, 0x69, 0x7b, 0x69, 0x70, 0x67,
    0x78, 0x6e, 0x69, 0x55, 0x64, 0x73, 0x73, 0x41, 0x5f, 0x55, 0x50, 0x55, 0x55, 0x4b, 0x3c, 0x5a,
    0x00, 0x00, 0x00, 0x3c, 0x73, 0x64, 0x50, 0x55, 0x55, 0x5a, 0x5a, 0x41, 0x50, 0x4b, 0x50, 0x50,
    0x5a, 0x5a, 0x64, 0x46, 0x73, 0x41, 0x50, 0x00, 0x00, 0x00, 0x00, 0x00, 0x7f, 0x7f, 0x7f, 0x7f,
    0x7f, 0x7f, 0x7f, 0x7f, 0x7f, 0x7f, 0x7f, 0x7f, 0x7f, 0x7f, 0x7f, 0x7f,
};
// DQV: the monster number to texture/animation file table (DQIV's LinkList), given to func_02058098
static short s_linkList[310][2] = {
    { 0x00, 0x00 }, { 0x01, 0x2a }, { 0x02, 0x02 }, { 0x03, 0x03 }, { 0x04, 0x28 }, { 0x05, 0x05 },
    { 0x06, 0x06 }, { 0x07, 0x07 }, { 0x08, 0x08 }, { 0x09, 0x09 }, { 0x0a, 0x17 }, { 0x0b, 0x0b },
    { 0x0c, 0x0c }, { 0x0d, 0x21 }, { 0x0e, 0x0e }, { 0x0f, 0x0f }, { 0x10, 0x2a }, { 0x11, 0x23 },
    { 0x12, 0x12 }, { 0x13, 0x13 }, { 0x14, 0x06 }, { 0x15, 0x15 }, { 0x16, 0x08 }, { 0x17, 0x17 },
    { 0x18, 0x03 }, { 0x19, 0x19 }, { 0x1a, 0x1a }, { 0x1b, 0x71 }, { 0x1c, 0x05 }, { 0x1d, 0x0b },
    { 0x1e, 0x1e }, { 0x1f, 0x0f }, { 0x20, 0x13 }, { 0x21, 0x21 }, { 0x22, 0x02 }, { 0x23, 0x23 },
    { 0x24, 0x24 }, { 0x25, 0x25 }, { 0x26, 0x26 }, { 0x27, 0x27 }, { 0x28, 0x28 }, { 0x29, 0x07 },
    { 0x2a, 0x2a }, { 0x2b, 0x08 }, { 0x2c, 0x57 }, { 0x2d, 0xde }, { 0x2e, 0x2e }, { 0x2f, 0x23 },
    { 0x30, 0x30 }, { 0x31, 0x1a }, { 0x32, 0x98 }, { 0x33, 0x33 }, { 0x34, 0x49 }, { 0x35, 0x35 },
    { 0x36, 0x5d }, { 0x37, 0x37 }, { 0x00, 0x00 }, { 0x39, 0x12 }, { 0x3a, 0x21 }, { 0x00, 0x00 },
    { 0x3c, 0x3c }, { 0x3d, 0x3d }, { 0x3e, 0x2e }, { 0x3f, 0x25 }, { 0x40, 0x40 }, { 0x41, 0x41 },
    { 0x42, 0x59 }, { 0x43, 0x4a }, { 0x44, 0x44 }, { 0x45, 0x6d }, { 0x46, 0x0f }, { 0x47, 0x26 },
    { 0x48, 0x48 }, { 0x49, 0x49 }, { 0x4a, 0x4a }, { 0x4b, 0x09 }, { 0x4c, 0x4c }, { 0x4d, 0x24 },
    { 0x4e, 0x2e }, { 0x4f, 0x35 }, { 0x50, 0x50 }, { 0x51, 0x15 }, { 0x52, 0x98 }, { 0x53, 0x63 },
    { 0x54, 0x33 }, { 0x55, 0x0c }, { 0x56, 0x78 }, { 0x57, 0x57 }, { 0x58, 0x58 }, { 0x59, 0x59 },
    { 0x5a, 0x85 }, { 0x5b, 0x12 }, { 0x5c, 0xb7 }, { 0x5d, 0x5d }, { 0x5e, 0x5e }, { 0x5f, 0x5f },
    { 0x60, 0x60 }, { 0x61, 0x75 }, { 0x62, 0x62 }, { 0x63, 0x63 }, { 0x64, 0x3d }, { 0x65, 0x4a },
    { 0x66, 0x66 }, { 0x67, 0x1e }, { 0x68, 0x68 }, { 0x69, 0x69 }, { 0x6a, 0xde }, { 0x6b, 0x6b },
    { 0x6c, 0x6c }, { 0x6d, 0x6d }, { 0x6e, 0x44 }, { 0x6f, 0xd7 }, { 0x70, 0x70 }, { 0x71, 0x71 },
    { 0x72, 0xc1 }, { 0x73, 0x5f }, { 0x74, 0x74 }, { 0x75, 0x75 }, { 0x76, 0x8c }, { 0x77, 0x77 },
    { 0x78, 0x78 }, { 0x79, 0x5e }, { 0x7a, 0x60 }, { 0x7b, 0x4a }, { 0x7c, 0x99 }, { 0x7d, 0x69 },
    { 0x7e, 0x7e }, { 0x7f, 0x68 }, { 0x80, 0x80 }, { 0x81, 0x81 }, { 0x82, 0x41 }, { 0x83, 0x83 },
    { 0x84, 0x84 }, { 0x85, 0x85 }, { 0x86, 0x77 }, { 0x87, 0x87 }, { 0x88, 0x75 }, { 0x89, 0x70 },
    { 0x8a, 0x8a }, { 0x8b, 0x8b }, { 0x8c, 0x8c }, { 0x8d, 0x69 }, { 0x8e, 0x8e }, { 0x8f, 0x8f },
    { 0x90, 0x23 }, { 0x91, 0x6c }, { 0x92, 0x71 }, { 0x93, 0x57 }, { 0x94, 0x6b }, { 0x95, 0x95 },
    { 0x96, 0x80 }, { 0x97, 0x81 }, { 0x98, 0x98 }, { 0x99, 0x99 }, { 0x9a, 0x84 }, { 0x9b, 0x8a },
    { 0x9c, 0x87 }, { 0x9d, 0x8e }, { 0x9e, 0xb8 }, { 0x9f, 0x23 }, { 0xa0, 0xa0 }, { 0xa1, 0x62 },
    { 0xa2, 0x6b }, { 0xa3, 0xa3 }, { 0xa4, 0xa4 }, { 0xa5, 0xa5 }, { 0xa6, 0xa6 }, { 0xa7, 0x98 },
    { 0xa8, 0x78 }, { 0xa9, 0x8f }, { 0xaa, 0xb5 }, { 0xab, 0x87 }, { 0xac, 0xac }, { 0xad, 0xc4 },
    { 0xae, 0xae }, { 0xaf, 0x8e }, { 0xb0, 0x3d }, { 0xb1, 0xb1 }, { 0xb2, 0xb2 }, { 0xb3, 0x44 },
    { 0xb4, 0xb4 }, { 0xb5, 0xb5 }, { 0xb6, 0xa6 }, { 0xb7, 0xb7 }, { 0xb8, 0xb8 }, { 0xb9, 0x8f },
    { 0xba, 0x8a }, { 0xbb, 0x37 }, { 0xbc, 0xbc }, { 0xbd, 0x15 }, { 0xbe, 0xa0 }, { 0xbf, 0xa3 },
    { 0xc0, 0xc0 }, { 0xc1, 0xc1 }, { 0xc2, 0xb1 }, { 0xc3, 0xb2 }, { 0xc4, 0xc4 }, { 0xc5, 0xa4 },
    { 0xc6, 0xac }, { 0xc7, 0xce }, { 0xc8, 0x1e }, { 0xc9, 0xc9 }, { 0xca, 0xca }, { 0x00, 0x00 },
    { 0x00, 0x00 }, { 0xcd, 0xcd }, { 0xce, 0xce }, { 0xcf, 0x3c }, { 0xd0, 0xd0 }, { 0xd1, 0xc9 },
    { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0xd5, 0xca }, { 0xd6, 0xd6 }, { 0xd7, 0xd7 },
    { 0xd8, 0xcd }, { 0xd9, 0xd0 }, { 0x00, 0x00 }, { 0xdb, 0xd6 }, { 0x00, 0x00 }, { 0x00, 0x00 },
    { 0xde, 0xde }, { 0x00, 0x00 }, { 0xe0, 0x24 }, { 0xe1, 0x12 }, { 0xe2, 0xe2 }, { 0xe3, 0xe3 },
    { 0xe4, 0xe4 }, { 0xe5, 0xe5 }, { 0xe6, 0xe6 }, { 0xe7, 0xe7 }, { 0xe8, 0xe8 }, { 0xe9, 0xe8 },
    { 0xea, 0xe8 }, { 0xeb, 0x57 }, { 0xec, 0xf0 }, { 0xed, 0xf1 }, { 0xee, 0xf2 }, { 0xef, 0xf3 },
    { 0xf0, 0xf0 }, { 0xf1, 0xf1 }, { 0xf2, 0xf2 }, { 0xf3, 0xf3 }, { 0x00, 0x00 }, { 0xf5, 0xf5 },
};

GameApplication g_GameApplication;

AppBuildDate g_appBuildDate;
BattleMapList g_battleMapList;


ARM void GameApplication::vf00()
{
    initHeap(&g_appHeap, 0x20000, 0x8000, 0x280000, 0);
    dss::g_File.setup(0);
    vf04();
    bgChar_.setup("data/G2D/SYSTEM/bg.bgc", 0, 0);
    bgChar2_.setup("data/G2D/SYSTEM/bg.bgc", 0, 0);
    bgPltt_.setup("data/G2D/SYSTEM/bg.bgp", 0, 0);
    objChar_.setup("data/G2D/SYSTEM/obj.bgc", 0, 0);
    objPltt_.setup("data/G2D/SYSTEM/obj.bgp", 0, 0);
    initSystemText(bgChar_.getAddr(), bgChar2_.getAddr(), bgPltt_.getAddr(), objChar_.getAddr(), objPltt_.getAddr());
    font12_.setup("data/G2D/FONT/zen12.nftr", 0, 0);
    font12Half_.setup("data/G2D/FONT/han12.nftr", 0, 0);
    font10_.setup("data/G2D/FONT/zen10.nftr", 0, 0);
    font10Half_.setup("data/G2D/FONT/han10.nftr", 0, 0);
    initBgText();
    loadBgFont12(font12_.getAddr(), font12Half_.getAddr());
    loadBgFont10(font10_.getAddr(), font10Half_.getAddr());
    table81_.setup("DATA/G2D/BIN/81_9F.bin", 0, 0);
    tableE0_.setup("DATA/G2D/BIN/E0_EF.bin", 0, 0);
    initSjisTables((unsigned short*)table81_.getAddr(), table81_.getSize(), (unsigned short*)tableE0_.getAddr(), tableE0_.getSize());
    g_DebugConsole.setup();
    TextAPI::setNames("MESS5", "MENULIST");
    loadMenuSystemFiles();
    TextAPI::unkfunc_02054690();
    g_text_env.m_text_hook = &gTextHook;
    g_text_extractor.setHook(&data_020ef2e0);
    int region = unkfunc_dqv_020464e8();
    OSOwnerInfo info;
    OS_GetOwnerInfo(&info);
    if (region == 1) {
        status::g_Game.setLanguage(Japanese);
        TextAPI::setLanguage(Japanese);
    }
    if (region == 2) {
        switch (info.language) {
        case 1:
            status::g_Game.setLanguage(English);
            break;
        case 2:
            status::g_Game.setLanguage(French);
            break;
        case 5:
            status::g_Game.setLanguage(Spanish);
            break;
        default:
            status::g_Game.setLanguage(English);
            break;
        }
    }
    if (region == 3) {
        switch (info.language) {
        case 1:
            status::g_Game.setLanguage(English);
            break;
        case 2:
            status::g_Game.setLanguage(French);
            break;
        case 3:
            status::g_Game.setLanguage(German);
            break;
        case 4:
            status::g_Game.setLanguage(Italian);
            break;
        case 5:
            status::g_Game.setLanguage(Spanish);
            break;
        default:
            status::g_Game.setLanguage(English);
            break;
        }
    }
    void* memory = dssAlloc(&g_appHeap, 0xb0400, 0x20);
    SoundManager::initialize((void*)"data/sound/sound_data.sdat", memory, 0xb0400, 0, 0x5a, 0x5b, s_volumeTable);
    vf0c();
    vf08();
    unkfunc_02008768();
    setArrayErrorEnabled(2);
}

ARM void GameApplication::vf04()
{
    GX_SetGraphicsMode((GXDisplayMode)1, (GXBGMode)0, (GX2D3D)1);
    GX_SetBankForTex((GXVRam)3);
    GX_SetBankForTexPltt((GXVRam)0x40);
    GX_SetBankForBg((GXVRam)0x10);
    GX_SetBankForObj((GXVRam)0x20);
    GX_SetBGScrOffset(0);
    GX_SetBGCharOffset(0);
    G2_SetBG1Control(0, 0, 0xe, 0, 0);
    G2_SetBG2ControlText(0, 0, 0xf, 0);
    G2_SetBG3ControlText(0, 0, 7, 0);
    GXS_SetGraphicsMode(0);
    GX_SetBankForSubBg((GXVRam)0x80);
    GX_SetBankForSubObj((GXVRam)0x100);
    G2S_SetBG0Control(0, 0, 7, 0, 0);
    G2S_SetBG1Control(0, 0, 7, 0, 0);
    G2S_SetBG2ControlText(0, 0, 7, 0);
    G2S_SetBG3ControlText(0, 0, 7, 0);
    *(vu16*)0x04000060 = (u16)((*(vu16*)0x04000060 & ~0x3000) | 8);
    G3X_SetClearColor(0, 31, 0x7fff, 63, 1);
    initFog();
    g_VramTransfer.initTransferQueue();
    GX_DispOn();
    GXS_DispOn();
    GX_SetDispSelect(0);
}

ARM void GameApplication::vf08()
{
}

ARM void GameApplication::vf0c()
{
    data_020c1b7c = 0;
    g_GlobalDQ4.setTask(1, &g_TitlePart);
    g_GlobalDQ4.setTask(8, &g_BookPart);
    g_GlobalDQ4.setTask(7, &g_CasinoPart);
    g_GlobalDQ4.setTask(9, &g_DqvSlimeRacePart);
    g_GlobalDQ4.setTask(10, &g_DqvWirelessPart);
    g_GlobalDQ4.setTask(0, &g_MenuPart);
    g_GlobalDQ4.setTask(11, &g_DqvOpeningPart);
    g_GlobalDQ4.setTask(3, &g_GameStartPart);
    g_GlobalDQ4.setTask(4, &g_TownPart);
    g_GlobalDQ4.setTask(5, &g_BattlePart);
    g_GlobalDQ4.setTask(6, &g_FieldPart);
    g_GlobalDQ4.setTask(0x14, &g_BattleMenuPart);
    g_GlobalDQ4.setTask(0x12, &g_CardCheckPart);
    g_GlobalDQ4.setTask(0x13, &g_GameEndPart);
    g_GlobalDQ4.setTask(0x16, &g_MPExchangePart);
    GlobalDQ4::setPartChangeFunc(unkfunc_dqv_02008e54);
    GlobalDQ4::setFrameFunc(unkfunc_020087b4);
    GlobalDQ4::setTaskEndFunc(unkfunc_020087cc);
    setPartFrameCallback(unkfunc_020087e0);
    g_GlobalDQ4.unk_78 = 0;
}

ARM void GameApplication::unkfunc_02008768()
{
    func_02058098(s_linkList);
    g_battleMapList.load("data/btlmap/_list.txt");
    changeDisplayPlugin(&dss::g_DISPLAYPLUGIN_SINGLE3D);
    func_02030dc0(&data_020d3d40);
    unkfunc_dqv_0203e4b4(1);
    const char* name = "BAG";
    switch (status::g_Game.language) {
    case Japanese:
        name = "\xe3\x81\xb5\xe3\x81\x8f\xe3\x82\x8d";    // fukuro
        break;
    case English:
        name = "Bag";
        break;
    case French:
        name = "Sac";
        break;
    case German:
        name = "Beutel";
        break;
    case Italian:
        name = "Borsa";
        break;
    case Spanish:
        name = "Bolsa";
        break;
    }
    status::g_Party.getHaveItemSack()->setName(name);
    data_0209d6cc.initialize();
    status::Status::initialize_character();
    StageLink::initialize();
    encount::Encount::getSingleton()->enable_ = 1;
    func_02086df0();
}

ARM void GameApplication::vf14()
{
}

ARM void GameApplication::unkfunc_dqv_02008e54()
{
    data_0209d6cc.initialize();
    status::Status::initialize_character();
}

ARM void GameApplication::unkfunc_020087b4()
{
    status::g_Game.addPlayTime(1);
}

ARM void GameApplication::unkfunc_020087cc()
{
    data_0209d6cc.partChangeFlag_ = 0;
}

ARM void GameApplication::unkfunc_020087e0()
{
    SoundManager::update();
}

ARM int GameApplication::vf10()
{
    return 0x12;
}

ARM GameApplication::~GameApplication()
{
}

ARM void DssApplication::vf14()
{
}

ARM int DssApplication::vf10()
{
    return 0;
}

ARM void DssApplication::vf0c()
{
}

ARM void DssApplication::vf08()
{
}

ARM void DssApplication::vf04()
{
}

ARM void DssApplication::vf00()
{
}
