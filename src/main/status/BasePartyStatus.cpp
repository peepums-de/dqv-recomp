// Dragon Quest V: from DQIV-DECOMP's src/main/status/BasePartyStatus.cpp, changed to
// DQV's (main 0x02032FEC-0x02034958). DQV keeps g_Party and PartyStatus's own
// functions in PartyStatus.cpp; this file has BasePartyStatus, the party's
// questions about its members (most of them static: they ask g_Party), the
// spells the party casts outside battle, and DQV's party setups for the
// wagon, the towns and the world map.
#pragma ipa file
#include "main/status/BasePartyStatus.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/status/BaseAction.hpp"
#include "main/status/HaveAction.hpp"
#include "main/status/UseAction.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/status/StatusChange.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/data/LevelData.hpp"
#include "main/cmn/GameManager.hpp"
#include "ov000/town/TownPlayerManager.hpp"

extern int data_020d46f8[];                     // DQV: (TownCharacterManager) [0] 1 while a town request runs

// (with #pragma ipa file one size sort orders all of the file's objects; these
// definitions give DQV's order, see docs/DECOMP.md "Object order")
int status::PartyStatus::noDamageEnable_;
int status::PartyStatus::noDamageEnableForMonster_;
int data_020d473c;                              // DQV: 1 while the party walks set up by unkfunc_dqv_0203475c (DqvPartyActionBase reads it)
int data_02096a2c[5] = {-1, -1, -1, -1, -1};        // DQV: the members kept by unkfunc_dqv_0203475c (ov001 TownPartyDraw reads them)
int data_02096a40[10] = {-1, -1, -1, -1, -1, -1, -1, -1, -1, -1};   // DQV: the party kept by unkfunc_dqv_0203475c (ov001 reads it)
static int data_02096a1c[4] = {-1, -1, -1, -1};     // DQV: the order kept for the world map

THUMB status::BasePartyStatus::BasePartyStatus()
    : unk_04(1), unk_08(0), basha_(0)
{
}

THUMB int status::PartyStatus::unkfunc_dqv_02033008()
{
    if (basha_ && g_Stage.isBashaEnable() && g_Stage.isBashaEnter()) {
        return 1;
    }
    return 0;
}

THUMB int status::PartyStatus::unkfunc_dqv_02033030()
{
    if (basha_ && g_Stage.isBashaEnable() && unkfunc_dqv_02033008()) {
        return 1;
    }
    return 0;
}

THUMB void status::BasePartyStatus::setGold(int gold)
{
    gold_ = gold;
    gold_ = getClampValue(gold_, 0, 999999);
}

THUMB unsigned int status::BasePartyStatus::getClampValue(unsigned int value, unsigned int min, unsigned int max)
{
    unsigned int clamped = getMin(value, min);
    return getMax(clamped, max);
}

THUMB unsigned int status::BasePartyStatus::getMin(unsigned int a, unsigned int b)
{
    return (a > b) ? a : b;
}

THUMB unsigned int status::BasePartyStatus::getMax(unsigned int a, unsigned int b)
{
    return (a < b) ? a : b;
}

THUMB void status::BasePartyStatus::addGold(int gold)
{
    gold_ = gold_ + gold;
    gold_ = getClampValue(gold_, 0, 999999);
}

THUMB void status::BasePartyStatus::unkfunc_dqv_020330b0(unsigned int v)
{
    unk_20 = v;
    unk_20 = getClampValue(unk_20, 0, 99999000);
}

THUMB void status::BasePartyStatus::setCasinoCoin(unsigned int coins)
{
    unk_24 = coins;
    unk_24 = getClampValue(unk_24, 0, 9999999);
}

THUMB void status::BasePartyStatus::unkfunc_dqv_020330e0(unsigned int v)
{
    unk_28 = v;
    unk_28 = getClampValue(unk_28, 0, 999);
}

THUMB void status::BasePartyStatus::addPlayerMedalCoin(unsigned int coin)
{
    unk_28 = unk_28 + coin;
    unk_28 = getClampValue(unk_28, 0, 999);
}

THUMB int status::PartyStatus::getBattleExp()
{
    return battleExp_;
}

THUMB int status::PartyStatus::getBattleGold()
{
    return battleGold_;
}

