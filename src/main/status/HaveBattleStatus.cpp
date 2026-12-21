// Dragon Quest V: from DQIV-DECOMP's src/main/status/HaveBattleStatus.cpp, changed to DQV's
#include "main/status/HaveBattleStatus.hpp"
#include "main/status/ExcelParam.hpp"
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/UseItem.hpp"
#include "main/status/HaveStatus.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/data/LevelData.hpp"
#include "main/encount/Encount.hpp"
#include "main/status/StageStatus.hpp"

#include "ov003/status/MonsterPartyWithDraw.hpp"  // g_monster (the battle overlay's)
extern int actionPattern[];                 // each kind's chances of its 6 actions (6 ints a kind)
int unkfunc_dqv_020340c0();                  // DQV (0x020340c0)

#if 0  // DQIV's tables and statics: DQV's are still in the data around this file (to place as
       // the functions that use them become C)
const ConfuseArray3         confusePlayer7          = { { 0x1ab, 0x1ac, 0x1ad } };                                                                         
const ConfuseArray4         confusePlayer9          = { { 0x1c0, 0x1c1, 0x1c2, 0x1c3 } }; 
const TorunekoActionTable   torunekoParupunte       = { { 0x212, 0x213, 0x214, 0x215, 0x216, 0x217, 0x218, 0x219, 0x21a, 0x21b } };                        
const ConfuseArray4         confusePlayer4          = { { 0x1ae, 0x1af, 0x1b0, 0x1b1 } };                                                                                                                                                                                      // 0x020b4d8c
const ConfuseArray6         confuseOtherParupunte   = { { 0x1c4, 0x1c5, 0x1c6, 0x1c7, 0x1a3, 0x1a7 } };                                                    
const ConfuseArray6         confuseOtherNormal      = { { 0x1c4, 0x1c5, 0x1c6, 0x1c7, 0x1c8, 0x1a7 } };                                                    
const RestArray             restOneTable            = { { 1, 1, 1, 1, 1, 1 } };                                                                            
const ConfuseArray3         confusePlayer3          = { { 0x1a7, 0x1a8, 0x1a9 } };                                                                        
const RestArray             restNumTable            = { { 1, 1, 1, 1, 1, 1 } };                                                                            
const RoopCopy              roopPattern             = { { 8, 4, 3, 1 } };         
const ParupunteArrayLarge   parupunteLargeTable     = { { 0x1cb, 0x1cc, 0x1cd, 0x1ce, 0x1cf, 0x1d0, 0x1d1, 0x1d2, 0x1d5, 0x1d6, 0x1d7, 0x1d8, 0x1d9, 0x1da, 0x1dc, 0x1dd, 0x1de, 0x1df, 0x1e0, 0x1e1, 0x1e3, 0x1e4, 0x1e5 } };  
const ConfuseArray4         confusePlayer6          = { { 0x1b8, 0x1b9, 0x1ba, 0x1bb } };
const TorunekoActionTable   torunekoNormal          = { { 0x212, 0x213, 0x214, 0x215, 0x216, 0x217, 0x218, 0x219, 0x21a, 0x21b } };                        
const ConfuseArray4         confusePlayer8          = { { 0x1bc, 0x1bd, 0x1be, 0x1bf } }; 
const ConfuseArray4         confusePlayer5          = { { 0x1b2, 0x1b3, 0x1b4, 0x1b7 } };  
const ConfuseArray8         confuseMonsterNormal    = { { 0x1c4, 0x1c5, 0x1c6, 0x1c7, 0x1a7, 0x1c8, 0x1c9, 0x1ca } };                                      
const ConfuseArray3         confusePlayer12         = { { 0x1a4, 0x1a5, 0x1a6 } };                                                                         
const ParupunteArraySmall   parupunteSmallTable     = { { 0x1cc, 0x1cd, 0x1d6, 0x1d7, 0x1d9, 0x1da, 0x1dc, 0x1de, 0x1df, 0x1e0, 0x1e1, 0x1e3, 0x1e4 } };   
const TarotTable            tarotActionTable        = { { 0x21e, 0x220, 0x221, 0x222, 0x223, 0x224, 0x225, 0x226 } };                                      
const ConfuseArray8         confuseMonsterParupunte = { { 0x1c4, 0x1c5, 0x1c6, 0x1c7, 0x1a7, 0x1a3, 0x1a3, 0x1a3 } };                                      


unsigned char actionPattern[120] = {
    0x2B,0x00,0x00,0x00,0x2A,0x00,0x00,0x00,
    0x2B,0x00,0x00,0x00,0x2B,0x00,0x00,0x00,
    0x2A,0x00,0x00,0x00,0x2B,0x00,0x00,0x00,
    0x44,0x00,0x00,0x00,0x3A,0x00,0x00,0x00,
    0x30,0x00,0x00,0x00,0x26,0x00,0x00,0x00,
    0x1B,0x00,0x00,0x00,0x11,0x00,0x00,0x00,
    0xC8,0x00,0x00,0x00,0x28,0x00,0x00,0x00,
    0x08,0x00,0x00,0x00,0x04,0x00,0x00,0x00,
    0x03,0x00,0x00,0x00,0x01,0x00,0x00,0x00,
    0x46,0x00,0x00,0x00,0x46,0x00,0x00,0x00,
    0x46,0x00,0x00,0x00,0x10,0x00,0x00,0x00,
    0x0F,0x00,0x00,0x00,0x0F,0x00,0x00,0x00,
    0x46,0x00,0x00,0x00,0x46,0x00,0x00,0x00,
    0x46,0x00,0x00,0x00,0x10,0x00,0x00,0x00,
    0x0F,0x00,0x00,0x00,0x0F,0x00,0x00,0x00
};


