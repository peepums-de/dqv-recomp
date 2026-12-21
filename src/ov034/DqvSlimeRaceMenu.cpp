// Dragon Quest V: the slime race's menu (overlay 34, DQV's own; the names are ours)
#include "ov034/DqvSlimeRaceMenu.hpp"
#include "ov003/SlimeRace.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/cmn/DqvTally.hpp"
#include "main/global/DqvGlobal.hpp"

int unkfunc_dqv_ov003_02130838(SlimeRaceParam* param);  // the result: 1 once the race is over
int unkfunc_dqv_ov003_02130860();               // the race's state (5: over)
void unkfunc_dqv_ov003_0213086c(int state);

THUMB void DqvSlimeRaceMenu::menuSetup()
{
    data_020f2f24.total_ = 0;
    data_020f2f24.won_ = 0xff;
    data_020f2f24.sixth_ = 0xff;
    data_020f2f24.pairIndex_ = 0;
    data_ov019_02185a40.open();
}

THUMB void DqvSlimeRaceMenu::menuExecute()
{
}

THUMB void DqvSlimeRaceMenu::menuDraw()
{
}

THUMB void DqvSlimeRaceMenu::menuUpdate()
{
    if (data_ov019_02185a40.state_ == 2) {
        if (unkfunc_dqv_ov003_02130860() == 5) {
            showResult();
        }
    }
    if (data_ov019_02185a40.state_ == 4) {
        unkfunc_dqv_ov003_0213086c(7);
        data_020ef2f0.unk_18 = 9;
        data_ov019_02185a40.close();
        close();
        stat_ = MENUBASE_STAT_OK;
        MaterielMenu_WINDOW_MANAGER::getSingleton()->closeMaterielWindow();
    }
}

// which pair came in, and what the bet on it was
THUMB void DqvSlimeRaceMenu::showResult()
{
    SlimeRaceParam param;
    if (unkfunc_dqv_ov003_02130838(&param)) {
        int first = param.unk_00[7] + 1;
        int second = param.unk_00[8] + 1;
        if (data_020f2f24.mode_ == 6) {
            data_020f2f24.sixth_ = 0;
            if (first == 6) {
                data_020f2f24.sixth_ = 1;
            }
            if (second == 6) {
                data_020f2f24.sixth_ = 2;
            }
        }
        if (first > second) {
            int slime = first;
            first = second;
            second = slime;
        }
        int i;
        int pair = second - 1 - first;
        for (i = 1; i < first; i++) {
            pair += data_020f2f24.mode_ - i;
        }
        data_020f2f24.pairIndex_ = pair;
        DqvTally::Entry* entry = &data_020f2f24.entry_[pair];
        int count = entry->count_;
        int odds = entry->unk_00;
        if (count > 0) {
            data_020f2f24.won_ = 1;
        } else {
            data_020f2f24.won_ = 0;
        }
        data_020f2f24.total_ = count;
        data_020f2f24.unk_4c = odds;
        data_ov019_02185a40.state_ = 3;
        redraw_ = 1;
    }
}
