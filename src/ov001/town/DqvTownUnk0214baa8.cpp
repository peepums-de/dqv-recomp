// Dragon Quest V: ov001 0x0214AD4C-0x0214D290 (DqvSugorokuCommand.cpp holds the 8 bytes before it).
// Put it back as src/ov001/town/DqvTownUnk0214baa8.cpp (python tools/configure.py eur).
// The panels, die and arrows are a file of their own (scratch/DqvSugorokuParts_wip.cpp,
// 0x0214D290-0x0214DA98, parked). All 27 functions match. Left:
//  - Data (not tried since the split): .data 0x021522BC-0x02152434 (the base vtable
//    first, three 0L temporaries, the four timer part tables, the colon, yado/yorozu);
//    .bss guard 0x0216BDC0, record 0x0216BDC4, s_board 0x0216BDD0 (0x1B20); .rodata
//    0x0214EE30 (the values template of drawTimer).
// Dragon Quest V: not in DQIV. The sugoroku (T 'n' T board) in town (ov001,
// include/ov000/town/DqvTownUnk0214baa8.hpp): a singleton the town's part 2
// runs. On a board map it loads the board's data, builds the squares from
// SugorokuStageData, draws the panels, the arrows to the squares ahead, the
// die and the timer, and runs the board's commands (ov028) itself. Its
// commands' base vtable (DqvSugorokuCommand) is emitted here.
#pragma ipa file
#include "ov000/town/DqvTownUnk0214baa8.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/TownSystem.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/Random.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvSugoroku.hpp"
#include "main/menu/MenuAPI.hpp"
#include "main/menu/MenuBase.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/StageStatus.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/UnkMemory.hpp"
#include "main/menu/MaterielMenuOverlay.hpp"
#include "main/menu/MenuPartsDraw.hpp"

// data_020dc07c's squares_: the board's drawing reaches them by their own address too
extern DqvSugorokuSquare data_020dc090[];

// the timer's frame, then its digits (h:mm and the hundredths, by three, two
// or one digit of minutes)

// names the parked functions' asm uses
extern "C" char _ZN6status14g_BattleResultE[];
extern "C" char _ZN6status6g_ShopE[];
extern "C" void _Z12setupOrtho2Dv();
extern "C" void _Z23loadMaterielMenuOverlayi();
extern "C" void _ZN10MenuSprite4drawEv();
extern "C" void _ZN10MenuSprite8isLoadedEv();
extern "C" void _ZN10TownSystem12getSingletonEv();
extern "C" void _ZN12SugorokuData4loadEv();
extern "C" void _ZN12SugorokuData5s_argE();
extern "C" void _ZN12SugorokuData6s_fileE();
extern "C" void _ZN12SugorokuData7s_tableE();
extern "C" void _ZN12SugorokuData8s_bufferE();
extern "C" void _ZN14LevelDataTable3getEiPvPKci();
extern "C" void _ZN15DqvSugorokuDice10drawNumberEi();
extern "C" void _ZN15DqvSugorokuDice4loadEv();
extern "C" void _ZN15DqvSugorokuDice7executeEv();
extern "C" void _ZN16DqvSugorokuArrow12setDirectionEt();
extern "C" void _ZN16DqvSugorokuArrow4drawERKN3dss12Fix32Vector3E();
extern "C" void _ZN16SugorokuDropData4loadEv();
extern "C" void _ZN16SugorokuDropData5s_argE();
extern "C" void _ZN16SugorokuDropData6s_fileE();
extern "C" void _ZN16SugorokuDropData6unloadEv();
extern "C" void _ZN16SugorokuDropData7s_tableE();
extern "C" void _ZN16SugorokuDropData8s_bufferE();
extern "C" void _ZN17DqvSugorokuPanels9drawPanelEiRKN3dss12Fix32Vector3E();
extern "C" void _ZN17SugorokuPanelData4loadEv();
extern "C" void _ZN17TownPlayerManager12getSingletonEv();
extern "C" void _ZN18SugorokuChanceData4loadEv();
extern "C" void _ZN18SugorokuChangeData4loadEv();
extern "C" void _ZN19SugorokuSpecialData4loadEv();
extern "C" void _ZN3dss12Fix32Vector3C1Ev();
extern "C" void _ZN3dss12Fix32Vector3aSERKS0_();
extern "C" void _ZN3dss5Fix32C1ERKS0_();
extern "C" void _ZN3dss5Fix32aSEi();
extern "C" void _ZN3dss5clampIiEET_S1_S1_S1_();
extern "C" void _ZN9CharaData18getShopIndexRecordEii();
extern "C" void _ZN18DqvTownUnk0214baa89drawTimerEv();
extern "C" void _ZN18DqvTownUnk0214baa89showTimerEi();
extern "C" void _ZN18DqvTownUnk0214baa816registerCommandsEv();