param::MonsterData* status::HaveBattleStatus::monsterData_;
param::CharInitData* status::HaveBattleStatus::charInitData_;
int status::HaveBattleStatus::tarotDebugIndex_;
int status::HaveBattleStatus::parupunteDebugIndex_;
int status::HaveBattleStatus::confusionDebugIndex_;
int status::HaveBattleStatus::torunekoDebugIndex_;
int status::HaveBattleStatus::eventFlag_;
status::PlayerFlag status::HaveBattleStatus::groupControl_[4];
int status::HaveBattleStatus::groupRoopIndex_[4];
#endif

MonsterDataRecord* status::HaveBattleStatus::monsterData_;
int status::HaveBattleStatus::eventFlag_;
CharacterInitRecord* status::HaveBattleStatus::charInitData_;
int status::HaveBattleStatus::confusionDebugIndex_;
int status::HaveBattleStatus::parupunteDebugIndex_;
status::PlayerFlag status::HaveBattleStatus::groupControl_[4];
int status::HaveBattleStatus::groupRoopIndex_[4];

// DQV: a monster's record from dq5ds_monster.dat
ARM static void loadMonsterData(int index)
{
    status::HaveBattleStatus::monsterData_ = MonsterLevelData::get(index);
}

// DQV: a character's record from dq5ds_character_init.dat
ARM static void loadCharInitData(int index)
{
    status::HaveBattleStatus::charInitData_ = CharacterInitData::get(index);
}

THUMB status::HaveBattleStatus::HaveBattleStatus()
{
    
    this->originalIndex_ = 0;
    this->originalType_ = PLAYER;
    this->haveStatusInfo_ = 0;
    this->patternFailedFlag_.flag_ = 0;
    this->disablePattern_.flag_ = 0;
    this->disablePattern2nd_.flag_ = 0;
    this->selectCommand_ = NoSelect;
}

// DQV has PlayerFlag's constructor here (DQIV: BasePartyStatus.cpp), for groupControl_
THUMB status::PlayerFlag::PlayerFlag()
{
    this->flag_ = 0;
}

THUMB status::HaveBattleStatus::~HaveBattleStatus()
{
}

THUMB void status::HaveBattleStatus::initialize()
{
    // DQV: nothing (DQIV set up the tables here)
}

THUMB void status::HaveBattleStatus::setup(CharacterType type, int group, int index)
{
    this->groupIndex_ = group;
    this->index_ = index;
    this->escape_ = 0;
    this->actionIndex_ = 0;
    this->actionCount_ = 0;
    this->patternFailedFlag_.flag_ = 0;
    this->disablePattern_.flag_ = 0;
    this->disablePattern2nd_.flag_ = 0;
    this->selectCommand_ = NoSelect;
    this->type_ = type;
    this->change_ = 0;
    this->mosyasActionCount_ = 0;

    for (int i = 0; i < 17; i++) {
        this->mosyasAction_[i] = 0x47;
    }

    // DQV: from the character's record (DQIV: charInitData_[index])
    if (type == PLAYER) {
        loadCharInitData(index);
        this->monsterIndexForNpc_ = charInitData_->monsterID;
    }

    if ((this->monsterIndexForNpc_ != 0) && (this->type_ == PLAYER)) {
        this->index_ = this->monsterIndexForNpc_;
        this->type_ = MONSTER;
    }

    if (this->type_ == PLAYER) {
        setupPlayer();
    }

    if (this->type_ == MONSTER) {
        setupMonster();
    }
}

THUMB void status::HaveBattleStatus::newBaseChangeMonster(int index)
{

    this->multiCount2_ = 0;
    groupControl_[this->groupIndex_].flag_ = 0;

    this->index_ = index;

    if (this->type_ == PLAYER) {
        this->haveStatusInfo_->setupStatus(this->index_, true);
        setupMonster();
    }
    else if (this->type_ == MONSTER) {
        this->haveStatusInfo_->setupStatus(index, false);
        setupMonster();
    }
}

THUMB void status::HaveBattleStatus::newBaseChangeMonsterFromPlayer(int index)
{
    if (this->change_ == 0) {
        this->originalIndex_ = this->index_; 
        this->originalType_ = this->type_;  
    }
    this->index_ = index; 
    this->type_ = MONSTER;
    
    if (this->type_ == 0) { 
        this->haveStatusInfo_->setupActionDefence(this->index_ , 1);
    } else if (this->type_ == 1) { 
        this->haveStatusInfo_->setupActionDefence(index, 0);
        setupMonster();
    }
    this->change_ = 1; 
}