THUMB void status::PartyStatus::reflectBattleGold()
{
    if (status::BaseAction::doubleFlag_) {
        battleGold_ = battleGold_ * 2;
    }
    addGold(battleGold_);
}

THUMB void status::PartyStatus::setNoDamageEnable(int enable)
{
    noDamageEnable_ = enable;
}

THUMB void status::PartyStatus::setNoDamageEnableForMonster(int enable)
{
    noDamageEnableForMonster_ = enable;
}

THUMB int status::PartyStatus::isExecMinadein()
{
    int validCount = 0;
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.isInsideCarriage(i) == 0 && isMinadeinEnable(g_Party.getPlayerStatus(i)) != 0) {
            validCount++;
        }
    }
    if (validCount == 4) {
        return 1;
    }
    return 0;
}

THUMB int status::PartyStatus::isMinadeinEnable(status::PlayerStatus* player)
{
    if (player->haveStatusInfo_.isDeath()) {
        return 0;
    }
    if ((unsigned int)player->haveStatusInfo_.getMp() < 10) {
        return 0;
    }
    status::StatusChange* sc = &player->haveStatusInfo_.statusChange_;
    if (sc->isEnable(status::StatusChange::StatusSpazz)) {
        return 0;
    }
    if (sc->isEnable(status::StatusChange::StatusSleep)) {
        return 0;
    }
    if (sc->isEnable(status::StatusChange::StatusMahoton)) {
        return 0;
    }
    if (sc->isEnable(status::StatusChange::StatusConfusion)) {
        return 0;
    }
    if (sc->isEnable(status::StatusChange::StatusRest) == 0) {
        return 1;
    }
    return 0;
}

THUMB int status::PartyStatus::getMaxLevel()
{
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    int maxLevel = 0;
    for (int i = 0; i < count; i++) {
        int level = g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.level_;
        if (level > maxLevel) {
            maxLevel = level;
        }
    }
    return maxLevel;
}

THUMB int status::PartyStatus::unkfunc_dqv_02033258()
{
    g_Party.setAllPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_ == 1) {
            return g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.level_;
        }
    }
    return 0;
}

THUMB int status::PartyStatus::isPartyActionEnable()
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    int actionableCount = 0;
    for (int i = 0; i < count; i++) {
        if (g_Party.isInsideCarriage(i) == 0 && g_Party.getPlayerStatus(i)->isAttackEnable()) {
            actionableCount++;
        }
    }
    if (actionableCount != 0) {
        return 1;
    }
    return 0;
}

THUMB int status::PartyStatus::isPoisonForMantan()
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0) {
            if (g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison)) {
                return 1;
            }
            if (g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison2)) {
                return 1;
            }
        }
    }
    return 0;
}

THUMB int status::PartyStatus::destroyPoisonForMantan(status::UseActionParam* param)
{
    status::HaveAction::setTownMode();
    g_Party.setBattleMode();
    int count = g_Party.getCount();

    int i;
    for (i = count - 1; i >= 0; i--) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() != 0) continue;
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.haveAction_.isAction(0x7E) == 0) continue;
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.getMp() < status::UseAction::getUseMp(0x7E)) continue;
        param->actorCharacterStatus_ = g_Party.getPlayerStatus(i);
        break;
    }

    if (param->actorCharacterStatus_ == 0) {
        return 0;
    }
    param->setActionIndex(0x7E);

    for (int j = 0; j < count; j++) {
        if (g_Party.getPlayerStatus(j)->haveStatusInfo_.isDeath() == 0) {
            if (g_Party.getPlayerStatus(j)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison)
                || g_Party.getPlayerStatus(j)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusPoison2)) {
                param->targetCount_ = 1;
                param->targetCharacterStatus_[0] = g_Party.getPlayerStatus(j);
                break;
            }
        }
    }

    status::UseAction::execUse(param);
    return 1;
}

THUMB int status::PartyStatus::isRecoveryForMantan()
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0) {
            status::PlayerStatus* a = g_Party.getPlayerStatus(i);
            status::PlayerStatus* b = g_Party.getPlayerStatus(i);
            if (b->haveStatusInfo_.getHpMax() != a->haveStatusInfo_.getHp()) {
                return 1;
            }
        }
    }
    return 0;
}

