// Dragon Quest V: the flags a script's battle sets as it ends (main
// 0x02034F7C-0x02035034, Thumb; DQV's own).
#pragma thumb on
#include "main/Commands/DqvBattleEndFlag.hpp"
#include "main/Commands/CommonCommand.hpp"
#include "main/status/BattleResult.hpp"

DqvBattleEndFlag data_020d4950;

THUMB DqvBattleEndFlag::DqvBattleEndFlag()
{
    active_ = 0;
    mask_ = 0;
}

THUMB void DqvBattleEndFlag::set(int type, int flag, int result)
{
    active_ = 1;
    entry_[result].flag_ = flag;
    entry_[result].type_ = type;
    entry_[result].result_ = result;
    switch (result) {
    case 0:
        mask_ |= 1;
        break;
    case 1:
        mask_ |= 2;
        break;
    }
}

THUMB void DqvBattleEndFlag::execute()
{
    if (active_ == 1) {
        for (int i = 0; i < 2; i++) {
            if (mask_ & (entry_[i].result_ == 0 ? 1 : 2)) {
                int param[3];
                param[0] = entry_[i].type_;
                param[1] = entry_[i].flag_;
                param[2] = 0;
                if (status::g_BattleResult.playerVictory_ == 1) {
                    param[2] = entry_[i].result_ == 0 ? 1 : 0;
                } else {
                    param[2] = entry_[i].result_ == 1 ? 1 : 0;
                }
                cmd_dqv_0202e1e0(param);
            }
        }
    }
    mask_ = 0;
    active_ = 0;
}
