// Dragon Quest V: from DQIV-DECOMP's src/main/status/StatusChange.cpp, rewritten as DQV's
// (51 kinds, six kept once for all characters as statics and reached through
// getStatusChangeOne; the action index is the StatusChangeOne's; a player's curses
// and poison go to and from the member store; the save keeps three static kinds;
// print names the kinds (DQV's debug names, Shift-JIS))
#include "main/status/StatusChange.hpp"
#include "main/status/MemberStore.hpp"
#include "main/data/LevelData.hpp"

// DQV's six statics, in their construction order. The file has no #pragma ipa
// file: these and the global below are laid out by mwcc's size sort (docs/DECOMP.md,
// "Object order"), and the save functions below reach them through the first
// record's address.
status::StatusChangeOne status::StatusChange::statusFizzleZone_;
status::StatusChangeOne status::StatusChange::status23_;
status::StatusChangeOne status::StatusChange::status2b_;
status::StatusChangeOne status::StatusChange::status2c_;
status::StatusChangeOne status::StatusChange::status2f_;
status::StatusChangeOne status::StatusChange::statusTimeStop_;
// DQV: a global int (1) that 0x02020784 and 0x0203adec read; defined after the six
// statics it is the small object their size sort needs for DQV's order
int data_02093f94 = 1;

THUMB status::StatusChange::StatusChange()
{
}

THUMB status::StatusChange::~StatusChange()
{
}

THUMB status::StatusChangeOne* status::StatusChange::getStatusChangeOne(Status status)
{
    if (status == StatusFizzleZone) {
        return &statusFizzleZone_;
    }
    if (status == 0x23) {
        return &status23_;
    }
    if (status == 0x2b) {
        return &status2b_;
    }
    if (status == 0x2c) {
        return &status2c_;
    }
    if (status == 0x2f) {
        return &status2f_;
    }
    StatusChangeOne* one = getTimeStop(status);
    if (one == 0) {
        one = &this->status_[status];
    }
    return one;
}

THUMB status::StatusChangeOne* status::StatusChange::getTimeStop(Status status)
{
    if (status == StatusTimeStop) {
        return &statusTimeStop_;
    }
    return 0;
}

THUMB void status::StatusChange::setup(int index)
{
    unkfunc_dqv_02012c98();
    if (g_MemberStore[index].isCurse1()) {
        setup2(StatusCurse4, 0);
    }
    if (g_MemberStore[index].isCurse2()) {
        setup2(StatusCurse5, 0);
    }
    if (g_MemberStore[index].isPoison()) {
        setup2(StatusPoison, 0);
    }
    if (g_MemberStore[index].isPoison2()) {
        setup2(StatusPoison2, 0);
    }
}

THUMB void status::StatusChange::store(int index)
{
    MemberStore* rec = &g_MemberStore[index];
    if (isEnable(StatusCurse4)) {
        rec->setCurse1(1);
    } else {
        rec->setCurse1(0);
    }
    if (isEnable(StatusCurse5)) {
        rec->setCurse2(1);
    } else {
        rec->setCurse2(0);
    }
    if (isEnable(StatusPoison)) {
        rec->setPoison(1);
    } else {
        rec->setPoison(0);
    }
    if (isEnable(StatusPoison2)) {
        rec->setPoison2(1);
    } else {
        rec->setPoison2(0);
    }
}

THUMB bool status::StatusChange::setup(int actionIndex, bool flag)
{
    Status status = (Status)ActionData::get(actionIndex)->canceltype;
    if (!canPerformAction(status)) {
        return 0;
    }
    getStatusChangeOne(status)->setup(status, actionIndex, flag);
    if (status == StatusRest) {
        getStatusChangeOne(status)->turn_ = 1;
        if (actionIndex == 0x195) {
            getStatusChangeOne(status)->turn_ = 2;
        }
    }
    if (status == StatusTame) {
        getStatusChangeOne(status)->turn_ = 2;
    }
    if (status == StatusAstoron) {
        getStatusChangeOne(status)->astron_ = 1;
    }
    if (status == StatusTimeStop) {
        getStatusChangeOne(status)->astron_ = 1;
    }
    checkValidAfter(status);
    return 1;
}