static MenuPartsEntry s_timerFrame[] = {
    { 1, 0, -0x1000, 0, 0, 0, 0x58, 0x20 },
    { 0xff },
};
static MenuPartsEntry s_timerDigits1[] = {
    { 0xf, 6, -0x1000, 2, 0x22, 8, 8, 0xc },
    { 0xd, 6, -0x1000, 3, 0x2a, 8, 8, 0xc },
    { 0xf, 6, -0x1000, 4, 0x36, 8, 8, 0xc },
    { 0xf, 6, -0x1000, 5, 0x40, 8, 8, 0xc },
    { 0xff },
};
static MenuPartsEntry s_timerDigits2[] = {
    { 0xf, 6, -0x1000, 1, 0x18, 8, 8, 0xc },
    { 0xf, 6, -0x1000, 2, 0x22, 8, 8, 0xc },
    { 0xd, 6, -0x1000, 3, 0x2a, 8, 8, 0xc },
    { 0xf, 6, -0x1000, 4, 0x36, 8, 8, 0xc },
    { 0xf, 6, -0x1000, 5, 0x40, 8, 8, 0xc },
    { 0xff },
};
static MenuPartsEntry s_timerDigits3[] = {
    { 0xf, 6, -0x1000, 0, 0xe, 8, 8, 0xc },
    { 0xf, 6, -0x1000, 1, 0x18, 8, 8, 0xc },
    { 0xf, 6, -0x1000, 2, 0x22, 8, 8, 0xc },
    { 0xd, 6, -0x1000, 3, 0x2a, 8, 8, 0xc },
    { 0xf, 6, -0x1000, 4, 0x36, 8, 8, 0xc },
    { 0xf, 6, -0x1000, 5, 0x40, 8, 8, 0xc },
    { 0xff },
};

THUMB DqvTownUnk0214baa8::DqvTownUnk0214baa8()
    : flags_(0)
{
}

THUMB void DqvTownUnk0214baa8::initialize()
{
    unk_1460 = 0;
    for (int i = 0; i < 160; i++) {
        commands_[i] = NULL;
    }
    flags_ = 0;
    if (isBoardMap() == 1) {
        flags_ |= 1;
        setup();
    }
    nextCommand_ = 0;
    command_ = -1;
    if (data_020dc07c.isStarted() == 1) {
        if ((data_020dc07c.unk_0c == 4 || data_020dc07c.unk_0c == 7) && status::g_BattleResult.playerDemolition_ == 1) {
            status::g_Party.getPlayerStatus(0)->haveStatusInfo_.setHp(1);
            data_020de2fc.unk_7c = 5;
            g_cmnPartyInfo.unkfunc_dqv_020154fc(0, 0, 0);
        } else {
            loadBoard();
        }
        data_0209d6cc.arenaFlag_ = 0;
    }
    data_020de2fc.unk_60 = 0;
    data_020dc07c.unk_0c = 0;
    die_ = 0;
    unk_1738 = 0;
}

THUMB void DqvTownUnk0214baa8::terminate()
{
    if (flags_ & 1) {
        panels_.cleanup();
        for (int i = 0; i < 2; i++) {
            arrow_[i].cleanup();
        }
    }
    if (flags_ & 2) {
        unloadBoard();
        if (data_020dc07c.isStarted() == 0) {
            int& left = data_020dc07c.unk_22fc;
            if (left != 0) {
                switch (left) {
                case 1:
                    left = 0;
                    break;
                case 6:
                    g_cmnPartyInfo.unkfunc_dqv_020154fc(0, 0, 0);
                    data_020d4478.setFallFlag(1);
                    break;
                default:
                    g_cmnPartyInfo.unk_dqv_9c = 1;
                    g_cmnPartyInfo.unkfunc_dqv_020154fc(0, 0, 0);
                    break;
                }
            }
        }
    } else {
        data_020de2fc.unk_7c = 0;
    }
    if (data_020dc07c.isStarted() == 1) {
        if (data_0209d6cc.isNextPart(5)) {
            data_0209d6cc.setArenaReturn(data_020dc07c.getSavedBoard(), *data_020dc07c.getSavedPos(), data_020dc07c.getSavedDir());
            data_0209d6cc.arenaFlag_ = 1;
        }
        if (data_020dc07c.unk_0c != 7) {
            g_cmnPartyInfo.unk_dqv_9c = 1;
        }
    }
    if (unkfunc_dqv_0214c5a4() == 1 && data_0209d6cc.isNextPart(5)) {
        data_0209d6cc.setArenaReturn(data_020dc07c.getSavedBoard(), *data_020dc07c.getSavedPos(), data_020dc07c.getSavedDir());
        data_0209d6cc.arenaFlag_ = 1;
        data_020dc07c.unk_0c = 7;
    }
}