THUMB int status::PartyStatus::recoveryForMantan(status::UseActionParam* param)
{
    int casterC4 = -1, valC4 = -1;
    int casterC5 = -1, valC5 = -1;
    int casterC6 = -1, valC6 = -1;
    int casterC7 = -1;
    int valueC4[12]; int validC4[12];
    int valueC5[12]; int validC5[12];
    int valueC6[12]; int validC6[12];
    int valueC7[12]; int validC7[12];
    int groupTargets[12] = {-1};

    for (int k0 = 0; k0 < 12; k0++) groupTargets[k0] = -1;
    for (int k1 = 0; k1 < 12; k1++) valueC4[k1] = 0;
    for (int k2 = 0; k2 < 12; k2++) validC4[k2] = 0;
    for (int k3 = 0; k3 < 12; k3++) valueC5[k3] = 0;
    for (int k4 = 0; k4 < 12; k4++) validC5[k4] = 0;
    for (int k5 = 0; k5 < 12; k5++) valueC6[k5] = 0;
    for (int k6 = 0; k6 < 12; k6++) validC6[k6] = 0;
    for (int k7 = 0; k7 < 12; k7++) valueC7[k7] = 0;
    for (int k8 = 0; k8 < 12; k8++) validC7[k8] = 0;

    g_Party.setBattleMode();
    int count = g_Party.getCount();
    int i;

    for (i = count - 1; i >= 0; i--) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() != 0) continue;
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.haveAction_.isAction(0x7A) == 0) continue;
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.getMp() < status::UseAction::getUseMp(0x7A)) continue;
        valC4 = calcRecoveryValue(0x7A, valueC4, validC4);
        casterC4 = i;
        break;
    }
    for (i = count - 1; i >= 0; i--) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() != 0) continue;
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.haveAction_.isAction(0x7B) == 0) continue;
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.getMp() < status::UseAction::getUseMp(0x7B)) continue;
        valC5 = calcRecoveryValue(0x7B, valueC5, validC5);
        casterC5 = i;
        break;
    }
    for (i = count - 1; i >= 0; i--) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() != 0) continue;
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.haveAction_.isAction(0x7C) == 0) continue;
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.getMp() < status::UseAction::getUseMp(0x7C)) continue;
        valC6 = calcRecoveryValue(0x7C, valueC6, validC6);
        casterC6 = i;
        break;
    }
    for (i = count - 1; i >= 0; i--) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() != 0) continue;
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.haveAction_.isAction(0x7D) == 0) continue;
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.getMp() < status::UseAction::getUseMp(0x7D)) continue;
        calcRecoveryValue(0x7D, valueC7, validC7);
        getBehomalaTargetIndex(groupTargets);
        casterC7 = i;
        break;
    }

    int bestVal = -1;
    int bestTie = -1;
    int selAction = 0;
    int selCaster = -1;
    int selTarget = -1;

    for (int k = 0; k < count; k++) {
        if (validC4[k] != 0 && valueC4[k] > bestVal) {
            selAction = 0x7A; bestVal = valueC4[k]; bestTie = validC4[k]; selCaster = casterC4; selTarget = valC4;
        }
    }
    for (int m = 0; m < count; m++) {
        if (valueC5[m] != 0 && valueC5[m] > bestVal) {
            bestVal = valueC5[m]; selCaster = casterC5; bestTie = validC5[m]; selAction = 0x7B; selTarget = valC5;
        }
    }
    for (int o = 0; o < count; o++) {
        if (validC6[o] != 0 && valueC6[o] > bestVal) {
            selAction = 0x7C; bestVal = valueC6[o]; bestTie = validC6[o]; selCaster = casterC6; selTarget = valC6;
        }
    }
    for (int q = 0; q < count; q++) {
        if (valueC7[q] != 0) {
            if (valueC7[q] > bestVal) {
                selAction = 0x7D; bestVal = valueC7[q]; selCaster = casterC7;
            } else if (bestVal == valueC7[q] && validC7[q] > bestTie) {
                selAction = 0x7D; bestVal = valueC7[q]; selCaster = casterC7;
            }
        }
    }

    if (selCaster == -1) {
        return 0;
    }

    param->setActionIndex(selAction);
    param->actorCharacterStatus_ = g_Party.getPlayerStatus(selCaster);
    if (selAction != 0x7D) {
        param->targetCount_ = 1;
        param->targetCharacterStatus_[0] = g_Party.getPlayerStatus(selTarget);
    } else {
        int n = 0;
        for (int idx = 0; idx < 12; idx++) {
            if (groupTargets[idx] != -1) {
                param->targetCharacterStatus_[n] = g_Party.getPlayerStatus(idx);
                n++;
            }
        }
        param->targetCount_ = n;
    }
    status::UseAction::execUse(param);
    return 1;
}

