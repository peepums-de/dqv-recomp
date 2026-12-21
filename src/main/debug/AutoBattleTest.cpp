// Dragon Quest V: from DQIV-DECOMP's src/main/debug/AutoBattleTest.cpp, changed to DQV's
// (Thumb). DQV skips two ranges of tiles, gives player 1 the tactics commands
// 7-11 (tactics 6 with a mode), can battle a fixed group instead of brewing
// one, and resets the tactics of the whole party at the end.
#include "main/debug/AutoBattleTest.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/Pad.hpp"
#include "main/encount/Encount.hpp"
#include "main/global/Global.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/task/DqvTask.hpp"
#include "ov003/btl/BattleRoot.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "ov003/status/MonsterStatus.hpp"

AutoBattleTest g_AutoBattleTest;

THUMB AutoBattleTest::AutoBattleTest()
{
    unk_00 = 0;
    unk_04 = 0;
    firstTile_ = 1;
    lastTile_ = 1;
    playCount_ = 1;
    noDamage_ = 0;
    hpRate_ = 100;
    noDamageTurn_ = 5;
    endTurn_ = 30;
    unk_3c = 0;
    unk_40 = 0;
    act_ = 0;
    state_ = 0;
    counter_ = -1;
}

THUMB void AutoBattleTest::update()
{
    switch (state_) {
    case 0:
        break;
    case 1:
        if (counter_ == 30) {
            data_020d4718.unkfunc_dqv_020326dc(3);
            data_020d4478.unkfunc_dqv_02031ed8(TIME_ZONE_DAYTIME);
            if (unk_00 == 1) {
                firstTile_ = 0;
                lastTile_ = 0;
            }
            if (tile_ > 0x55 && tile_ < 0x64) {
                tile_ = 0x64;
            }
            if (tile_ > 0x81 && tile_ < 0x8c) {
                tile_ = 0x8c;
            }
            encount::Encount::getSingleton()->setTileId(tile_);
            encount::Encount::getSingleton()->setTimeZone(TIME_ZONE_DAYTIME);
            status::g_Party.setAllPlayerMode();
            int count = status::g_Party.getCount();
            for (int i = 0; i < count; i++) {
                status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
                info->revival();
                int hpMax = info->getHpMax();
                int hp = hpMax * hpRate_ / 100;
                if (hp == 0) {
                    hp = 1;
                }
                if (hp > hpMax) {
                    hp = hpMax;
                }
                info->setHp(hp);
                if (info->haveStatus_.playerIndex_ == 1) {
                    if (command_ < 6) {
                        info->haveStatus_.battleCommand_ = command_;
                    }
                    if (command_ == 7) {
                        info->haveStatus_.battleCommand_ = 6;
                        info->unk_dqv_428 = 0;
                    }
                    if (command_ == 8) {
                        info->haveStatus_.battleCommand_ = 6;
                        info->unk_dqv_428 = 1;
                    }
                    if (command_ == 9) {
                        info->haveStatus_.battleCommand_ = 6;
                        info->unk_dqv_428 = 2;
                    }
                    if (command_ == 10) {
                        info->haveStatus_.battleCommand_ = 6;
                        info->unk_dqv_428 = 3;
                    }
                    if (command_ == 11) {
                        info->haveStatus_.battleCommand_ = 6;
                        info->unk_dqv_428 = 4;
                    }
                } else {
                    if (command2_ < 6) {
                        info->haveStatus_.battleCommand_ = command2_;
                    }
                    // DQV tests command_ here too
                    if (command_ == 7) {
                        info->haveStatus_.battleCommand_ = 6;
                        info->unk_dqv_428 = 0;
                    }
                    if (command_ == 8) {
                        info->haveStatus_.battleCommand_ = 6;
                        info->unk_dqv_428 = 1;
                    }
                    if (command_ == 9) {
                        info->haveStatus_.battleCommand_ = 6;
                        info->unk_dqv_428 = 2;
                    }
                    if (command_ == 10) {
                        info->haveStatus_.battleCommand_ = 6;
                        info->unk_dqv_428 = 3;
                    }
                    if (command_ == 11) {
                        info->haveStatus_.battleCommand_ = 6;
                        info->unk_dqv_428 = 4;
                    }
                }
            }
            status::PartyStatus::setNoDamageEnableForMonster(true);
            if (noDamage_ != 0) {
                status::PartyStatus::setNoDamageEnable(noDamage_);
            } else {
                status::g_BattleResult.setDisablePlayerDemolition(true);
            }
            if (unk_00 == 0) {
                if (encount::Encount::getSingleton()->brew()) {
                    data_0209d6cc.acceptBattle();
                    state_ = 2;
                    counter_ = -1;
                    dss::g_Pad.clearRecord();
                    dss::g_Pad.addRecordPresses(1, 4);
                    dss::g_Pad.startPlay(0x300);
                } else {
                    state_ = 4;
                    counter_ = -1;
                }
            } else {
                for (int i = 0; i < 4; i++) {
                    encount::Encount::getSingleton()->setMonsterIndex(i, monster_[i]);
                    encount::Encount::getSingleton()->setMonsterCount(i, count_[i]);
                }
                encount::Encount::getSingleton()->tile_.level_ = 99;
                data_0209d6cc.directStartBattle();
                state_ = 2;
                counter_ = -1;
                dss::g_Pad.clearRecord();
                dss::g_Pad.addRecordPresses(1, 4);
                dss::g_Pad.startPlay(0x300);
            }
        }
        break;
    case 2:
        if (g_GlobalDQ4.getPartId() == 5) {
            state_ = 3;
            counter_ = -1;
        }
        break;
    case 3:
        if (g_GlobalDQ4.getPartId() != 5) {
            state_ = 4;
            counter_ = -1;
            dss::g_Pad.stopPlay();
        } else {
            int turn = status::g_BattleResult.battleTurnCount_ + 1;
            g_DebugConsole.printf(0, 0x16, "TURN%2d/%2d/%2d  ACT=%d", turn, noDamageTurn_, endTurn_, act_);
            g_DebugConsole.printf(0xc, 0x17, "PLAY%2d/%2d", play_, playCount_);
            g_DebugConsole.printf(0, 0x17, "TILE%3d/%3d", tile_, lastTile_);
            if (turn > noDamageTurn_) {
                status::PartyStatus::setNoDamageEnableForMonster(false);
                int count = g_monster.getCount();
                for (int i = 0; i < count; i++) {
                    int noDamage = status::PartyStatus::noDamageEnableForMonster_;
                    g_monster.getMonsterStatus(i)->haveStatusInfo_.noDamage_ = noDamage;
                }
            }
            if (turn > endTurn_ && play_ != 0xb7 && play_ != 0xb9) {
                if (!g_BattleTaskSwitcher.isId(7) && !g_BattleTaskSwitcher.isId(8)) {
                    data_0209d6cc.endBattle(0);
                    g_BattleTaskSwitcher.setNext(8);
                }
                state_ = 4;
                counter_ = -1;
                dss::g_Pad.stopPlay();
            }
        }
        break;
    case 4:
        if (dss::g_Pad.pad()) {
            state_ = 5;
            counter_ = -1;
        } else {
            tile_++;
            if (tile_ > 0x55 && tile_ < 0x64) {
                tile_ = 0x64;
            }
            if (tile_ > 0x81 && tile_ < 0x8c) {
                tile_ = 0x8c;
            }
            if (tile_ > lastTile_) {
                tile_ = firstTile_;
                play_++;
                if (play_ == playCount_) {
                    state_ = 5;
                    counter_ = -1;
                    dss::g_Pad.stopPlay();
                } else {
                    state_ = 1;
                    counter_ = -1;
                }
            } else {
                state_ = 1;
                counter_ = -1;
            }
        }
        break;
    case 5: {
        unk_3c = 0;
        act_ = 0;
        status::g_Party.setAllPlayerMode();
        int count = status::g_Party.getCount();
        for (int i = 0; i < count; i++) {
            status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
            if (info->haveStatus_.playerIndex_ == 1) {
                info->haveStatus_.battleCommand_ = 5;
            } else if (info->haveStatus_.battleCommand_ == 6) {
                info->haveStatus_.battleCommand_ = 5;
            }
        }
        state_ = 0;
        counter_ = -1;
        break;
    }
    }
    counter_++;
}