THUMB void status::StatusChange::unkfunc_dqv_02012c60(Status status)
{
    getStatusChangeOne(status)->cleanup();
}

THUMB void status::StatusChange::setup2(Status status, int flag)
{
    if (canPerformAction(status)) {
        getStatusChangeOne(status)->setup(status, 0, flag);
        checkValidAfter(status);
    }
}

THUMB void status::StatusChange::unkfunc_dqv_02012c98()
{
    for (int i = 0; i < StatusMax; i++) {
        if (i != 0x2f && i != 0x2c && i != 0x2b && i != 0x23 && i != StatusFizzleZone) {
            getStatusChangeOne((Status)i)->clear();
        }
    }
}

THUMB int status::StatusChange::canPerformAction(int status)
{
    if (isEnable(StatusAstoron) && !StatusChangeOne::isValidOnAstron(status)) {
        return 0;
    }
    if (isEnable(StatusSpazz) && !StatusChangeOne::isValidOnSpazz(status)) {
        return 0;
    }
    return 1;
}

THUMB void status::StatusChange::checkValidAfter(int status)
{
    if (isEnable(StatusSleep) && !StatusChangeOne::isAfterOnSleep(status)) {
        release(StatusSleep);
    }
    if (isEnable(StatusRest) && !StatusChangeOne::isAfterOnPath1(status)) {
        release(StatusRest);
    }
    if (isEnable(StatusConfusion) && !StatusChangeOne::isAfterOnConfuze(status)) {
        release(StatusConfusion);
    }
    if (isEnable(StatusTame) && !StatusChangeOne::unkfunc_dqv_020169e4(status)) {
        release(StatusTame);
    }
}

THUMB int status::StatusChange::isEnable(Status status)
{
    return getStatusChangeOne(status)->isEnable();
}

THUMB void status::StatusChange::setTurn(Status status, char turn)
{
    getStatusChangeOne(status)->turn_ = turn;
}

THUMB void status::StatusChange::unkfunc_dqv_02012d9c(Status status, char count)
{
    getStatusChangeOne(status)->count_ = count;
}

THUMB int status::StatusChange::unkfunc_dqv_02012da8(Status status)
{
    unsigned char count = getStatusChangeOne(status)->count_;
    return getStatusChangeOne(status)->turn_ - count;
}

THUMB void status::StatusChange::execStartOfTurn()
{
    for (int i = 0; i < StatusMax; i++) {
        getStatusChangeOne((Status)i)->execStartOfTurn();
        if (getStatusChangeOne((Status)i)->isCancel()) {
            getStatusChangeOne((Status)i)->setEnable(0);
            getStatusChangeOne((Status)i)->setRelease(1);
        }
    }
}

THUMB void status::StatusChange::execEndOfTurn()
{
    for (int i = 0; i < StatusMax; i++) {
        getStatusChangeOne((Status)i)->execEndOfTurn();
        if (getStatusChangeOne((Status)i)->isCancel()) {
            getStatusChangeOne((Status)i)->setEnable(0);
            getStatusChangeOne((Status)i)->setRelease(1);
        }
    }
}

THUMB void status::StatusChange::execEndOfRound()
{
    for (int i = 0; i < StatusMax; i++) {
        if (!getTimeStop((Status)i)) {
            getStatusChangeOne((Status)i)->execEndOfRound();
            if (getStatusChangeOne((Status)i)->isCancel()) {
                getStatusChangeOne((Status)i)->setEnable(0);
                getStatusChangeOne((Status)i)->setRelease(1);
            }
        }
    }
}

THUMB void status::StatusChange::unkfunc_dqv_02012eb4()
{
    for (int i = 0; i < StatusMax; i++) {
        if (getTimeStop((Status)i)) {
            getStatusChangeOne((Status)i)->execEndOfRound();
            if (getStatusChangeOne((Status)i)->isCancel()) {
                getStatusChangeOne((Status)i)->setEnable(0);
            }
        }
    }
}