THUMB int status::PartyStatus::calcRecoveryValue(int actionIndex, int* valueBMax, int* valueCMax)
{
    int valueA[12];
    int valueB[12];
    int valueC[12];

    for (int i = 0; i < 12; i++) valueA[i] = 0;
    for (int j = 0; j < 12; j++) valueB[j] = 0;
    for (int k = 0; k < 12; k++) valueC[k] = 0;

    calcRecoveryLocal(actionIndex, valueA, valueB, valueC);
    g_Party.setBattleMode();
    return calcRecoveryLocalMax(g_Party.getCount(), valueA, valueB, valueC, valueBMax, valueCMax);
}

THUMB void status::PartyStatus::calcRecoveryLocal(int action, int* missingHp, int* healEfficiency, int* efficiencyPerMp)
{
    g_Party.setBattleMode();
    int memberCount = g_Party.getCount();
    int i = 0;
    if (memberCount > 0) {
        int* pHealEfficiency = healEfficiency;
        int* pEff = efficiencyPerMp;
        do {
            if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0) {
                status::PlayerStatus* member = g_Party.getPlayerStatus(i);
                int memberHpMax = g_Party.getPlayerStatus(i)->haveStatusInfo_.getHpMax();
                if (memberHpMax != member->haveStatusInfo_.getHp()) {
                    status::PlayerStatus* target = g_Party.getPlayerStatus(i);
                    status::PlayerStatus* target2 = g_Party.getPlayerStatus(i);
                    int hp = target->haveStatusInfo_.getHp();
                    *missingHp = target2->haveStatusInfo_.getHpMax() - hp;
                    *pHealEfficiency = status::UseAction::getEffectValueForAvarage(action) * 100 / *missingHp;
                    if (action == 0x7C) *pHealEfficiency = 100;
                    if (*pHealEfficiency > 100) *pHealEfficiency = 100;
                    *pEff = *pHealEfficiency / status::UseAction::getUseMp(action);
                }
            }
            missingHp++; pHealEfficiency++; pEff++; i++;
        } while (i < memberCount);
    }
    if (action == 0x7D) {
        int totalEfficiency = 0;
        int j = 0;
        if (memberCount > 0) {
            int* pEffSum = healEfficiency;
            do {
                totalEfficiency += *pEffSum;
                j++; pEffSum++;
            } while (j < memberCount);
        }
        int k = 0;
        if (memberCount > 0) {
            do {
                if (*healEfficiency != 0) {
                    *healEfficiency = totalEfficiency;
                    *efficiencyPerMp = totalEfficiency / status::UseAction::getUseMp(action);
                    if (*healEfficiency > 100) *healEfficiency = 100;
                }
                k++; healEfficiency++; efficiencyPerMp++;
            } while (k < memberCount);
        }
    }
}

THUMB int status::PartyStatus::calcRecoveryLocalMax(int count, int* valid, int* value, int* tiebreak, int* valueMaxOut, int* tiebreakMaxOut)
{
    int bestIndex = -1;
    int bestValue = -1;
    int bestTiebreak = -1;
    for (int i = 0; i < count; i++) {
        if (*valid != 0) {
            int v = *value;
            if (v > bestValue) {
                bestTiebreak = *tiebreak;
                bestIndex = i;
                bestValue = v;
            }
            if (bestValue == v) {
                int t = *tiebreak;
                if (bestTiebreak < t) {
                    bestIndex = i;
                    bestValue = v;
                    bestTiebreak = t;
                }
            }
        }
        valid++; value++; tiebreak++;
    }
    valueMaxOut[bestIndex] = bestValue;
    tiebreakMaxOut[bestIndex] = bestTiebreak;
    return bestIndex;
}