THUMB void status::HaveBattleStatus::newBaseChangeMonsterReverse2()
{
    this->change_ = false;
    this->index_ = this->originalIndex_;
    this->type_ = this->originalType_;

    if (this->type_ == PLAYER) {
        this->haveStatusInfo_->setupActionDefencePlayer();  // DQV
    }
    else if (this->type_ == MONSTER) {
        this->haveStatusInfo_->setupActionDefence(this->index_ , 0);
        setupMonster();
    }
}

THUMB void status::HaveBattleStatus::newBaseChangeMonsterWithHpMp(int index)
{
    int hp;
    int mp;
    hp = this->haveStatusInfo_->getHp();
    mp = this->haveStatusInfo_->getMp();
    newBaseChangeMonsterFromPlayer(index);  // DQV
    this->haveStatusInfo_->setHp(hp);
    this->haveStatusInfo_->setMp(mp);
    return;
}

THUMB void status::HaveBattleStatus::changeMonsterReverse()
{
    // DQV: the base status is not put back
    if (this->change_) {
        newBaseChangeMonsterReverse2();
    }
}

THUMB void status::HaveBattleStatus::setupPlayer()
{
	this->brains_ = 0;
	this->dragon_ = 0;
	this->metal_ = 0;
	this->zombi_ = 0;
	this->air_ = 0;
	this->slime_ = 0;
	this->jouk_ = 1;
	this->multi_ = 0;  // DQV
	return;
}

THUMB void status::HaveBattleStatus::setupMonster()
{
    // DQV: from the monster's record, packed in bits
    loadMonsterData(this->index_);
    this->brains_ = monsterData_->flags29 & 3;
    this->multi_ = (monsterData_->flags29 & 0xc) >> 2;
    this->multiCount_ = 0;
    this->multiCount2_ = 0;

    this->group_[0] = (monsterData_->flags28 & 0x2) >> 1;
    this->group_[1] = (monsterData_->flags28 & 0x4) >> 2;
    this->group_[2] = (monsterData_->flags28 & 0x8) >> 3;
    this->group_[3] = (monsterData_->flags28 & 0x10) >> 4;
    this->group_[4] = (monsterData_->flags28 & 0x20) >> 5;
    this->group_[5] = (monsterData_->flags28 & 0x40) >> 6;

    this->crossFire_ = (monsterData_->flags28 & 0x80) >> 7;
    this->crossFireTarget_ = -1;
    this->level_ = 0;

    this->dragon_ = (monsterData_->resist[5] & 0xc0) >> 6;
    this->metal_ = monsterData_->resist[6] & 3;
    this->zombi_ = (monsterData_->resist[6] & 0xc0) >> 6;
    this->air_ = 0;
    this->slime_ = 0;

    this->jouk_ = (monsterData_->flags29 & 0xc0) >> 6;
    this->unk_dqv_94 = 0;
}

THUMB bool status::HaveBattleStatus::isJouk()
{
    int value;

    // DQV: chances of 1/64, 1/16, 1/4 (DQIV: n/64)
    switch (this->jouk_) {
    case 0:
        return false;

    case 1:
        value = dssrand::rand(0x40);
        if (value > 0) return false;
        return true;

    case 2:
        value = dssrand::rand(0x10);
        if (value > 0) return false;
        return true;

    case 3:
        value = dssrand::rand(0x4);
        if (value > 0) return false;
        return true;

    case 4:
        return false;

    default:
        return false;
    }
}

THUMB void status::HaveBattleStatus::setActionIndex(int index)

{
    this->actionIndex_ = index;
    return;
}

THUMB void status::HaveBattleStatus::setActionSelect(CallStart callStart, int arg)
{
    if (this->haveStatusInfo_) {
        if (this->type_ == PLAYER) {
            setActionSelectForPlayer();
        }
        else if (this->type_ == MONSTER) {
            // DQV
            if (this->haveStatusInfo_ && this->haveStatusInfo_->unkfunc_dqv_020101fc()) {
                this->patternIndex_ = 7;
            } else {
                setActionSelectForMonster(callStart, arg);
            }
        }

        if (callStart == StartRound) {
            this->unk_dqv_94 = this->actionIndex_;
            if (this->unk_dqv_94 == 0x49) {
                return;
            }
            if (this->unk_dqv_94 == 0x4a) {
                return;
            }
        }
    }
}

THUMB void status::HaveBattleStatus::setActionSelectForPlayer()
{
    int item;

    switch (this->selectCommand_) {
    case Attack:
        this->actionIndex_ = 0x47;
        return;
    case Defence:
        this->actionIndex_ = 0x49;  // DQV
        return;
    case UseAction:
        this->actionIndex_ = this->selectIndex_;
        return;
    case UseItem:
        this->sortIndex_ = this->selectIndex_;
        item = this->haveStatusInfo_->haveItem_.getItem(this->selectIndex_);
        this->selectItem_ = item;  // DQV
        this->actionIndex_ = status::UseItem::getBattleUseAction(item);
        return;
    case NoSelect:
        this->actionIndex_ = 0;
        this->selectedTarget_ = 0;
        return;
    }
}