THUMB void DqvTownUnk0214baa8::execute()
{
    if (unk_1464 == 1) {
        loadMaterielMenuOverlay(10);
        unk_1464 = 0;
    }
    if (nextCommand_ != 0) {
        command_ = nextCommand_;
        nextCommand_ = 0;
        commands_[command_]->initialize();
    }
    commands_[command_]->execute();
    nextCommand_ = commands_[command_]->isEnd();
    if (nextCommand_ != 0) {
        commands_[command_]->terminate();
        if (nextCommand_ == -1) {
            command_ = -1;
            if (data_020de2fc.unk_7c == 1) {
                SoundManager::townPlay(unkfunc_dqv_ov001_0213cdd0());
                int kind = 0;
                switch (data_020d4718.unk_04) {
                case 2:
                    kind = 1;
                    break;
                case 3:
                    kind = 2;
                    break;
                }
                data_020d445c = kind;
                g_Stage.unk_dqv_a4 = g_charaData.getShopIndexRecord(data_0209d6cc.mapType_, kind);
            }
        }
    }
}

THUMB void DqvTownUnk0214baa8::draw()
{
    dice_.execute();
    if (die_ != 0) {
        dice_.drawNumber(die_);
    } else if (isDieShown() == 1) {
        int number = data_020de3bc.unk_05;
        number = dss::clamp<int>(1, number, 6);
        dice_.drawNumber(number);
    }
    if (picture_.isLoaded()) {
        setupOrtho2D();
        picture_.draw();
    }
    if (flags_ & 8) {
        arrow_[0].setDirection(arrowDir_[0]);
        arrow_[0].draw(arrowPos_[0]);
    }
    if (flags_ & 0x10) {
        arrow_[1].setDirection(arrowDir_[1]);
        arrow_[1].draw(arrowPos_[1]);
    }
    if (flags_ & 0x20) {
        drawTimer();
    }
    if (isBoard() == 1) {
        int count = data_020de0fc.squareCount_;
        for (int i = 0; i < count; i++) {
            panels_.drawPanel(data_020dc07c.squares_[i].panel_, data_020dc090[i].pos_);
        }
    }
}

THUMB DqvTownUnk0214baa8* unkfunc_dqv_0214baa8()
{
    static DqvTownUnk0214baa8 s_board;
    return &s_board;
}

THUMB void DqvTownUnk0214baa8::setMessages()
{
    messages_[0].message_ = 0x755a;
    messages_[0].line_ = 0;
    messages_[0].unk_06 = 0;
    messages_[1].message_ = 0x755a + 1;
    messages_[1].line_ = 0;
    messages_[1].unk_06 = 0;
    messages_[2].message_ = 0x755a + 2;
    messages_[2].line_ = 1;
    messages_[2].unk_06 = 0;
    messages_[3].message_ = 0x755a + 3;
    messages_[3].line_ = 1;
    messages_[3].unk_06 = 0;
}