THUMB void status::PartyStatus::getBehomalaTargetIndex(int* targetFlags)
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0) {
            status::PlayerStatus* member = g_Party.getPlayerStatus(i);
            int memberHpMax = g_Party.getPlayerStatus(i)->haveStatusInfo_.getHpMax();
            if (memberHpMax != member->haveStatusInfo_.getHp()) {
                *targetFlags = i;
            }
        }
        targetFlags++;
    }
}

THUMB int status::PartyStatus::isDemolition()
{
    int count = 0;
    g_Party.setBattleModeWithCarriage();
    int n = g_Party.getCount();
    for (int i = 0; i < n; i++) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_ == 2) {
            count++;
        }
    }
    if (data_020d4718.unk_04 == 1 && count == 0
        && g_Party.getPlayerStatusForPlayerIndex(1)->haveStatusInfo_.isDeath()) {
        return 1;
    }

    count = 0;
    for (int i = 0; i < n; i++) {
        if (status::StatusChange::status23_.isEnable() && g_Party.isInsideCarriage(i)) continue;
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()) continue;
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSpazz)) continue;
        if (g_Party.getPlayerStatus(i)->isGrowType()) {
            count++;
        }
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_ == 2) {
            count++;
        }
    }
    if (count == 0 && !unkfunc_dqv_02033c24()) {
        return 1;
    }

    count = 0;
    for (int i = 0; i < n; i++) {
        if (status::StatusChange::status23_.isEnable() && g_Party.isInsideCarriage(i)) continue;
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()) continue;
        if (g_Party.getPlayerStatus(i)->isGrowType()) {
            count++;
        }
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_ == 2) {
            count++;
        }
    }
    if (count == 0 && !unkfunc_dqv_02033c24()) {
        return 1;
    }
    return 0;
}

THUMB int status::PartyStatus::unkfunc_dqv_02033c24()
{
    g_Party.setBattleModeWithCarriage();
    int count = g_Party.getCount();
    if (count != 1) {
        return 0;
    }
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0
            && g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_ == 2) {
            return 1;
        }
    }
    return 0;
}

THUMB int status::PartyStatus::unkfunc_dqv_02033c78()
{
    g_Party.setBattleModeWithCarriage();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0
            && g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_ == 2) {
            return 1;
        }
    }
    return 0;
}

THUMB int status::PartyStatus::unkfunc_dqv_02033cc4()
{
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    int alive = 0;
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0) {
            alive++;
        }
    }
    if (alive == 0) {
        return 0;
    }
    return 1;
}

THUMB void status::PartyStatus::unkfunc_dqv_02033d08()
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath()) {
            CharacterInitRecord* record = CharacterInitData::get(g_Party.getPlayerStatus(i)->getCharaIndex());
            switch (record->getRevival()) {
            case 0:
                if (g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_ == 1 && data_020d4718.unk_04 == 1) {
                    g_Party.getPlayerStatus(i)->haveStatusInfo_.setHp(1);
                }
                break;
            case 1:
                g_Party.getPlayerStatus(i)->haveStatusInfo_.setHp(1);
                break;
            case 2:
                unsigned short hpMax = g_Party.getPlayerStatus(i)->haveStatusInfo_.getHpMax();
                g_Party.getPlayerStatus(i)->haveStatusInfo_.setHp(hpMax);
                unsigned short mpMax = g_Party.getPlayerStatus(i)->haveStatusInfo_.getMpMax();
                g_Party.getPlayerStatus(i)->haveStatusInfo_.setMp(mpMax);
                break;
            }
        }
    }
}

THUMB status::PlayerStatus* status::PartyStatus::unkfunc_dqv_02033e08()
{
    g_Party.setMemberShiftMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.playerIndex_ == 1) {
            return g_Party.getPlayerStatus(i);
        }
    }
    return g_Party.getPlayerStatus(0);
}

THUMB int status::PartyStatus::getLevelupPlayer()
{
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.isLevelup()) {
            return i;
        }
    }
    return -1;
}

THUMB void status::PartyStatus::allRecovery()
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        g_Party.getPlayerStatus(i)->haveStatusInfo_.recovery();
    }
}

THUMB void unkfunc_dqv_02033ec4()
{
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        bool alive = status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0 ? true : false;
        if (alive) {
            status::g_Party.getPlayerStatus(i)->haveStatusInfo_.recovery();
        }
    }
}

THUMB void status::PartyStatus::startBattle()
{
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        g_Party.getPlayerStatus(i)->haveBattleStatus_.startBattle();
    }
}