THUMB void status::HaveBattleStatus::setActionSelectForMonster(CallStart callStart, int arg)
{
    int savedPatternIndex;
    int i;

    // DQV
    if (callStart == StartTurn) {
        if (this->unk_dqv_94 == 0x49) {
            return;
        }
        if (this->unk_dqv_94 == 0x4a) {
            return;
        }
    }
    if (arg) {
        unkfunc_dqv_02012318(1);
    }

    if (this->brains_ == 0) {
        setActionPatternForMonster(callStart);
        setActionIndexForMonster();
        checkGroupControl();
    }

    if (this->brains_ == 1) {
        savedPatternIndex = this->patternIndex_;
        if (isActionFailed()) {
            for (i = 0; i < 6; i++) {
                this->patternIndex_ = i;
                setActionIndexForMonster();
                checkRestMP_Mahoton();
            }
        }
        if (arg == 0 && callStart == StartTurn) {
            this->patternIndex_ = savedPatternIndex;
            if (!isActionDisable()) {
                setActionIndexForMonster();
                return;
            }
        }
        setActionPatternForMonster(callStart);
        setActionIndexForMonster();
        checkGroupControl();
    }

    if (this->brains_ == 2) {
        for (i = 0; i < 6; i++) {
            this->patternIndex_ = i;
            setActionIndexForMonster();
            checkRestMP_Mahoton();
        }
        if (arg == 0 && callStart == StartRound) {
            loadMonsterData(this->index_);
            if ((signed char)((monsterData_->resist[7] & 0x1c) >> 2) == 7) {
                return;
            }
        }
        setActionPatternForMonster(callStart);
        setActionIndexForMonster();
        if (callStart == StartTurn) {
            checkGroupControl();
        }
    }

    if (this->brains_ == 3) {
        setActionPatternForMonster(callStart);
        setActionIndexForMonster();
    }

    this->multiGlobalCount_++;
    this->selectCommand_ = AISelect;
}

THUMB void status::HaveBattleStatus::setActionPatternForMonster(CallStart callStart) {
    RoopCopy local;
    RoopCopy tmpPattern;
    int pattern;
    int offset;

    // DQV: the kind from the monster's record
    loadMonsterData(this->index_);
    pattern = (signed char)((monsterData_->resist[7] & 0x1c) >> 2);
    this->patternIndex_ = 0;
    volatile int* vp = &offset;  // (as DQIV: computed before the copy)
    *vp = pattern * 0x18;
    tmpPattern = roopPattern;

    for (;;) {
        switch (pattern) {
        case 0:
        case 1:
        case 2:
        case 3:
            this->patternIndex_ = dss::arrayToIndex((int*)((char*)actionPattern + offset), dssrand::rand(0x100), 6);
            if (pattern == 2 && (this->disablePattern_.flag_ & 1) && (this->disablePattern_.flag_ & 2)) {
                local = tmpPattern;
                this->patternIndex_ = dss::arrayToIndex(local.v, dssrand::rand(0x10), 4) + 2;
            }
            break;
        case 4:
            this->actionCount_ = getClampValue(this->actionCount_, 0, 5);
            this->patternIndex_ = this->actionCount_;
            break;
        case 5:
            // DQV: a pair of actions, again while both are disabled
            for (;;) {
                int disabled;
                this->actionCount_ = getClampValue(this->actionCount_, 0, 2);
                switch (this->actionCount_) {
                case 0:
                    this->patternIndex_ = dssrand::rand(2);
                    break;
                case 1:
                    this->patternIndex_ = dssrand::rand(2) + 2;
                    break;
                case 2:
                    this->patternIndex_ = dssrand::rand(2) + 4;
                    break;
                }
                disabled = 0;
                switch (this->actionCount_) {
                case 0:
                    if (unkfunc_dqv_020120fc(0) && unkfunc_dqv_020120fc(1)) {
                        disabled = 1;
                    }
                    break;
                case 1:
                    if (unkfunc_dqv_020120fc(2) && unkfunc_dqv_020120fc(3)) {
                        disabled = 1;
                    }
                    break;
                case 2:
                    if (unkfunc_dqv_020120fc(4) && unkfunc_dqv_020120fc(5)) {
                        disabled = 1;
                    }
                    break;
                }
                if (disabled == 0) {
                    break;
                }
                unkfunc_dqv_02012318(0);
            }
            break;
        case 6:
            // DQV: again while actions 1-5 are all disabled
            for (;;) {
                int disabled;
                if (this->actionCount_ % 2 == 0) {
                    this->patternIndex_ = 0;
                } else {
                    this->patternIndex_ = dssrand::rand(5) + 1;
                }
                disabled = 1;
                for (int i = 1; i < 6; i++) {
                    if (!unkfunc_dqv_020120fc(i)) {
                        disabled = 0;
                    }
                }
                if (disabled == 0) {
                    break;
                }
                unkfunc_dqv_02012318(0);
            }
            break;
        case 7:
            groupRoopIndex_[this->groupIndex_] = getClampValue(groupRoopIndex_[this->groupIndex_], 0, 5);
            this->patternIndex_ = groupRoopIndex_[this->groupIndex_];
            groupRoopIndex_[this->groupIndex_]++;
            break;
        default:
            break;
        }

        // DQV: a new turn does not take actions 0x49 and 0x4A again
        if (callStart == StartTurn) {
            int action = unkfunc_dqv_02011f10();
            if (action == 0x49) {
                unkfunc_dqv_02012318(1);
                continue;
            }
            if (action == 0x4a) {
                unkfunc_dqv_02012318(1);
                continue;
            }
        }

        if (getRestNum() == 0) {
            this->patternIndex_ = 7;
            return;
        }
        if (getGroupControl() == 0) {
            unkfunc_dqv_02012318(0);
            continue;
        }
        if (isActionAllDisable() != 0) {
            this->patternIndex_ = 7;
            return;
        }
        if (isActionAllDisable2nd() != 0) {
            this->patternIndex_ = 7;
            return;
        }
        if (isActionDisable() == 0 && isActionDisable2nd() == 0) {
            return;
        }

        setRestOne();
        if (isRestOneAction2nd() == 0) {
            continue;
        }
        if (getGroupControl() == 0) {
            continue;
        }
        if (isActionAllDisable() != 0) {
            this->patternIndex_ = 7;
            return;
        }
        if (isActionAllDisable2nd() != 0) {
            this->patternIndex_ = 7;
            return;
        }
        if (isActionDisable() != 0) {
            continue;
        }
        if (isActionDisable2nd() != 0) {
            continue;
        }
        return;
    }
}