// the board: its panels and arrows, then its squares from SugorokuStageData and
// the camera's box around them
THUMB void DqvTownUnk0214baa8::setup()
{
    setBoardNo();
    setMessages();
    data_020dc07c.reset();
    dss::Vector3<dss::Fix16> v0(-0.9f, 0.0f, 0.9f);
    dss::Vector3<dss::Fix16> v1(0.9f, 0.0f, 0.9f);
    dss::Vector3<dss::Fix16> v2(0.9f, 0.0f, -0.9f);
    dss::Vector3<dss::Fix16> v3(-0.9f, 0.0f, -0.9f);
    PolygonVertex vertex(v0, v1, v2, v3);
    panels_.load(vertex);
    v0 = v0 / 2;
    v1 = v1 / 2;
    v2 = v2 / 2;
    v3 = v3 / 2;
    vertex.v[0] = v0;
    vertex.v[1] = v1;
    vertex.v[2] = v2;
    vertex.v[3] = v3;
    for (int i = 0; i < 2; i++) {
        arrow_[i].load(vertex);
    }
    SugorokuStageData::load();
    int index = 0;
    int mapNo = data_0209d6cc.mapNo_;
    int count = SugorokuStageData::s_table.count_;
    dss::Fix32Vector3 pos;
    dss::Fix32Vector3 min;
    dss::Fix32Vector3 max;
    int prevMap = 0;
    int first = 0;
    for (int i = 0; i < count; i++) {
        if (prevMap != ((DqvSugorokuStageRecord*)SugorokuStageData::s_table.get(i, SugorokuStageData::s_buffer, SugorokuStageData::s_file, SugorokuStageData::s_arg))->mapNo_) {
            first = ((DqvSugorokuStageRecord*)SugorokuStageData::s_table.get(i, SugorokuStageData::s_buffer, SugorokuStageData::s_file, SugorokuStageData::s_arg))->first_;
        }
        prevMap = ((DqvSugorokuStageRecord*)SugorokuStageData::s_table.get(i, SugorokuStageData::s_buffer, SugorokuStageData::s_file, SugorokuStageData::s_arg))->mapNo_;
        unsigned short panel;
        int back;
        unsigned short uid;
        unsigned short exitMap;
        unsigned short exitSquare;
        unsigned short kind;
        int next1;
        int next2;
        if (mapNo != ((DqvSugorokuStageRecord*)SugorokuStageData::s_table.get(i, SugorokuStageData::s_buffer, SugorokuStageData::s_file, SugorokuStageData::s_arg))->mapNo_) {
            continue;
        }
        uid = ((DqvSugorokuStageRecord*)SugorokuStageData::s_table.get(i, SugorokuStageData::s_buffer, SugorokuStageData::s_file, SugorokuStageData::s_arg))->uid_;
        panel = (unsigned short)(((DqvSugorokuStageRecord*)SugorokuStageData::s_table.get(i, SugorokuStageData::s_buffer, SugorokuStageData::s_file, SugorokuStageData::s_arg))->panel_ - 1);
        exitMap = ((DqvSugorokuStageRecord*)SugorokuStageData::s_table.get(i, SugorokuStageData::s_buffer, SugorokuStageData::s_file, SugorokuStageData::s_arg))->exitMap_;
        exitSquare = ((DqvSugorokuStageRecord*)SugorokuStageData::s_table.get(i, SugorokuStageData::s_buffer, SugorokuStageData::s_file, SugorokuStageData::s_arg))->exitSquare_;
        kind = ((DqvSugorokuStageRecord*)SugorokuStageData::s_table.get(i, SugorokuStageData::s_buffer, SugorokuStageData::s_file, SugorokuStageData::s_arg))->kind_;
        int poly = TownStageManager::getSingleton()->stage_.m_fld.CollGetPolyNoByMapUid(uid, 0);
        TownStageManager::getSingleton()->stage_.collGetPolygonPos(poly, &pos);
        if (index == 0) {
            min = pos;
            max = pos;
        } else {
            if (min.vx > pos.vx) {
                min.vx = pos.vx;
            } else if (max.vx < pos.vx) {
                max.vx = pos.vx;
            }
            if (min.vz > pos.vz) {
                min.vz = pos.vz;
            } else if (max.vz < pos.vz) {
                max.vz = pos.vz;
            }
        }
        data_020dc07c.addSquare(uid, panel, exitMap, exitSquare, kind, &pos);
        int next = ((DqvSugorokuStageRecord*)SugorokuStageData::s_table.get(i, SugorokuStageData::s_buffer, SugorokuStageData::s_file, SugorokuStageData::s_arg))->next_[0];
        next1 = ((DqvSugorokuStageRecord*)SugorokuStageData::s_table.get(i, SugorokuStageData::s_buffer, SugorokuStageData::s_file, SugorokuStageData::s_arg))->next_[1];
        next2 = ((DqvSugorokuStageRecord*)SugorokuStageData::s_table.get(i, SugorokuStageData::s_buffer, SugorokuStageData::s_file, SugorokuStageData::s_arg))->next_[2];
        back = ((DqvSugorokuStageRecord*)SugorokuStageData::s_table.get(i, SugorokuStageData::s_buffer, SugorokuStageData::s_file, SugorokuStageData::s_arg))->back_;
        if (next == 0) {
            data_020dc07c.linkNext(index, 0, index + 1);
        }
        if (next != 0 && next != 999 && next != 998) {
            data_020dc07c.linkNext(index, 0, next - first);
        }
        int k = 0;
        DqvSugorokuSquare* loop = &data_020dc090[index];
        if (next == 999) {
            for (; k < 5; k++) {
                loop->prev_[0] = loop->prev_[1];
                loop = loop->prev_[1];
            }
        }
        if (next1 != 0) {
            data_020dc07c.linkNext(index, 1, next1 - first);
        }
        if (next2 != 0) {
            data_020dc07c.linkNext(index, 2, next2 - first);
        }
        if (back != 0) {
            data_020dc07c.linkBack(index, back - first);
        }
        index++;
    }
    min.vz.value += 0x4000;
    TownCamera::getSingleton()->setFollowBox(min, max);
    SugorokuStageData::unload();
}