THUMB void status::PartyStatus::execOfRoundInCarriage()
{
    g_Party.setBattleModeWithCarriage();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.isOutsideCarriage(i) == 0) {
            g_Party.getPlayerStatus(i)->execOfRound();
        }
    }
}

THUMB int status::PartyStatus::giveItem(int itemIndex)
{
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0) {
            if (g_Party.getPlayerStatus(i)->haveStatusInfo_.haveItem_.isSpace()) {
                g_Party.getPlayerStatus(i)->haveStatusInfo_.haveItem_.add(itemIndex);
                return i;
            }
        }
    }
    g_Party.haveItemSack_.add(itemIndex);
    return -1;
}

THUMB int status::PartyStatus::getLeaderIndex()
{
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0 && g_Party.isOutsideCarriage(i)) {
            return i;
        }
    }
    return -1;
}

THUMB void status::PartyStatus::reflectBattleExp()
{
    if (status::BaseAction::doubleFlag_ != 0) {
        g_Party.battleExp_ = g_Party.getBattleExp() << 1;
    }
    g_Party.setPlayerMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0
            && g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_.type_ != 3) {
            int exp = g_Party.getBattleExp();
            g_Party.getPlayerStatus(i)->haveStatusInfo_.addExp(exp);
        }
    }
}

THUMB int unkfunc_dqv_020340c0()
{
    int count = 0;
    status::g_Party.setPlayerMode();
    int n = status::g_Party.getCount();
    for (int i = 0; i < n; i++) {
        if (status::g_Party.isInsideCarriage(i) == 0
            && status::g_Party.getPlayerStatus(i)->isGrowType()
            && status::g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0) {
            count++;
        }
    }
    return count;
}

THUMB int status::PartyStatus::getAliveCountOutsideCarriagePlayerOnly()
{
    if (unkfunc_dqv_02033c24()) {
        return 1;
    }
    int count = 0;
    g_Party.setPlayerMode();
    int n = g_Party.getCount();
    for (int i = 0; i < n; i++) {
        if (g_Party.isInsideCarriage(i) == 0 && g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0) {
            count++;
        }
    }
    return count;
}

THUMB int status::PartyStatus::unkfunc_dqv_02034184()
{
    int count = 0;
    if (unkfunc_dqv_02033c24()) {
        return 1;
    }
    if (unkfunc_dqv_02033c78()) {
        return 1;
    }
    g_Party.setPlayerMode();
    int n = g_Party.getCount();
    for (int i = 0; i < n; i++) {
        if (g_Party.isInsideCarriage(i) == 0
            && g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0
            && g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSpazz) == 0) {
            count++;
        }
    }
    return count;
}

THUMB void status::PartyStatus::forceReorder()
{
    if (g_Stage.isBashaEnter() == 0) {
        return;
    }
    int order[4];
    for (int k = 0; k < 4; k++) {
        order[k] = -1;
    }
    int j = 0;
    g_Party.setMemberShiftMode();
    int count = g_Party.getCount();
    int i = 0;
    if (count > 0) {
        int* p = order;
        do {
            if (g_Party.getPlayerStatus(i)->haveStatusInfo_.isDeath() == 0
                && g_Party.getPlayerStatus(i)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusSpazz) == 0) {
                *p++ = i;
                j++;
                if (j >= 4) {
                    break;
                }
            }
            i++;
        } while (i < count);
    }
    g_Party.reorder(order[0], order[1], order[2], order[3]);
}