THUMB int status::HaveBattleStatus::getClampValue(int value, int min, int max) {
    if (value > max) {
        return min;
    }
    if (value < min) {
        return max;
    }
    return value;
}

THUMB void status::HaveBattleStatus::setActionIndexForMonster()
{
    loadMonsterData(this->index_);  // DQV: the record from dq5ds_monster.dat
    switch (this->patternIndex_) {
    case 0:
        this->actionIndex_ = monsterData_->action[0];
        return;
    case 1:
        this->actionIndex_ = monsterData_->action[1];
        return;
    case 2:
        this->actionIndex_ = monsterData_->action[2];
        return;
    case 3:
        this->actionIndex_ = monsterData_->action[3];
        return;
    case 4:
        this->actionIndex_ = monsterData_->action[4];
        return;
    case 5:
        this->actionIndex_ = monsterData_->action[5];
        return;
    case 7:
        this->actionIndex_ = 0x1e2;
    }
    return;
}

// DQV: the monster's action for its pattern
THUMB int status::HaveBattleStatus::unkfunc_dqv_02011f10()
{
    loadMonsterData(this->index_);
    switch (this->patternIndex_) {
    case 0:
        return monsterData_->action[0];
    case 1:
        return monsterData_->action[1];
    case 2:
        return monsterData_->action[2];
    case 3:
        return monsterData_->action[3];
    case 4:
        return monsterData_->action[4];
    case 5:
        return monsterData_->action[5];
    default:
        return 0;
    }
}

THUMB int status::HaveBattleStatus::getActionIndex(int index)
{
    // DQV: the action of pattern index, from this monster's record
    loadMonsterData(this->index_);
    switch (index) {
    case 0:
        return monsterData_->action[0];
    case 1:
        return monsterData_->action[1];
    case 2:
        return monsterData_->action[2];
    case 3:
        return monsterData_->action[3];
    case 4:
        return monsterData_->action[4];
    case 5:
        return monsterData_->action[5];
    default:
        return 0;
    }
}

THUMB int status::HaveBattleStatus::getActionAnimation()
{
    loadMonsterData(this->index_);  // DQV
    switch (this->patternIndex_) {
    case 0:
        return monsterData_->actionAnimation[0];
    case 1:
        return monsterData_->actionAnimation[1];
    case 2:
        return monsterData_->actionAnimation[2];
    case 3:
        return monsterData_->actionAnimation[3];
    case 4:
        return monsterData_->actionAnimation[4];
    case 5:
        return monsterData_->actionAnimation[5];
    default:
        return monsterData_->animation;
    }
}

THUMB void status::HaveBattleStatus::setActionFailed(int index)
{
  index = this->patternIndex_;
  for (int i = 0; i < 6; i++) {
    this->patternIndex_ = i;
    this->setActionIndexForMonster();
    this->patternFailedFlag_.flag_ |= (1 << i);
  }
  this->patternIndex_ = index;
}

THUMB bool status::HaveBattleStatus::isActionFailed()
{
  if (this->patternFailedFlag_.flag_) {
    return 1;
  }
  return 0;
}

THUMB void status::HaveBattleStatus::setActionDisable(int index)
{
  if (index != 0) {
    this->disablePattern_.flag_ |= (1 << this->patternIndex_);
  }
  else {
    this->disablePattern_.flag_ &= ~(1 << this->patternIndex_);
  }
  return;
}

THUMB bool status::HaveBattleStatus::isActionDisable()
{
    return (this->disablePattern_.flag_ & (1 << this->patternIndex_)) != 0;
}

THUMB bool status::HaveBattleStatus::isActionAllDisable()
{
  if ((this->disablePattern_.flag_ & 0x3f) == 0x3f) {
    return 1;
  }
  return 0;
}

THUMB void status::HaveBattleStatus::setActionDisable2nd()
{
  this->disablePattern2nd_.flag_ = this->disablePattern2nd_.flag_ | 1 << this->patternIndex_;
  return;
}

THUMB bool status::HaveBattleStatus::isActionDisable2nd()
{
  return (this->disablePattern2nd_.flag_ & 1 << this->patternIndex_ ) != 0;
}

