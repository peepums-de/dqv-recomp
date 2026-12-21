// Dragon Quest V: from DQIV-DECOMP's src/ov003/btl/BattleMonsterMask.cpp, changed to DQV's
#pragma ipa file
#include "ov003/btl/BattleMonsterMask.hpp"
#include "main/dss/RenderObject.hpp"
#include "ov003/btl/BattleActorAnimation.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "main/status/HaveEquipment.hpp"
#include "main/global/Global.hpp"
#include "main/dss/ScreenPosition.hpp"

static dss::Fix32 unkScale(1.0f);
int BattleMonsterMask::monsterRectTemp[12];

THUMB BattleMonsterMask::BattleMonsterMask() : select_(-1)
{
}

THUMB BattleMonsterMask::~BattleMonsterMask()
{
}

THUMB BattleMonsterMask* BattleMonsterMask::getSingleton()
{
    static BattleMonsterMask battleMonsterMask;
    return &battleMonsterMask;
}

THUMB void BattleMonsterMask::initialize()
{
    sprite_.screens_ = 3;
    sprite_.setPolygonID(0x3e);
    sprite_.depth_ = 0;
    sprite_.setAlpha(10);
    sprite_.setPosition2D(0, 0);
    sprite_.setSize(0x80, 0x80);
    sprite_.enable_ = 0;
    sprite_.setColor(0, 0, 0);
    mask_[0].loadFile("data/mask/en02.tex", 0);
    mask_[0].setAlpha(1);
    mask_[1].loadFile("data/mask/en01.tex", 0);
    mask_[1].setAlpha(1);
    for (int i = 0; i < 2; i++) {
        mask_[i].setBothScreens();
        mask_[i].setPolygonID(0x3e);
        mask_[i].setDepth(0);
        mask_[i].setPosition(0, 0);
        mask_[i].setEnabled(0);
    }
    scale_ = 0x1000;
    g_screenPositionEnabled = 1;
}

THUMB void BattleMonsterMask::setup()
{
    select_ = -1;
    int count = g_monster.getCount();
    for (int i = 0; i < count; i++) {
        if (g_monster.getMonsterStatus(i)->haveStatusInfo_.drawCtrlId_ != -1) {
            calcTargetPos(i);
        }
    }
}

THUMB void BattleMonsterMask::terminate()
{
    for (int i = 0; i < 2; i++) {
        mask_[i].unload();
    }
    g_screenPositionEnabled = 0;
}

THUMB void BattleMonsterMask::execute()
{
}

THUMB void BattleMonsterMask::select(int groupId)
{
    select_ = groupId;
}

THUMB void BattleMonsterMask::draw()
{
    if (select_ < 0) {
        sprite_.enable_ = 0;
        for (int i = 0; i < 2; i++) {
            mask_[i].setEnabled(0);
        }
        return;
    }
    sprite_.enable_ = 1;
    for (int i = 0; i < 2; i++) {
        mask_[i].setEnabled(1);
    }
    for (int i = 0; i < g_monster.getCount(); i++) {
        if (g_monster.getMonsterStatus(i)->isBattleEnable() && select_ == g_monster.getMonsterGroup(i)) {
            targetPos[i] = getTargetPos(i);
        }
    }
    setupOrtho2DFine();
    for (int j = 0; j < 2; j++) {
        for (int i = 0; i < 12; i++) {
            if (select_ == g_monster.getMonsterGroup(i) && g_monster.getMonsterStatus(i)->isBattleEnable()) {
                mask_[j].setPosition(targetPos[i].vx / 2, targetPos[i].vy * 2 / 3);
                mask_[j].setRotation(0);
                mask_[j].draw();
            }
        }
    }
    sprite_.draw();
}

THUMB void BattleMonsterMask::calcTargetPos(int actorindex)
{
    dss::Fix32 x;
    dss::Fix32 y;
    dss::Fix32Vector3 pos;
    int index = g_monster.getMonsterStatus(actorindex)->haveStatusInfo_.drawCtrlId_;
    dss::Fix32Vector3* position = btl::BattleMonsterDraw2::getSingleton()->monsters_[index].monsterDraw_.getPosition();
    pos = dss::Fix32Vector3(*position);
    setWorldPosition(actorindex, &pos);
}

THUMB dss::Vector2<int> BattleMonsterMask::getTargetPos(int actorindex)
{
    dss::Vector2<int> screen;
    int monster;
    if (g_monster.getMonsterStatus(actorindex)->haveStatusInfo_.unkfunc_dqv_020101fc()) {
        monster = g_monster.getMonsterStatus(actorindex)->unk_dqv_518;
    } else {
        monster = g_monster.getMonsterIndex(actorindex);
    }
    short* rect = MonsterTaiData[monster];
    int maskScaleX = status::HaveEquipment::getAbsoluteValue(rect[1] - rect[3]);
    int maskScaleY = ((scale_ * status::HaveEquipment::getAbsoluteValue(rect[2] - rect[4])).value / 4096);
    maskScaleX = (scale_ * maskScaleX).value / 4096;
    screen = *getScreenPosition(actorindex);
    maskScaleY = maskScaleY * 2 / 3;
    screen.vx -= maskScaleY;
    screen.vy -= maskScaleX;
    for (int i = 0; i < 2; i++) {
        mask_[i].setSize(maskScaleY, maskScaleX);
    }
    return screen;
}

THUMB int* BattleMonsterMask::getMonsterTouchRect(int actorindex)
{
    int monster;
    if (g_monster.getMonsterStatus(actorindex)->haveStatusInfo_.unkfunc_dqv_020101fc()) {
        monster = g_monster.getMonsterStatus(actorindex)->unk_dqv_518;
    } else {
        monster = g_monster.getMonsterIndex(actorindex);
    }
    short* rect = MonsterTaiData[monster];
    int w = status::HaveEquipment::getAbsoluteValue(rect[2] - rect[4]);
    int h = status::HaveEquipment::getAbsoluteValue(rect[1] - rect[3]);
    dss::Vector2<int> screen = *getScreenPosition(actorindex);
    monsterRectTemp[0] = g_monster.getMonsterGroup(actorindex);
    monsterRectTemp[1] = screen.vx - w / 2;
    monsterRectTemp[2] = screen.vy - h - rect[3] / 2;
    monsterRectTemp[3] = screen.vx + w / 2;
    monsterRectTemp[4] = screen.vy;
    return monsterRectTemp;
}
