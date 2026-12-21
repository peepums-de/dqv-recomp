// Dragon Quest V: from DQIV-DECOMP's src/ov003/status/MonsterPartyWithDraw.cpp, changed to DQV's
// DQV: the monster's drawing is set up with the add's flag (in overlay 18);
// a dead monster's drop is checked here, it can be one that joins the party
// (MonsterLevelData +0x20); no special drops (DQIV's chapter 3 table).
#include "ov003/status/MonsterParty.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "main/data/LevelData.hpp"

int status::MonsterParty::sortCount_[4];
status::MonsterPartyWithDraw g_monster;

THUMB int status::MonsterPartyWithDraw::add(int monsterGroup, int monsterIndex, int flag)
{
    int index;
    int drawId;

    index  = MonsterParty::add(monsterGroup, monsterIndex, 1);
    drawId = btl::BattleMonsterDraw2::getSingleton()->setup(monsterGroup, monsterIndex, flag);

    monster_[index].getHaveStatusInfo().setDrawCtrlId(drawId);

    if (flag == 0) {
        if (monsterIndex == 0x6B) {
            dss::Fix32Vector3 v(0, 0, 0);
            btl::BattleMonsterDraw2::getSingleton()->monsters_[drawId].setPosition(v);
        } else {
            btl::BattleMonsterDraw2::getSingleton()->monsters_[drawId].startAnimation(0x21);
        }
    }

    return index;
}

THUMB void status::MonsterPartyWithDraw::del(int ctrl)
{
    int drawId = monster_[ctrl].haveStatusInfo_.drawCtrlId_;
    if (drawId != -1) {
        btl::BattleMonsterDraw2::getSingleton()->cleanup(drawId);
    }
    MonsterParty::del(ctrl);
}

THUMB void status::MonsterParty::unkfunc_dqv_0212a5c8(int ctrl)
{
    MonsterStatus* monster = getMonsterStatus(ctrl);
    if (monster->haveStatusInfo_.isDeath() && !monster->haveStatusInfo_.unkfunc_dqv_020102d8()
        && !monster->haveStatusInfo_.isDisappearFlag()) {
        for (int i = 0; i < getCount(); i++) {
            if (getMonsterStatus(i) == monster) {
                checkDropItem(i);
            }
        }
    }
}

THUMB void status::MonsterParty::checkDropItem(int ctrl)
{
    int monsterIndex = getMonsterStatus(ctrl)->characterIndex_;
    if (getMonsterStatus(ctrl)->haveStatusInfo_.unkfunc_dqv_020102d8()) {
        return;
    }
    if (getMonsterStatus(ctrl)->haveStatusInfo_.isDisappearFlag()) {
        return;
    }
    if (MonsterLevelData::get(monsterIndex)->unk20) {
        this->unk_dqv_3dc4 = getMonsterStatus(ctrl)->characterIndex_;
    }
    if (getMonsterStatus(ctrl)->getHaveDropItem() && !this->unk_dqv_3dc0) {
        this->dropItem_ = getMonsterStatus(ctrl)->getDropItem();
        this->dropItemMonster_ = monsterIndex;
        if ((signed char)(MonsterLevelData::get(this->dropItemMonster_)->unk32 & 0xF) == 1) {
            this->unk_dqv_3dc0 = 1;
        }
    }
}

THUMB void status::MonsterParty::setDropItem(int itemIndex_)
{
    this->dropItem_ = itemIndex_;
}

THUMB int status::MonsterParty::getDropItem()
{
    return this->dropItem_;
}

THUMB void status::MonsterParty::setDropItemMonster(int monsterIndex)
{
    this->dropItemMonster_ = monsterIndex;
}

THUMB int status::MonsterParty::getDropItemMonster()
{
    return dropItemMonster_;
}

THUMB int status::MonsterParty::unkfunc_dqv_0212a734()
{
    return this->unk_dqv_3dc4;
}

THUMB int status::MonsterParty::unkfunc_dqv_0212a740(int kind)
{
    return MonsterStatus::unkfunc_dqv_02129b08(this->unk_dqv_3dc4, kind);
}

THUMB void status::MonsterParty::unkfunc_dqv_0212a750(int noDamage)
{
    int count = getCount();
    for (int i = 0; i < count; i++) {
        getMonsterStatus(i)->haveStatusInfo_.noDamage_ = noDamage;
    }
}