// DQV
THUMB bool status::HaveBattleStatus::unkfunc_dqv_020120fc(int index)
{
    return (this->disablePattern2nd_.flag_ & (1 << index)) != 0;
}

THUMB bool status::HaveBattleStatus::isActionAllDisable2nd()
{
  if ((this->disablePattern2nd_.flag_ & 0x3f) == 0x3f) {
    return 1;
  }
  return 0;
}

THUMB void status::HaveBattleStatus::clearActionDisable2nd()
{
    this->disablePattern2nd_.flag_ = 0;
    return;
}

THUMB int status::HaveBattleStatus::isRestOneAction2nd() {
    int count = 0;
    int last = -1;
    for (int i = 0; i < 6; i++) {
        if ((1 << i) & this->disablePattern2nd_.flag_) {
            count++;
        } else {
            last = i;
        }
    }
    if (count == 5) {
        this->patternIndex_ = last;
        return 1;
    }
    return 0;
}

THUMB void status::HaveBattleStatus::setRestOne() {
    RestArray tmp = restOneTable;
    unsigned int i = 0;
    int* p = tmp.v;
    do {
        int mask = 1 << i;
        if (this->disablePattern_.flag_ & mask) {
            *p = 0;
        }
        if (this->disablePattern2nd_.flag_ & mask) {
            *p = 0;
        }
        if (mask & groupControl_[this->groupIndex_].flag_) {
            *p = 0;
        }
        i++;
        p++;
    } while ((int)i < 6);
    int count = 0;
    int last = 0;
    int idx = 0;
    int* q = tmp.v;
    do {
        if (*q != 0) {
            count++;
            last = idx;
        }
        idx++;
        q++;
    } while (idx < 6);
    if (count == 1) {
        this->patternIndex_ = last;
    }
}

THUMB int status::HaveBattleStatus::getRestNum() {
    RestArray tmp = restNumTable;
    unsigned int i = 0;
    int* p = tmp.v;
    do {
        int mask = 1 << i;
        if (this->disablePattern_.flag_ & mask) {
            *p = 0;
        }
        if (this->disablePattern2nd_.flag_ & mask) {
            *p = 0;
        }
        if (mask & groupControl_[this->groupIndex_].flag_) {
            *p = 0;
        }
        i++;
        p++;
    } while ((int)i < 6);
    int count = 0;
    int idx = 0;
    int* q = tmp.v;
    do {
        if (*q != 0) {
            count++;
        }
        idx++;
        q++;
    } while (idx < 6);
    return count;
}

THUMB bool status::HaveBattleStatus::isUseMp()
{
    int useMp;

    if (!this->haveStatusInfo_) {
        return true;
    }
    useMp = status::UseAction::getUseMp(this->actionIndex_);
    if (useMp == 255) {
        if (this->haveStatusInfo_->getMp()) {
            return true;
        }
    }
    if (this->haveStatusInfo_->getMp() >= useMp) {
        return true;
    }
    return false;
}

THUMB int status::HaveBattleStatus::isMahoton()
{
    if (!this->haveStatusInfo_) {
        return 0;
    }
    if (!status::UseAction::isMahoton(this->actionIndex_)) {
        return 0;
    }
    // DQV numbers its 51 statuses differently: Mahoton is 0x1D (DQIV's StatusMahoton 0x12)
    return this->haveStatusInfo_->statusChange_.isEnable(status::StatusChange::StatusMahoton);
}

THUMB int status::HaveBattleStatus::isFizzleZone() {
    if (this->haveStatusInfo_ == 0) {
        return 0;
    }
    if (status::UseAction::isMahoton(this->actionIndex_)) {
        // DQV's FizzleZone is 0x29 (DQIV's 0x1F)
        return this->haveStatusInfo_->statusChange_.isEnable(status::StatusChange::StatusFizzleZone);
    }
    return 0;
}

THUMB bool status::HaveBattleStatus::checkRestMP_Mahoton()
{
    if (isUseMp() == 0 || isMahoton() != 0 || isFizzleZone() != 0) {
        setActionDisable(1);
        return false;
    }
    setActionDisable(0);
    return true;
}

// DQV: one more action by the monster's kind (bits 2-4 of record byte 0x31)
THUMB void status::HaveBattleStatus::unkfunc_dqv_02012318(int flag)
{
    loadMonsterData(this->index_);
    switch ((signed char)((monsterData_->resist[7] & 0x1c) >> 2)) {
    case 4:
        this->actionCount_++;
        break;
    case 5:
        if (flag == 0) {
            this->actionCount_++;
        }
        break;
    case 6:
        if (flag == 0) {
            this->actionCount_++;
        }
        break;
    }
}

THUMB void status::HaveBattleStatus::clearGroupControl() {
    for (int i = 0; i < 4; i++) {
        groupControl_[i].flag_ = 0;
    }
}

THUMB void status::HaveBattleStatus::checkGroupControl()
{
    int patternIndex;

    patternIndex = this->patternIndex_;
    if (patternIndex <= 6 && this->group_[patternIndex] != 0) {
        groupControl_[this->groupIndex_].flag_ |= (1 << patternIndex);
    }
}

