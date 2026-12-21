// Dragon Quest V: from DQIV-DECOMP's src/ov016/MaterielMenu_PICTUREBOOK/MaterielMenu_PICTUREBOOK_ROOT.cpp, changed to DQV's
#include "ov016/MaterielMenu_PICTUREBOOK/MaterielMenu_PICTUREBOOK.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/status/BattleResult.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "main/menu/MenuUpdateAssist.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/DssUtils.hpp"
#include "ov016/MenuTemplate/MenuTemplate_materiel.hpp"

extern "C" void setPartyMode(int);             // DQV: called first by each menu step
#include "ov016/UnkMaterielMenuDraw/MaterielMenuScreens.hpp"

THUMB void MaterielMenu_PICTUREBOOK_ROOT::menuSetup()
{
    setPartyMode(1);
    count_ = BookData::s_table.count_;
    m_activeMonster = unkfunc_dqv_ov019_0217c5ac()->index_;
    m_nowPage = unkfunc_dqv_ov019_0217c5ac()->page_;
    menuItem_.setup(menu::MenuItem::MENUITEM_TYPE_TOUCH_PAD_CANCEL, menu::MenuItem::CURSORTYPE_ACTIVE);
    menuItem_.active_ = m_activeMonster;
    navigator_.setupBase();
    navigator_.setup(2, 8, MaterielMenu_PICTUREBOOK_DETAIL::BOOK_COUNT);
    gMaterielMenu_PICTUREBOOK_DETAIL.isOpen_ = 0;
    if (m_activeMonster == 0 && m_nowPage == 0) {
        for (unsigned int i = 0; i < MaterielMenu_PICTUREBOOK_DETAIL::BOOK_COUNT; i++) {
            if (status::g_BattleResult.isEncount(i) == true) {
                m_nowPage = i / 16;
                m_activeMonster = i % 16;
                menuItem_.active_ = m_activeMonster;
                break;
            }
        }
    }
    navigator_.setPageNo(m_nowPage);
    unkfunc_dqv_ov019_0217c5ac()->setIndex(m_activeMonster);
    unkfunc_dqv_ov019_0217c5ac()->setPage(m_nowPage);
}

THUMB void MaterielMenu_PICTUREBOOK_ROOT::menuExecute()
{
    int count = MaterielMenu_PICTUREBOOK_DETAIL::BOOK_COUNT - m_nowPage * 16;
    count = dss::clamp(1, count, 16);
    MenuTemplate_materiel::MATERIEL_PICTUREBOOK_SELECT(&menuItem_, menuItem_.active_, count);
}

THUMB void MaterielMenu_PICTUREBOOK_ROOT::menuDraw()
{
    if (status::g_BattleResult.getEncountCount() != 0) {
        setPartyMode(1);
        drawMonsterBookScreen();
        menuItem_.drawActive();
    }
}

THUMB void MaterielMenu_PICTUREBOOK_ROOT::menuUpdate()
{
    setPartyMode(1);
    if (g_TownMenuMessage.isOpen() == 1) {
        if ((unsigned int)(g_TownMenuMessage.stat_ - 1) <= 1) {
            g_TownMenuMessage.close();
            close();
            data_020a10f8.setMonstarBookLink();
            data_020d4678.returnBookFlag_ = 1;
        }
        return;
    }
    navigator_.setup(2, 8, MaterielMenu_PICTUREBOOK_DETAIL::BOOK_COUNT);
    int result = MenuUpdate_Assist::menuSelect(menuItem_, navigator_);
    if (result != 0) {
        m_activeMonster = menuItem_.active_;
        unkfunc_dqv_ov019_0217c5ac()->setIndex(m_activeMonster);
        if (m_nowPage != navigator_.getPageNo()) {
            m_nowPage = navigator_.getPageNo();
            unkfunc_dqv_ov019_0217c5ac()->setPage(m_nowPage);
        }
        if (result == 2 && status::g_BattleResult.isEncount(navigator_.getIndex(m_activeMonster)) == true) {
            close();
            gMaterielMenu_PICTUREBOOK_DETAIL.isOpen_ = 1;
            gMaterielMenu_PICTUREBOOK_DETAIL.open();
        }
        if (result == 3) {
            unkfunc_dqv_ov019_0217c5ac()->unkfunc_dqv_ov019_0217c5b4();
            close();
            data_020a10f8.setMonstarBookLink();
            data_020d4678.returnBookFlag_ = 1;
        }
        if (result == 7) {
            if (status::g_BattleResult.getEncountCount() == 0) {
                m_activeMonster = navigator_.pageBack(m_activeMonster);
                m_nowPage = navigator_.getPageNo();
            } else {
                while (!checkPage()) {
                    m_activeMonster = navigator_.pageNext(m_activeMonster);
                    m_nowPage = navigator_.getPageNo();
                }
            }
            unkfunc_dqv_ov019_0217c5ac()->setIndex(m_activeMonster);
            unkfunc_dqv_ov019_0217c5ac()->setPage(m_nowPage);
        }
        if (result == 6) {
            if (status::g_BattleResult.getEncountCount() == 0) {
                m_activeMonster = navigator_.pageNext(m_activeMonster);
                m_nowPage = navigator_.getPageNo();
            } else {
                while (!checkPage()) {
                    m_activeMonster = navigator_.pageBack(m_activeMonster);
                    m_nowPage = navigator_.getPageNo();
                }
            }
            unkfunc_dqv_ov019_0217c5ac()->setIndex(m_activeMonster);
            unkfunc_dqv_ov019_0217c5ac()->setPage(m_nowPage);
        }
        redraw_ = 1;
    }
}

// whether the page has a monster met
THUMB bool MaterielMenu_PICTUREBOOK_ROOT::checkPage()
{
    for (int i = 0; i < 16; i++) {
        if (status::g_BattleResult.isEncount(i + m_nowPage * 16) == true) {
            return true;
        }
    }
    return false;
}