THUMB void status::StatusChange::execEndOfBattle()
{
    for (int i = 0; i < StatusMax; i++) {
        if (i != StatusPoison && i != StatusPoison2 && i != StatusCurse4 && i != StatusCurse5 && i != 0x2f && i != 0x2c && i != 0x2b) {
            getStatusChangeOne((Status)i)->clear();
        }
    }
    statusFizzleZone_.clear();
    status23_.clear();
}

THUMB void status::StatusChange::unkfunc_dqv_02012f48()
{
    for (int i = 0; i < StatusMax; i++) {
        getStatusChangeOne((Status)i)->unkfunc_dqv_020168bc();
        if (getStatusChangeOne((Status)i)->isCancel()) {
            getStatusChangeOne((Status)i)->setEnable(0);
            getStatusChangeOne((Status)i)->setRelease(1);
        }
    }
}

THUMB int status::StatusChange::isRelease()
{
    for (int i = 0; i < StatusMax; i++) {
        if (getStatusChangeOne((Status)i)->isRelease()) {
            return i;
        }
    }
    return 0;
}

THUMB int status::StatusChange::getExecMessage1(Status status)
{
    if (getStatusChangeOne(status)->isRelease()) {
        return 1;
    }
    return 0;
}

THUMB void status::StatusChange::release(Status status)
{
    getStatusChangeOne(status)->clear();
}

THUMB int status::StatusChange::getActionIndex(Status status)
{
    return getStatusChangeOne(status)->actionIndex_;
}

THUMB int status::StatusChange::getExecMessage(Status status)
{
    return getStatusChangeOne(status)->getExecMessage();
}

THUMB int status::StatusChange::getResultMessage1(Status status)
{
    return getStatusChangeOne(status)->getResultMessage();
}

THUMB int status::StatusChange::getResultMessage2(Status status, CharacterType type)
{
    if (getStatusChangeOne(status)->isEnable()) {
        if (type == PLAYER) {
            return getStatusChangeOne(status)->getResultPlayerMessage();
        }
        if (type == MONSTER) {
            return getStatusChangeOne(status)->getResultMonsterMessage();
        }
    }
    return 0;
}

THUMB int status::StatusChange::getResultMessage3(Status status, CharacterType type)
{
    if (type == PLAYER) {
        return getStatusChangeOne(status)->getResultPlayerMessage();
    }
    if (type == MONSTER) {
        return getStatusChangeOne(status)->getResultMonsterMessage();
    }
    return 0;
}

THUMB int status::StatusChange::getAgainEnableMessage(Status status)
{
    return getStatusChangeOne(status)->getAgainEnableMessage();
}

THUMB int status::StatusChange::getAgainDisableMessage(Status status)
{
    return getStatusChangeOne(status)->getAgainDisableMessage();
}

THUMB int status::StatusChange::getReleaseMessage()
{
    for (int i = 0; i < StatusMax; i++) {
        if (getStatusChangeOne((Status)i)->isRelease()) {
            getStatusChangeOne((Status)i)->setRelease(0);
            return getStatusChangeOne((Status)i)->getReleaseMessage();
        }
    }
    return 0;
}

THUMB int status::StatusChange::unkfunc_dqv_020130b4(Status status)
{
    return getStatusChangeOne(status)->getReleaseMessage();
}


THUMB void unkfunc_dqv_020130c0(unsigned short v)
{
    if (v) {
        status::StatusChange::status2b_.setup(0x2b, v >> 7, 1);
        status::StatusChange::status2b_.count_ = v & 0x7f;
    }
}

THUMB unsigned short unkfunc_dqv_020130e8()
{
    if (status::StatusChange::status2b_.isEnable()) {
        return (status::StatusChange::status2b_.actionIndex_ << 7) + status::StatusChange::status2b_.count_;
    }
    return 0;
}

THUMB void unkfunc_dqv_02013114(unsigned short v)
{
    if (v) {
        status::StatusChange::status2c_.setup(0x2c, v >> 7, 1);
        status::StatusChange::status2c_.count_ = v & 0x7f;
    }
}

THUMB unsigned short unkfunc_dqv_0201313c()
{
    if (status::StatusChange::status2c_.isEnable()) {
        return (status::StatusChange::status2c_.actionIndex_ << 7) + status::StatusChange::status2c_.count_;
    }
    return 0;
}