THUMB int status::HaveBattleStatus::getGroupControl() {
    int idx = this->patternIndex_;
    if (this->group_[idx] != 0) {
        int ctrl = groupControl_[this->groupIndex_].flag_;
        if (ctrl & (1 << idx)) {
            return 0;
        }
    }
    return 1;
}

THUMB void status::HaveBattleStatus::setSelectCommand(SelectCommand command, int index)
{
    this->selectCommand_ = command;
    this->selectIndex_ = index;
    return;
}

THUMB status::HaveBattleStatus::SelectCommand status::HaveBattleStatus::getSelectCommand()
{
    return this->selectCommand_;
}

THUMB void status::HaveBattleStatus::clearSelectCommand()
{
    this->selectCommand_ = NoSelect;
    this->selectedTarget_ = -1;
    this->selectedGroup_ = -1;
    return;
}

THUMB void status::HaveBattleStatus::startBattle()
{
    this->selectCommand_ = NoSelect;
    this->multiCount_ = 0;
    this->multiCount2_ = 0;
    this->multiGlobalCount_ = -1;

    for (int i = 0; i < 4; i++) {
        groupRoopIndex_[i] = 0;
    }
}

THUMB void status::HaveBattleStatus::execStartOfRound()
{
    this->multiTurnCount_ = '\0';
    clearActionDisable2nd();
    this->multiExecCount_ = '\0';
    return;
}

THUMB void status::HaveBattleStatus::setMultiAction()
{
    this->multiCount2_++;
    return;
}

THUMB bool status::HaveBattleStatus::isMultiAction()
{
    int r;
    bool bVar2 = false;

    switch (this->multi_) {
    case 0:
        bVar2 = false;
        this->multiCount_ = 0;
        break;

    case 1:
        if (this->multiTurnCount_ == 0 && dssrand::rand(2) != 0) {
            bVar2 = true;
        }
        break;

    case 2:
        bVar2 = this->multiCount_ == 0;
        this->multiCount_++;
        if (this->multiCount_ > 1) {
            this->multiCount_ = 0;
        }
        break;

    case 3:
        if (this->multiCount_ < 2) {
            bVar2 = true;
        }
        break;

    case 4:
        r = this->multiCount2_ % 3;
        if (r == 0) goto trigger_on_zero;
        if (r == 1) goto skip_turn;
        if (r != 2) goto skip_turn;
        goto trigger_on_two;
    trigger_on_zero:
        bVar2 = true;
        goto skip_turn;
    trigger_on_two:
        bVar2 = true;
    skip_turn:
        break;

    case 6:
        r = this->multiCount2_ % 3;
        if (r == 0) goto increment_turn;
        if (r == 1) goto trigger_on_one;
        if (r != 2) goto increment_turn;
        goto no_trigger;
    trigger_on_one:
        bVar2 = true;
        goto increment_turn;
    no_trigger:
        bVar2 = false;
    increment_turn:
        break;

    default:
        break;
    }
    this->multiTurnCount_++;

    return bVar2;
}

// DQV
THUMB int status::HaveBattleStatus::unkfunc_dqv_020124f8(int flag)
{
    DqvActionTable10 few;
    DqvActionTable25 many;
    if (flag) {
        few = data_0208d544;
        return few.v[dssrand::rand(10)];
    }
    many = data_0208d5fc;
    return many.v[dssrand::rand(25)];
}

// DQV
THUMB int status::HaveBattleStatus::unkfunc_dqv_02012548(int flag)
{
    DqvActionTable8 few;
    DqvActionTable18 many;
    if (flag) {
        few = data_0208d504;
        return few.v[dssrand::rand(8)];
    }
    many = data_0208d56c;
    return many.v[dssrand::rand(18)];
}

THUMB void status::HaveBattleStatus::setupParupunteAction() {
    if (this->haveStatusInfo_ != 0) {
        StatusChange* sc = &this->haveStatusInfo_->statusChange_;
        if (!sc->isEnable(StatusChange::StatusFizzleZone) && this->actionIndex_ == 0x42) {
            // DQV: the tables of 0x020124f8 and 0x02012548, actions not possible here picked again
            this->actionIndex_ = unkfunc_dqv_020124f8(eventFlag_);
            if (encount::Encount::getSingleton()->landType_ != 0) {
                for (;;) {
                    if (this->actionIndex_ != 0x1c5) {
                        break;
                    }
                    this->actionIndex_ = unkfunc_dqv_020124f8(0);
                }
            }
            if (encount::Encount::getSingleton()->landType_ != 8) {
                for (;;) {
                    if (this->actionIndex_ != 0x1c4) {
                        break;
                    }
                    this->actionIndex_ = unkfunc_dqv_020124f8(0);
                }
            }
            if (g_Party.basha_ == 0 || !g_Stage.isBashaEnable() || !g_Stage.isBashaEnter()) {
                for (;;) {
                    if (this->actionIndex_ != 0x1ca) {
                        break;
                    }
                    this->actionIndex_ = unkfunc_dqv_020124f8(0);
                }
            }
            if (this->type_ == MONSTER) {
                this->actionIndex_ = unkfunc_dqv_02012548(eventFlag_);
                if (encount::Encount::getSingleton()->landType_ != 8) {
                    for (;;) {
                        if (this->actionIndex_ != 0x1c4) {
                            break;
                        }
                        this->actionIndex_ = unkfunc_dqv_02012548(eventFlag_);
                    }
                }
            }
            if (parupunteDebugIndex_ != 0) {
                this->actionIndex_ = parupunteDebugIndex_;
                parupunteDebugIndex_ = 0;
            }
            this->selectCommand_ = UseAction;
            this->selectedTarget_ = -1;
            this->selectedGroup_ = -1;
        }
    }
}