THUMB void unkfunc_dqv_02034284(int any)
{
    PlayerCarriageData::load();
    status::g_Party.unkfunc_dqv_0200c004();
    int outCount = status::g_Party.getCarriageOutCount();
    unsigned int num = PlayerCarriageData::s_table.count_;
    for (unsigned int n = 0; n < num; n++) {
        PlayerCarriageRecord* record = PlayerCarriageData::get(n);
        if (any == 0) {
            if (data_0209d6cc.mapNo_ != record->mapNo_) {
                continue;
            }
            if (!record->isEnabled()) {
                break;
            }
        }
        if (!record->isAlways() && data_020d46f8[0] == 1) {
            int walking = 0;
            for (int i = 0; i < outCount; i++) {
                if (i == status::g_Party.getSortIndex(1)) continue;
                status::HaveStatus* status = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_.haveStatus_;
                int type = status->type_;
                if (type == 3 || type == 4 || type == 5) continue;
                if (status->getHp() == 0) continue;
                walking = 1;
                break;
            }
            if (walking == 1) {
                break;
            }
        }

        int hidden = TownPlayerManager::getSingleton()->partyDraw_.isNoMemberShown();
        int members[10] = {-1};
        for (int k0 = 0; k0 < 10; k0++) members[k0] = -1;
        int order[4] = {-1};
        for (int k1 = 0; k1 < 4; k1++) order[k1] = -1;
        int players[10] = {-1};
        for (int k2 = 0; k2 < 10; k2++) players[k2] = -1;
        int others[10] = {-1};
        for (int k3 = 0; k3 < 10; k3++) others[k3] = -1;
        int alive[10] = {-1};
        for (int k4 = 0; k4 < 10; k4++) alive[k4] = -1;
        int dead[10] = {-1};
        for (int k5 = 0; k5 < 10; k5++) dead[k5] = -1;

        int count = status::g_Party.getCount();
        int memberCount = 0;
        int playerCount = 0;
        int otherCount = 0;
        int keep = 0;
        int aliveCount = 0;
        int deadCount = 0;
        if (data_02096a1c[0] == -1) {
            keep = 1;
        }
        for (int i = 0; i < count; i++) {
            status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
            if (info->haveStatus_.type_ == 5) {
                others[otherCount] = info->haveStatus_.playerIndex_;
                otherCount++;
            } else {
                players[playerCount] = info->haveStatus_.playerIndex_;
                playerCount++;
            }
            if (i < outCount && keep == 1) {
                data_02096a1c[i] = info->haveStatus_.playerIndex_;
            }
        }
        for (int m = 0; m < playerCount; m++) {
            if (players[m] == 1) {
                for (int s = m; s > 0; s--) {
                    players[s] = players[s - 1];
                }
                players[0] = 1;
                break;
            }
        }
        for (int a = 0; a < playerCount; a++) {
            if (status::g_Party.getPlayerStatusForPlayerIndex(players[a])->haveStatusInfo_.isDeath() == 1) {
                dead[deadCount] = players[a];
                deadCount++;
            } else {
                alive[aliveCount] = players[a];
                aliveCount++;
            }
        }
        for (int b = 0; b < otherCount; b++) {
            if (status::g_Party.getPlayerStatusForPlayerIndex(others[b])->haveStatusInfo_.isDeath() == 1) {
                dead[deadCount] = others[b];
                deadCount++;
            } else {
                alive[aliveCount] = others[b];
                aliveCount++;
            }
        }
        for (int c = 0; c < aliveCount; c++) {
            members[memberCount] = alive[c];
                memberCount++;
        }
        for (int d = 0; d < deadCount; d++) {
            members[memberCount] = dead[d];
                memberCount++;
        }
        for (int e = 0; e < outCount; e++) {
            order[e] = status::g_Party.getSortIndex(members[e]);
        }
        if (data_020d4718.unk_04 == 1 && data_0209d6cc.mapNo_ == 0x82) {
            order[0] = status::g_Party.getSortIndex(1);
            order[1] = status::g_Party.getSortIndex(0x10);
            order[2] = status::g_Party.getSortIndex(5);
            order[3] = -1;
        }
        status::g_Party.reorder(order[0], order[1], order[2], order[3]);
        cmn::GameManager::getSingleton()->resetParty();
        if (hidden == 1) {
            TownPlayerManager::getSingleton()->partyDraw_.setDrawPartyNone();
        }
        break;
    }
    PlayerCarriageData::unload();
}

// DQV's file had a function here that its linker removed: the template of its
// `int list[10] = {-1}` is the 40 bytes nothing reads at 0x0208DB98 (without it
// the file's other templates sort otherwise). Never called; listed in
// config/eur/dropped.txt.
THUMB void BasePartyStatus_dqvRemoved()
{
    int list[10] = {-1};
    status::g_Party.reorder(list[0], list[1], list[2], list[3]);
}

THUMB void unkfunc_dqv_02034660()
{
    for (int i = 0; i < 4; i++) {
        data_02096a1c[i] = -1;
    }
}

