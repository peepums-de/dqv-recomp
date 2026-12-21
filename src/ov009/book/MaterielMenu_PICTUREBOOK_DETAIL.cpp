// Dragon Quest V: from DQIV-DECOMP's src/ov016/MaterielMenu_PICTUREBOOK/MaterielMenu_PICTUREBOOK_DETAIL.cpp, changed to DQV's
#include "ov016/MaterielMenu_PICTUREBOOK/MaterielMenu_PICTUREBOOK.hpp"
#include "ov006/BookMonsterDraw.hpp"
#include "main/status/BattleResult.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

THUMB void MaterielMenu_PICTUREBOOK_DETAIL::menuSetup()
{
    setPartyMode(1);
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_NONE);
    menuItem_.enableSE_ = 0;
    int activeItem = unkfunc_dqv_ov019_0217c5ac()->index_;
    activeMonster_ = activeItem + unkfunc_dqv_ov019_0217c5ac()->page_ * MONSTER_COUNT_IN_PAGE;
    monsterNo_ = status::g_BattleResult.getMonsterNo(activeMonster_);
    navigator_.setupBase();
    navigator_.setup(1, 1, BOOK_COUNT);
    navigator_.setPageNo(activeMonster_);
    BookMonsterDraw::getSingleton()->setup(monsterNo_);
}

THUMB void MaterielMenu_PICTUREBOOK_DETAIL::menuExecute()
{
    MenuTemplate_materiel::MATERIEL_PICTUREBOOK_MONSTERANIME(&menuItem_);
}

THUMB void MaterielMenu_PICTUREBOOK_DETAIL::menuDraw()
{
    setPartyMode(1);
    drawMonsterBookDetailScreen(activeMonster_);
    menuItem_.drawActive();
}

THUMB void MaterielMenu_PICTUREBOOK_DETAIL::menuUpdate()
{
    setPartyMode(1);
    navigator_.setup(1, 1, BOOK_COUNT);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        if (result == 3) {
            int activeItem = activeMonster_ % MONSTER_COUNT_IN_PAGE;
            unkfunc_dqv_ov019_0217c5ac()->index_ = activeItem;
            int activeItemPage = activeMonster_ / MONSTER_COUNT_IN_PAGE;
            unkfunc_dqv_ov019_0217c5ac()->page_ = activeItemPage;
            close();
            gMaterielMenu_PICTUREBOOK_ROOT.open();
        }
        if (result == 7) {
            activeMonster_ = navigator_.getIndex(0);
            checkPage(true);
            BookMonsterDraw::getSingleton()->setup(monsterNo_);
        }
        if (result == 6) {
            activeMonster_ = navigator_.getIndex(0);
            checkPage(false);
            BookMonsterDraw::getSingleton()->setup(monsterNo_);
        }
        redraw_ = 1;
    }
}

THUMB void MaterielMenu_PICTUREBOOK_DETAIL::checkPage(bool next)
{
    while (!status::g_BattleResult.isEncount(activeMonster_)) {
        if (next) {
            activeMonster_++;
            if (activeMonster_ > MAX_MONSTER_NO) {
                activeMonster_ = 0;
            }
        } else {
            activeMonster_--;
            if (activeMonster_ < 0) {
                activeMonster_ = MAX_MONSTER_NO;
            }
        }
    }
    navigator_.setPageNo(activeMonster_);
    monsterNo_ = status::g_BattleResult.getMonsterNo(activeMonster_);
}