THUMB int DqvTownUnk0214baa8::isBoardMap()
{
    switch (data_0209d6cc.mapNo_) {
    case 0x97:
    case 0x20a:
    case 0x20b:
    case 0x21d:
    case 0x222:
    case 0x223:
    case 0x224:
    case 0x225:
    case 0x226:
    case 0x227:
    case 0x228:
    case 0x22a:
    case 0x22b:
    case 0x22c:
    case 0x22d:
    case 0x22e:
    case 0x22f:
    case 0x230:
    case 0x231:
    case 0x232:
        return 1;
    }
    return 0;
}

THUMB void DqvTownUnk0214baa8::loadBoard()
{
    if (data_020dc07c.unk_0c != 7) {
        TownSystem::getSingleton()->part1_.start_.active_ = 0;
    }
    status::g_BattleResult.playerDemolition_ = 0;
    dice_.load();
    loadMaterielMenuOverlay(10);
    flags_ |= 2;
    dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
    SugorokuDropData::load();
    for (int i = 0; i < (int)SugorokuDropData::s_table.count_; i++) {
        int mapNo = ((DqvSugorokuDropRecord*)SugorokuDropData::s_table.get(i, SugorokuDropData::s_buffer, SugorokuDropData::s_file, SugorokuDropData::s_arg))->mapNo_;
        if (mapNo == data_0209d6cc.mapNo_) {
            dss::Fix32Vector3 drop;
            drop.vx = ((DqvSugorokuDropRecord*)SugorokuDropData::s_table.get(i, SugorokuDropData::s_buffer, SugorokuDropData::s_file, SugorokuDropData::s_arg))->x_;
            drop.vy = ((DqvSugorokuDropRecord*)SugorokuDropData::s_table.get(i, SugorokuDropData::s_buffer, SugorokuDropData::s_file, SugorokuDropData::s_arg))->y_;
            drop.vz = ((DqvSugorokuDropRecord*)SugorokuDropData::s_table.get(i, SugorokuDropData::s_buffer, SugorokuDropData::s_file, SugorokuDropData::s_arg))->z_;
            data_020de36c = drop;
            data_020dc07c.unk_22ec = ((DqvSugorokuDropRecord*)SugorokuDropData::s_table.get(i, SugorokuDropData::s_buffer, SugorokuDropData::s_file, SugorokuDropData::s_arg))->square_;
        }
    }
    SugorokuDropData::unload();
    SugorokuChanceData::load();
    SugorokuChangeData::load();
    SugorokuSpecialData::load();
    SugorokuData::load();
    SugorokuPanelData::load();
    registerCommands();
    command_ = 0;
    data_020dc07c.unk_22dc = 0;
    switch (data_020dc07c.unk_0c) {
    case 4:
        nextCommand_ = 9;
        break;
    case 10:
        nextCommand_ = 9;
        flags_ |= 0x100;
        break;
    case 2:
    case 3:
    case 5:
        nextCommand_ = 9;
        break;
    case 8:
        data_020dc07c.unk_22dc = 1;
        nextCommand_ = 9;
        break;
    case 1:
        data_020de37c.unk_0c = 0;
        nextCommand_ = 0x11;
        break;
    case 7:
        unk_1460 = 1;
        nextCommand_ = 0x16;
        showTimer(1);
        return;
    case 6:
        unk_1460 = 1;
        nextCommand_ = 0x17;
        break;
    default:
        data_020de37c.unk_0c = 0;
        nextCommand_ = 1;
        break;
    }
    int records = SugorokuData::s_table.count_;
    for (int i = 0; i < records; i++) {
        if (((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(i, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->last_ == unk_1450) {
            square_ = i;
        }
    }
    if (data_020dc07c.unk_0c <= 1) {
        data_020de3bc.points_ = ((DqvSugorokuSquareRecord*)SugorokuData::s_table.get(square_, SugorokuData::s_buffer, SugorokuData::s_file, SugorokuData::s_arg))->unk_09;
    }
    data_020d445c = 3;
    g_Stage.unk_dqv_a4 = g_charaData.getShopIndexRecord(unk_1450, 3);
}

THUMB int DqvTownUnk0214baa8::unkfunc_dqv_0214c584()
{
    if (command_ != -1 && unk_1460 != 1) {
        return 1;
    }
    return 0;
}

THUMB int DqvTownUnk0214baa8::unkfunc_dqv_0214c5a4()
{
    if (unk_1460 == 1) {
        return 1;
    }
    return 0;
}

THUMB void DqvTownUnk0214baa8::setCommand(int id, DqvSugorokuCommand* command)
{
    commands_[id] = command;
}

THUMB void DqvTownUnk0214baa8::loadPicture(int type)
{
    char path[128];
    switch (type) {
    case 0:
        dss::sprintf_s(path, sizeof(path), "data/SUGOROKU/yado.tex");
        break;
    case 1:
        dss::sprintf_s(path, sizeof(path), "data/SUGOROKU/yorozu.tex");
        break;
    }
    picture_.loadFile(path, 0);
    picture_.setMainScreen();
    picture_.setAlpha(0x1f);
    picture_.setPolygonID(0x3f);
    picture_.setDepth(0x80);
    picture_.sprite_.color0Opaque_ = 1;
    picture_.setPosition(0, 0);
}

THUMB void DqvTownUnk0214baa8::unloadPicture()
{
    if (picture_.isLoaded()) {
        picture_.unload();
    }
}

THUMB void DqvTownUnk0214baa8::unloadBoard()
{
    SugorokuChanceData::unload();
    SugorokuChangeData::unload();
    SugorokuSpecialData::unload();
    SugorokuData::unload();
    SugorokuPanelData::unload();
    int kind = 0;
    switch (data_020d4718.unk_04) {
    case 2:
        kind = 1;
        break;
    case 3:
        kind = 2;
        break;
    }
    data_020d445c = kind;
    g_Stage.unk_dqv_a4 = g_charaData.getShopIndexRecord(data_0209d6cc.mapType_, kind);
    data_020d4678.unk_7c = 0;
    unloadPicture();
    dice_.cleanup();
}

THUMB void DqvTownUnk0214baa8::showArrow(int arrow, int on)
{
    if (arrow == 0) {
        if (on == 1) {
            flags_ |= 8;
        } else {
            flags_ &= ~8;
        }
    } else {
        if (on == 1) {
            flags_ |= 0x10;
        } else {
            flags_ &= ~0x10;
        }
    }
}

THUMB void DqvTownUnk0214baa8::showDie(int on)
{
    if (on == 1) {
        flags_ |= 4;
    } else {
        flags_ &= ~4;
    }
}

// the board's time: minutes (one to three digits), then the hundredths
THUMB void DqvTownUnk0214baa8::drawTimer()
{
    setMenuDrawOffset(0, 0xc0);
    int frames = data_020de37c.unk_20;
    if (frames < 0) {
        frames = 0;
    }
    int time = frames % 216000;
    int seconds = time % 3600;
    int minutes = seconds / 60 + time / 3600 * 60;
    int hundredths = seconds % 60 * 100 / 60;
    int values[6] = { 0, 0, 0, (int)"\xff\xfe\xa8$\0", 0, 0 };
    int hundreds = minutes / 100;
    values[0] = hundreds;
    int tens = minutes / 10;
    values[1] = tens;
    values[2] = minutes % 10;
    values[4] = hundredths / 10;
    values[5] = hundredths % 10;
    drawMenuPartsPlain(s_timerFrame, NULL);
    if (hundreds != 0) {
        drawMenuPartsColored(s_timerDigits3, values, 1);
    } else if (tens != 0) {
        drawMenuPartsColored(s_timerDigits2, values, 1);
    } else {
        drawMenuPartsColored(s_timerDigits1, values, 1);
    }
    MenuAPI::setMenuEnable(1);
}

THUMB void DqvTownUnk0214baa8::showTimer(int on)
{
    if (on == 1) {
        MenuAPI::changeMenuModeNormal();
        flags_ |= 0x20;
    } else {
        flags_ &= ~0x20;
    }
}

THUMB void DqvTownUnk0214baa8::setBoardNo()
{
    switch (data_0209d6cc.mapNo_) {
    case 0x97:
        unk_1450 = 1;
        break;
    case 0x20a:
    case 0x20b:
        unk_1450 = 2;
        break;
    case 0x21d:
        unk_1450 = 3;
        break;
    case 0x222:
    case 0x223:
        unk_1450 = 4;
        break;
    case 0x224:
    case 0x225:
    case 0x226:
    case 0x227:
    case 0x228:
        unk_1450 = 5;
        break;
    case 0x22a:
        unk_1450 = 6;
        break;
    case 0x22b:
        unk_1450 = 7;
        break;
    case 0x22c:
        unk_1450 = 8;
        break;
    case 0x22d:
        unk_1450 = 9;
        break;
    case 0x22e:
        unk_1450 = 10;
        break;
    case 0x22f:
        unk_1450 = 11;
        break;
    case 0x230:
        unk_1450 = 12;
        break;
    case 0x231:
        unk_1450 = 13;
        break;
    case 0x232:
        unk_1450 = 14;
        break;
    }
}

// the message naming a board map
THUMB int DqvTownUnk0214baa8::getBoardMessage(int map)
{
    int message = 0;
    switch (map) {
    case 0x22a:
        message = 0x7919;
        break;
    case 0x22b:
        message = 0x792f;
        break;
    case 0x22c:
        message = 0x7945;
        break;
    case 0x22d:
        message = 0x797d;
        break;
    case 0x22e:
        message = 0x79c3;
        break;
    case 0x22f:
        message = 0x7a09;
        break;
    case 0x230:
        message = 0x7aa9;
        break;
    case 0x231:
        message = 0x7b0a;
        break;
    case 0x232:
        message = 0x7b6b;
        break;
    }
    return message;
}

// the board map to enter from the town (one of three by chance), or back to the town
THUMB void DqvTownUnk0214baa8::getBoardExit(int* map, int* message)
{
    int& fromTown = data_020dc07c.unk_230c;
    if (fromTown == 1) {
        *map = data_020de37c.unk_04;
        *message = data_020de37c.unk_08;
        fromTown = 0;
        data_020dc07c.unk_0c = 8;
        return;
    }
    data_020de37c.unk_04 = data_0209d6cc.mapNo_;
    data_020de37c.unk_08 = data_020de27c.unk_7c->id_;
    data_020dc07c.unk_0c = 3;
    fromTown = 1;
    int r = dssrand::rand(3);
    int board;
    switch (data_0209d6cc.mapNo_) {
    case 0x21d:
        board = 0x22a + r;
        break;
    case 0x222:
    case 0x223:
        board = 0x22d + r;
        break;
    case 0x224:
    case 0x225:
    case 0x226:
    case 0x227:
    case 0x228:
        board = 0x230 + r;
        break;
    }
    *map = board;
    *message = getBoardMessage(board);
}

THUMB void DqvTownUnk0214baa8::registerCommands()
{
    setCommand(0x1, &cmd_02189c8c_);
    setCommand(0x3, &cmd_02189f74_);
    setCommand(0x4, &cmd_0218a08c_);
    setCommand(0x5, &cmd_0218a114_);
    setCommand(0x8, &cmd_0218aa64_);
    setCommand(0x6, &cmd_0218a948_);
    setCommand(0x7, &cmd_0218aa14_);
    setCommand(0x9, &cmd_02189da8_);
    setCommand(0xa, &cmd_0218aaa0_);
    setCommand(0xd, &cmd_0218ae6c_);
    setCommand(0xe, &cmd_0218ae9c_);
    setCommand(0xf, &cmd_0218aef4_);
    setCommand(0x10, &cmd_0218b044_);
    setCommand(0xc, &cmd_0218af48_);
    setCommand(0xb, &cmd_0218af80_);
    setCommand(0x11, &cmd_02189bb0_);
    setCommand(0x12, &cmd_0218afac_);
    setCommand(0x18, &cmd_0218b1d0_);
    setCommand(0x16, &cmd_0218b104_);
    setCommand(0x15, &cmd_0218b16c_);
    setCommand(0x19, &cmd_0218b248_);
    setCommand(0x17, &cmd_0218b458_);
    setCommand(0x1a, &cmd_0218b464_);
    setCommand(0x1c, &cmd_0218a90c_);
    setCommand(0x1d, &cmd_02188d88_);
    setCommand(0x1e, &cmd_02188d80_);
    setCommand(0x1f, &cmd_02186fe0_);
    setCommand(0x20, &cmd_02186ff0_);
    setCommand(0x21, &cmd_02187000_);
    setCommand(0x22, &cmd_02187010_);
    setCommand(0x23, &cmd_02187020_);
    setCommand(0x24, &cmd_02187030_);
    setCommand(0x25, &cmd_02187040_);
    setCommand(0x26, &cmd_02187050_);
    setCommand(0x27, &cmd_02187064_);
    setCommand(0x28, &cmd_02187078_);
    setCommand(0x29, &cmd_02187098_);
    setCommand(0x2a, &cmd_021870b8_);
    setCommand(0x2b, &cmd_021870d8_);
    setCommand(0x2c, &cmd_021870f8_);
    setCommand(0x2d, &cmd_02187118_);
    setCommand(0x2e, &cmd_02187138_);
    setCommand(0x2f, &cmd_02187158_);
    setCommand(0x30, &cmd_0218717c_);
    setCommand(0x31, &cmd_021871a0_);
    setCommand(0x32, &cmd_021871b0_);
    setCommand(0x33, &cmd_021871c0_);
    setCommand(0x34, &cmd_021871d0_);
    setCommand(0x35, &cmd_021871e0_);
    setCommand(0x36, &cmd_021871f8_);
    setCommand(0x37, &cmd_02187210_);
    setCommand(0x38, &cmd_02187228_);
    setCommand(0x39, &cmd_02187240_);
    setCommand(0x3a, &cmd_02187258_);
    setCommand(0x3b, &cmd_02187270_);
    setCommand(0x3c, &cmd_02187288_);
    setCommand(0x3d, &cmd_021872a0_);
    setCommand(0x3e, &cmd_021872b8_);
    setCommand(0x3f, &cmd_021872d0_);
    setCommand(0x40, &cmd_021872e8_);
    setCommand(0x41, &cmd_02187300_);
    setCommand(0x42, &cmd_02187318_);
    setCommand(0x43, &cmd_02187330_);
    setCommand(0x44, &cmd_02187348_);
    setCommand(0x45, &cmd_02187360_);
    setCommand(0x46, &cmd_02187370_);
    setCommand(0x47, &cmd_02187380_);
    setCommand(0x48, &cmd_021873fc_);
    setCommand(0x49, &cmd_02187498_);
    setCommand(0x4a, &cmd_02187850_);
    setCommand(0x4b, &cmd_021878a0_);
    setCommand(0x4c, &cmd_021878ac_);
    setCommand(0x4d, &cmd_021878c4_);
    setCommand(0x4e, &cmd_021878cc_);
    setCommand(0x4f, &cmd_021879a0_);
    setCommand(0x50, &cmd_02187a74_);
    setCommand(0x51, &cmd_02187b48_);
    setCommand(0x52, &cmd_02187b50_);
    setCommand(0x53, &cmd_02187b58_);
    setCommand(0x54, &cmd_02187cb0_);
    setCommand(0x55, &cmd_02187e08_);
    setCommand(0x56, &cmd_02187f60_);
    setCommand(0x57, &cmd_02187ff0_);
    setCommand(0x58, &cmd_02188080_);
    setCommand(0x59, &cmd_02188110_);
    setCommand(0x5a, &cmd_021881a0_);
    setCommand(0x5b, &cmd_021881a8_);
    setCommand(0x5c, &cmd_02188254_);
    setCommand(0x5d, &cmd_021882c4_);
    setCommand(0x5e, &cmd_021882e4_);
    setCommand(0x61, &cmd_02188d8c_);
    setCommand(0x62, &cmd_02188da0_);
    setCommand(0x63, &cmd_02188db4_);
    setCommand(0x64, &cmd_02188dc8_);
    setCommand(0x65, &cmd_02188ddc_);
    setCommand(0x66, &cmd_02188df0_);
    setCommand(0x67, &cmd_02188e04_);
    setCommand(0x68, &cmd_02188e18_);
    setCommand(0x69, &cmd_02188e2c_);
    setCommand(0x6a, &cmd_02188e40_);
    setCommand(0x6b, &cmd_02188e54_);
    setCommand(0x6c, &cmd_02188e68_);
    setCommand(0x6d, &cmd_02188e7c_);
    setCommand(0x6e, &cmd_02188e90_);
    setCommand(0x6f, &cmd_02188ea4_);
    setCommand(0x70, &cmd_02188eb0_);
    setCommand(0x71, &cmd_02188ee0_);
    setCommand(0x72, &cmd_02188f10_);
    setCommand(0x74, &cmd_02188f70_);
    setCommand(0x75, &cmd_02188f80_);
    setCommand(0x76, &cmd_02188f90_);
    setCommand(0x77, &cmd_02188fa8_);
    setCommand(0x78, &cmd_02188fc4_);
    setCommand(0x79, &cmd_021892a8_);
    setCommand(0x7a, &cmd_0218946c_);
    setCommand(0x73, &cmd_02188f40_);
    setCommand(0x7b, &cmd_02189484_);
    setCommand(0x7c, &cmd_02189490_);
    setCommand(0x7d, &cmd_021894a8_);
    setCommand(0x7e, &cmd_021894c0_);
    setCommand(0x7f, &cmd_021894e0_);
    setCommand(0x80, &cmd_02189500_);
    setCommand(0x81, &cmd_0218950c_);
    setCommand(0x82, &cmd_0218951c_);
    setCommand(0x83, &cmd_0218952c_);
    setCommand(0x84, &cmd_0218953c_);
    setCommand(0x85, &cmd_0218954c_);
    setCommand(0x86, &cmd_0218955c_);
}

THUMB int DqvTownUnk0214baa8::isDiceIdle()
{
    if (dice_.isIdle() == 1) {
        SoundManager::stopSeWithIndex(0x15a, 0);
        return 1;
    }
    return 0;
}

THUMB void DqvTownUnk0214baa8::rollDice(int number)
{
    SoundManager::playSe(0x15a, 0);
    dice_.start(number);
}

// The vectors' default constructor (main/dss/DssVectorDefault.hpp has it with the members
// as vz, vy, vx; DqvSugorokuParts.cpp as vx, vy, vz): DQV's three 0L temporaries of this
// file lie vz, vy, vx in .data, which this order gives when the template is instantiated at
// the end of the file. The permutation the heapsort applies to the three depends on where
// they are created (docs/DECOMP.md "The vector constructor's zero temporaries"); where
// DQV's own dss header defines the constructor is not known.
namespace dss {
    template <typename T>
    inline Vector3<T>::Vector3() : vx(0L), vz(0L), vy(0L) {}
}