THUMB void unkfunc_dqv_02034674()
{
    if (data_02096a1c[0] != -1) {
        status::g_Party.unkfunc_dqv_0200c004();
        int order[4] = {-1};
        int k;
        for (k = 0; k < 4; k++) {
            order[k] = -1;
        }
        status::g_Party.getCount();
        int* p = order;
        int* src = data_02096a1c;
        for (k = 0; k < 4; k++) {
            if (*src != -1) {
                int index = status::g_Party.getSortIndex(*src);
                if (index != -1) {
                    *p++ = index;
                }
            }
            src++;
        }
        status::g_Party.reorder(order[0], order[1], order[2], order[3]);
        cmn::GameManager::getSingleton()->resetParty();
    }
    for (int i = 0; i < 4; i++) {
        data_02096a1c[i] = -1;
    }
}

THUMB void status::PartyStatus::unkfunc_dqv_0203470c()
{
    if (g_Party.unkfunc_dqv_0200c0f8()) {
        return;
    }
    g_Party.setBattleMode();
    int count = g_Party.getCount();
    for (int i = 0; i < count; i++) {
        int hpMax = g_Party.getPlayerStatus(i)->haveStatusInfo_.getHpMax();
        g_Party.getPlayerStatus(i)->haveStatusInfo_.setHp(hpMax);
    }
}

THUMB void unkfunc_dqv_0203475c(int reset)
{
    data_020d473c = 1;
    status::g_Party.setAllPlayerMode();
    int count = status::g_Party.getCount();
    int outCount = status::g_Party.getCarriageOutCount();
    int leader = 0;
    dss::clamp<int>(1, outCount, 4);
    for (int i = 0; i < count; i++) {
        status::HaveStatusInfo* info = &status::g_Party.getPlayerStatus(i)->haveStatusInfo_;
        int playerIndex = info->haveStatus_.playerIndex_;
        data_02096a40[i] = playerIndex;
        if (leader == 0 && info->isDeath() == 0) {
            leader = playerIndex;
        }
    }
    status::g_Party.setDisplayMode();
    int n = status::g_Party.getCount();
    for (int j = 0; j < n; j++) {
        data_02096a2c[j] = status::g_Party.getPlayerStatus(j)->haveStatusInfo_.haveStatus_.playerIndex_;
    }
    status::g_Party.unkfunc_dqv_0200bc68();
    status::g_Party.add(leader, 1);
    if (reset == 1) {
        cmn::GameManager::getSingleton()->resetParty();
    }
}

// DQV: the party kept by unkfunc_dqv_0203475c back, in its order. The first loop's
// counter is used again to count the members put into the order; nothing reads that
// count, and DQV keeps it (in memory) because it is the same variable
THUMB void unkfunc_dqv_02034818(int reset)
{
    int i = 0;
    data_020d473c = 0;
    status::g_Party.unkfunc_dqv_0200bc68();
    if (data_02096a40[0] != -1) {
        do {
            status::g_Party.add(data_02096a40[i], 1);
            i++;
            if (i > 9) {
                break;
            }
        } while (data_02096a40[i] != -1);
    }
    i = 0;
    status::g_Party.unkfunc_dqv_0200c004();
    int count = status::g_Party.getCount();
    int order[4] = {-1};
    for (int k = 0; k < 4; k++) {
        order[k] = -1;
    }
    for (int k = 0; k < 4; k++) {
        if (data_02096a2c[k] != -1) {
            for (int j = 0; j < count; j++) {
                status::PlayerStatus* player = status::g_Party.getPlayerStatus(j);
                if (player->haveStatusInfo_.haveStatus_.playerIndex_ == data_02096a2c[k]) {
                    order[i] = j;
                    i++;
                    break;
                }
            }
        }
    }
    status::g_Party.reorder(order[0], order[1], order[2], order[3]);
    if (reset == 1) {
        cmn::GameManager::getSingleton()->resetParty();
    }
    for (int a = 0; a < 10; a++) {
        data_02096a40[a] = -1;
    }
    for (int b = 0; b < 5; b++) {
        data_02096a2c[b] = -1;
    }
}

THUMB void unkfunc_dqv_02034924()
{
    status::g_Party.setBattleMode();
    int count = status::g_Party.getCount();
    for (int i = 0; i < count; i++) {
        status::g_Party.getPlayerStatus(i)->clearWalkDamage(1);
    }
}