THUMB void unkfunc_dqv_0201316c(unsigned short v)
{
    if (v) {
        status::StatusChange::status2f_.setup(0x2f, v >> 7, 1);
        status::StatusChange::status2f_.count_ = v & 0x7f;
    }
}

THUMB unsigned short unkfunc_dqv_02013194()
{
    if (status::StatusChange::status2f_.isEnable()) {
        return (status::StatusChange::status2f_.actionIndex_ << 7) + status::StatusChange::status2f_.count_;
    }
    return 0;
}

THUMB void status::StatusChange::unkfunc_dqv_020131c0()
{
    status23_.clear();
}

THUMB void status::StatusChange::print()
{
    printStatus(StatusBaikiruto, "\x83\x6f\x83\x43\x83\x4c\x83\x8b\x83\x67");     // バイキルト
    printStatus(StatusFubaha, "\x83\x74\x83\x6f\x81\x5b\x83\x6e");                 // フバーハ
    printStatus(StatusMahokanta, "\x83\x7d\x83\x7a\x83\x4a\x83\x93\x83\x5e");      // マホカンタ
    printStatus(StatusManusa, "\x83\x7d\x83\x6b\x81\x5b\x83\x54");                 // マヌーサ
    printStatus(StatusMahoton, "\x83\x7d\x83\x7a\x83\x67\x81\x5b\x83\x93");        // マホトーン
    printStatus(StatusMahokite, "\x83\x7d\x83\x7a\x83\x4c\x83\x65");               // マホキテ
    printStatus(StatusAstoron, "\x83\x41\x83\x58\x83\x67\x83\x8d\x83\x93");        // アストロン
    printStatus(StatusMosyasu, "\x83\x82\x83\x56\x83\x83\x83\x58");                // モシャス
    printStatus(StatusAgilityChange, "\x91\x66\x91\x81\x82\xb3\x95\xcf\x89\xbb");  // 素早さ変化
    printStatus(StatusDefenceChange, "\x8e\xe7\x94\xf5\x97\xcd\x95\xcf\x89\xbb");  // 守備力変化
    printStatus(StatusPoison, "\x93\xc5");                                         // 毒
    printStatus(StatusPoison2, "\x96\xd2\x93\xc5");                                // 猛毒
    printStatus(StatusSleep, "\x96\xb0\x82\xe8");                                  // 眠り
    printStatus(StatusSpazz, "\x96\x83\xe1\x83");                                  // 麻痺
    printStatus(StatusDefence, "\x96\x68\x8c\xe4");                                // 防御
    printStatus(StatusRest, "\x8b\x78\x82\xdd");                                   // 休み
    printStatus(StatusTame, "\x97\xad\x82\xdf");                                   // 溜め
    printStatus(StatusConfusion, "\x8d\xac\x97\x90");                              // 混乱
    printStatus(StatusDragoram, "\x83\x68\x83\x89\x83\x53\x83\x89\x83\x80");       // ドラゴラム
    printStatus(StatusTimeStop, "\x83\x5e\x83\x43\x83\x80\x83\x58\x83\x67\x83\x62\x83\x76");  // タイムストップ
    printStatus(StatusBukiminaHikari, "\x82\xd4\x82\xab\x82\xdd\x82\xc8\x8c\xf5"); // ぶきみな光
    printStatus(StatusFizzleZone, "\x83\x74\x83\x42\x83\x59\x83\x8b\x83\x5d\x81\x5b\x83\x93");  // フィズルゾーン
    printStatus(StatusCurse1, "\x8e\xf4\x82\xa2\x82\x50");                         // 呪い１
    printStatus(StatusCurse2, "\x8e\xf4\x82\xa2\x82\x51");                         // 呪い２
    printStatus(StatusCurse3, "\x8e\xf4\x82\xa2\x82\x52");                         // 呪い３
    printStatus(StatusCurse4, "\x8e\xf4\x82\xa2\x82\x53");                         // 呪い４
    printStatus(StatusCurse5, "\x8e\xf4\x82\xa2\x82\x54");                         // 呪い５
}

THUMB void status::StatusChange::printStatus(Status status, const char* name)
{
}