// DQV
THUMB int status::HaveBattleStatus::unkfunc_dqv_020126a0()
{
    DqvActionTable18 table = data_0208d5b4;
    return table.v[dssrand::rand(18)];
}

// DQV
THUMB int status::HaveBattleStatus::unkfunc_dqv_020126c8()
{
    DqvActionTable8 table = data_0208d524;
    return table.v[dssrand::rand(8)];
}

// DQV
THUMB int status::HaveBattleStatus::unkfunc_dqv_020126f4()
{
    DqvActionTable5 table = data_0208d4c0;
    return table.v[dssrand::rand(5)];
}

// DQV: one of 5 actions at random, none outside an arena battle
THUMB int status::HaveBattleStatus::unkfunc_dqv_0201271c()
{
    DqvActionTable5 table;
    if (g_Global.fightStadiumFlag_ == 0) {
        return 0;
    }
    table = data_0208d4ac;
    return table.v[dssrand::rand(5)];
}

THUMB void status::HaveBattleStatus::setupConfuseAction() {
    // DQV: confusion is status 0x1F
    if (this->haveStatusInfo_ == 0 || !this->haveStatusInfo_->statusChange_.isEnable(StatusChange::StatusConfusion)) {
        return;
    }
    this->haveStatusInfo_->setConfuseMissAttack(false);
    if (this->haveStatusInfo_->characterType_ == PLAYER || this->monsterIndexForNpc_ != 0) {
        // one of 18 actions, some changed to 0x191 when they cannot happen now
        this->actionIndex_ = unkfunc_dqv_020126a0();
        if (this->haveStatusInfo_->haveStatus_.unkfunc_dqv_0200d5f8() == 1 && this->actionIndex_ == 0x19a) {
            this->actionIndex_ = 0x191;
        }
        if (this->actionIndex_ == 0x1a3) {
            if (g_Party.basha_ != 0 && g_Stage.isBashaEnable() && g_Stage.isBashaEnter()) {
                if (unkfunc_dqv_020340c0() == 1) {
                    this->actionIndex_ = 0x191;
                }
                if (StatusChange::status23_.isEnable()) {
                    this->actionIndex_ = 0x191;
                }
            } else {
                this->actionIndex_ = 0x191;
            }
        }
        if (this->actionIndex_ == 0x19f) {
            if (unkfunc_dqv_020340c0() == 1) {
                this->actionIndex_ = 0x191;
            }
            g_Party.setBattleMode();
            g_Party.getCount();
        }
        if (this->actionIndex_ == 0x196 && unkfunc_dqv_020340c0() == 1) {
            this->actionIndex_ = 0x191;
        }
        if (this->actionIndex_ == 0x19e && !this->haveStatusInfo_->haveEquipment_.getEquipItem(1, 0)) {
            this->actionIndex_ = 0x191;
        }
        if (this->haveStatusInfo_->statusChange_.isEnable(StatusChange::StatusDragoram)) {
            this->actionIndex_ = 0x1a5;
        }
    } else if (this->type_ == MONSTER) {
        int alive = g_monster.getAliveCount();
        if (dssrand::rand(4) < 3 && alive != 1) {
            this->actionIndex_ = 0x192;
        } else {
            this->actionIndex_ = unkfunc_dqv_020126c8();
            if (eventFlag_ != 0) {
                this->actionIndex_ = unkfunc_dqv_020126f4();
            }
            int action = unkfunc_dqv_0201271c();
            if (action != 0) {
                this->actionIndex_ = action;
            }
        }
    }
    if (confusionDebugIndex_ != 0) {
        this->actionIndex_ = confusionDebugIndex_;
        confusionDebugIndex_ = 0;
    }
    this->selectCommand_ = UseAction;
    this->selectedTarget_ = -1;
    this->selectedGroup_ = -1;
}

THUMB void status::HaveBattleStatus::setupSpecialAction(int actionIndex)
{
  this->actionIndex_ = actionIndex;
  this->selectCommand_ = UseAction;
  this->selectedTarget_ = -1;
  this->selectedGroup_ = -1;
  return;
}

THUMB void status::HaveBattleStatus::setupTurnBeforeAction() {
    updateSpecialSleepBehaviors();
    return;
}

THUMB void status::HaveBattleStatus::updateSpecialSleepBehaviors()
{
    // DQV: a player asleep with item 0x61 acts (action 0x6B)
    if (this->haveStatusInfo_ != 0 && this->type_ != MONSTER &&
        this->haveStatusInfo_->statusChange_.isEnable(status::StatusChange::StatusSleep) &&
        this->haveStatusInfo_->haveEquipment_.isEquipItem(0x61)) {
        this->actionIndex_ = 0x6b;
    }
}

// DQV
THUMB void status::HaveBattleStatus::unkfunc_dqv_02012940()
{
    setupTurnBeforeAction();
}

