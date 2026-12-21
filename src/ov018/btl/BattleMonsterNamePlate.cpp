// Dragon Quest V: from DQIV-DECOMP's src/ov015/btl/BattleMonsterNamePlate.cpp, changed to DQV's
// (bigger entries; monsters whose record sets 0x28 bit 0 get their plate at rect[4], and when
// both kinds are shown the heights are lined up)
#pragma ipa file
#include "ov015/btl/BattleMonsterNamePlate.hpp"
#include "ov003/btl/BattleMonsterMask.hpp"
#include "ov003/status/MonsterPartyWithDraw.hpp"
#include "main/status/HaveEquipment.hpp"
#include "main/menu/MenuBase.hpp"
#include "main/text/TextAPI.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/menu/MenuPartsDraw.hpp"
#include "main/data/LevelData.hpp"

BattleMonsterNamePlate gBattleMonsterNamePlate;

THUMB BattleMonsterNamePlate& BattleMonsterNamePlate::getSingleton()
{
    return gBattleMonsterNamePlate;
}

THUMB void BattleMonsterNamePlate::init()
{
    addCount_ = 0;
    for (int i = 0; i < MonsterGroupMax; i++) {
        monsterData_[i].monster = 0;
        monsterData_[i].name = 0;
        monsterData_[i].num = 0;
        monsterData_[i].drawID = 0;
        monsterData_[i].group = 0;
        monsterData_[i].center = 0;
        monsterData_[i].leng = 0;
        monsterData_[i].height = 0;
        monsterData_[i].upper = 0;
        sortList_[i] = 0;
    }
}

THUMB void BattleMonsterNamePlate::setMonster()
{
    addCount_ = 0;
    for (int i = 0; i < MonsterGroupMax; i++) {
        monsterData_[i].name = -1;
        monsterData_[i].num = -1;
        monsterData_[i].center = -1;
        monsterData_[i].leng = -1;
        monsterData_[i].height = 0;
        monsterData_[i].drawID = -1;
        monsterData_[i].upper = 0;
    }
    int groupList[MonsterGroupMax] = {0, 0, 0, 0};
    for (int i = 0; i < g_monster.getCount(); i++) {
        if (g_monster.getMonsterStatus(i)->isBattleEnable()) {
            groupList[g_monster.getMonsterStatus(i)->characterGroup_]++;
        }
    }
    int groupCount = 0;
    for (int i = 0; i < MonsterGroupMax; i++) {
        if (groupList[i] > 0) {
            groupCount++;
        }
    }
    int group = 0;
    int someUpper = 0;
    int someLower = 0;
    for (; addCount_ < groupCount; group++) {
        int debug = 0;
        for (int monster = 0; monster < g_monster.getCount(); monster++) {
            if (group == g_monster.getMonsterGroup(monster) && g_monster.getMonsterStatus(monster)->isBattleEnable()) {
                debug++;
            }
        }
        if (debug > 0) {
            int monsterCount = seekMonster(group);
            if (monsterCount != -1) {
                setMonsterParameter(group, monsterCount);
                if (monsterData_[addCount_].upper != 0) {
                    someUpper = 1;
                }
                if (monsterData_[addCount_].upper == 0) {
                    someLower = 1;
                }
                addCount_++;
            }
        }
    }
    mixed_ = someUpper & someLower;
    sortPosition();
}

THUMB BattleMonsterNamePlate::Monster_DATA* BattleMonsterNamePlate::getMonsterData(int no)
{
    return &monsterData_[no];
}

THUMB int BattleMonsterNamePlate::seekMonster(int group)
{
    int monsterCount = g_monster.getCount();
    for (int i = 0; i < monsterCount; i++) {
        if (group == g_monster.getMonsterStatus(i)->characterGroup_ && g_monster.getMonsterStatus(i)->isBattleEnable()) {
            return i;
        }
    }
    return -1;
}

THUMB void BattleMonsterNamePlate::setMonsterParameter(int group, int monsterCount)
{
    char text[MAX_STRING_SIZE];
    int* rect = BattleMonsterMask::getSingleton()->getMonsterTouchRect(monsterCount);
    int no = g_monster.getMonsterStatus(monsterCount)->characterIndex_;
    monsterData_[addCount_].name = g_monster.getMonsterIndex(monsterCount);
    monsterData_[addCount_].monster = monsterCount;
    monsterData_[addCount_].num = 0;
    monsterData_[addCount_].group = rect[0];
    for (int i = 0; i < g_monster.getCount(); i++) {
        if (rect[0] == g_monster.getMonsterGroup(i) && g_monster.getMonsterStatus(i)->isBattleEnable()) {
            monsterData_[addCount_].num++;
        }
    }
    if (g_monster.getMonsterStatus(monsterCount)->haveStatusInfo_.statusChange_.isEnable(status::StatusChange::StatusMosyasu)) {
        TextAPI::getPlayerNamePlateTextImitation(text, g_monster.getMonsterStatus(monsterCount)->mosyasIndex_, monsterData_[addCount_].num);
    } else {
        TextAPI::getMonsterNamePlateTextImitation(text, monsterData_[addCount_].name, monsterData_[addCount_].num);
    }
    monsterData_[addCount_].leng = setNamePlateText(addCount_, text);
    monsterData_[addCount_].height = rect[2];
    monsterData_[addCount_].drawID = (addCount_ == 0) ? 1 : 2;
    signed char upper = MonsterLevelData::get(no)->flags28 & 1;
    if (upper) {
        monsterData_[addCount_].height = rect[4];
        monsterData_[addCount_].upper = 1;
    }
    monsterData_[addCount_].height = adjustPosition(monsterData_[addCount_].height, monsterData_[addCount_].upper);
    monsterData_[addCount_].center = getGroupCenter(group) + 2;
    adjustPlateCenter(monsterData_[addCount_], true);
}

THUMB short BattleMonsterNamePlate::getGroupCenter(int group)
{
    int* rect;
    int max = 0;
    int min = MAX_DISPLAY_SIZE_X;
    int maxCount = g_monster.getCount();
    for (int i = 0; i < maxCount; i++) {
        if (g_monster.getMonsterStatus(i)->isBattleEnable()) {
            rect = BattleMonsterMask::getSingleton()->getMonsterTouchRect(i);
            if (rect[0] == group) {
                if (rect[3] > max) {
                    max = rect[3];
                }
                if (rect[1] < min) {
                    min = rect[1];
                }
            }
        }
    }
    int leng = max - min;
    return min + (leng >> 1);
}

THUMB void BattleMonsterNamePlate::maxPriority(int group)
{
    monsterData_[group].drawID = 1;
    for (int i = 0; i < addCount_; i++) {
        if (i != group) {
            monsterData_[i].drawID = 2;
        }
    }
}

// DQV: the upper plates and the others meet at one height
THUMB void BattleMonsterNamePlate::alignHeight()
{
    short upperMax = 0;
    short lowerMin = 0x7fff;
    for (int i = 0; i < addCount_; i++) {
        if (monsterData_[i].upper != 0) {
            if (upperMax < monsterData_[i].height) {
                upperMax = monsterData_[i].height;
            }
        }
        if (monsterData_[i].upper == 0) {
            if (lowerMin > monsterData_[i].height) {
                lowerMin = monsterData_[i].height;
            }
        }
    }
    if (upperMax == lowerMin) {
        short height = upperMax - PLATE_SIZE;
        if (height < BLANK_SIZE) {
            height = upperMax;
        }
        for (int i = 0; i < addCount_; i++) {
            if (monsterData_[i].upper != 0 && upperMax == monsterData_[i].height) {
                monsterData_[i].height = height;
            }
        }
    }
    if (upperMax > lowerMin) {
        for (int i = 0; i < addCount_; i++) {
            if (monsterData_[i].upper != 0 && lowerMin < monsterData_[i].height) {
                monsterData_[i].height = lowerMin;
            }
            if (monsterData_[i].upper == 0 && upperMax > monsterData_[i].height) {
                monsterData_[i].height = upperMax;
            }
        }
    }
}

THUMB void BattleMonsterNamePlate::sortPosition()
{
    makeSortList();
    if (mixed_ != 0) {
        alignHeight();
    }
    for (int i = 0; i < addCount_; i++) {
        Monster_DATA& m_from = monsterData_[sortList_[i]];
        int move = true;
        int moreHight = true;
        while (move && moreHight) {
            move = false;
            moreHight = false;
            for (int j = 0; j < i; j++) {
                Monster_DATA& m_to = monsterData_[sortList_[j]];
                if (m_from.height > m_to.height) {
                    moreHight = true;
                } else if (changeHeight(m_from, m_to)) {
                    move = true;
                }
            }
        }
    }
}

THUMB void BattleMonsterNamePlate::makeSortList()
{
    int centerLengList[MonsterGroupMax] = {0x80};
    for (int i = 0; i < MonsterGroupMax; i++) {
        centerLengList[i] = 0x80;
    }
    int heightList[MonsterGroupMax] = {0x80};
    for (int i = 0; i < MonsterGroupMax; i++) {
        heightList[i] = 0x80;
    }
    int upperList[MonsterGroupMax] = {1};
    for (int i = 0; i < MonsterGroupMax; i++) {
        upperList[i] = 1;
    }
    for (int i = 0; i < addCount_; i++) {
        int centerLeng = status::HaveEquipment::getAbsoluteValue(MAX_DISPLAY_SIZE_Y - monsterData_[i].center);
        int height = monsterData_[i].height;
        int upper = monsterData_[i].upper;
        int thisNum = i;
        for (int j = 0; j < i; j++) {
            if (upperList[j] == 0 && upper != 0) {
                continue;
            }
            if (centerLengList[j] < centerLeng && (upperList[j] == 0 || upper != 0)) {
                continue;
            }
            if (centerLeng == centerLengList[j]) {
                if (heightList[j] > height) {
                    continue;
                }
                if (height == heightList[j] && upper != 0) {
                    continue;
                }
            }
            int temp = centerLengList[j];
            centerLengList[j] = centerLeng;
            centerLeng = temp;
            temp = heightList[j];
            heightList[j] = height;
            height = temp;
            int tempNum = sortList_[j];
            sortList_[j] = thisNum;
            thisNum = tempNum;
            temp = upperList[j];
            upperList[j] = upper;
            upper = temp;
        }
        centerLengList[i] = centerLeng;
        heightList[i] = height;
        upperList[i] = upper;
        sortList_[i] = thisNum;
    }
}

THUMB bool BattleMonsterNamePlate::changeHeight(Monster_DATA& m_from, Monster_DATA& m_to)
{
    if (m_from.height == m_to.height) {
        int leng = m_from.center - m_to.center;
        int interval = (m_from.leng >> 1) + (m_to.leng >> 1);
        if (interval > status::HaveEquipment::getAbsoluteValue(leng)) {
            int firstSride;
            if (leng < 0) {
                firstSride = -(m_from.leng >> 3);
            } else {
                firstSride = m_from.leng >> 3;
            }
            bool pumpUp = false;
            m_from.center += firstSride;
            leng = m_from.center - m_to.center;
            if ((interval >> 2) > interval - status::HaveEquipment::getAbsoluteValue(leng)) {
                int sride = interval - status::HaveEquipment::getAbsoluteValue(leng);
                if (leng < 0) {
                    m_from.center -= sride;
                } else {
                    m_from.center += sride;
                }
            } else {
                m_from.center -= firstSride;
                raisePlate(m_from);
                pumpUp = true;
            }
            adjustPlateCenter(m_from, pumpUp);
            return true;
        }
    }
    return false;
}

// DQV: an upper plate below its monster's top goes there, others a plate higher
THUMB void BattleMonsterNamePlate::raisePlate(Monster_DATA& monster)
{
    int* rect = BattleMonsterMask::getSingleton()->getMonsterTouchRect(monster.monster);
    short top = adjustPosition(rect[4], false);
    short height = adjustPosition(rect[2], false);
    if (monster.upper != 0 && monster.height >= top) {
        monster.height = height;
        return;
    }
    monster.height -= PLATE_SIZE;
}

THUMB void BattleMonsterNamePlate::adjustPlateCenter(Monster_DATA& monster, bool pumpUp)
{
    int subCenter = monster.center - (monster.leng >> 1);
    int addCenter = monster.center + (monster.leng >> 1);
    if (subCenter < CURSOR_BLANK) {
        monster.center -= subCenter - CURSOR_BLANK;
        if (!pumpUp) {
            monster.height -= PLATE_SIZE;
        }
    }
    if (addCenter > MAX_DISPLAY_SIZE_X) {
        monster.center -= addCenter - MAX_DISPLAY_SIZE_X;
        if (!pumpUp) {
            monster.height -= PLATE_SIZE;
        }
    }
    if (monster.height < 0) {
        monster.height += PLATE_SIZE;
    }
}

THUMB short BattleMonsterNamePlate::adjustPosition(short height, int upper)
{
    if (height < PLATE_SIZE + BLANK_SIZE) {
        return BLANK_SIZE;
    }
    short size = height - BLANK_SIZE;
    int rectSize = size / PLATE_SIZE;
    if (upper) {
        if (size % PLATE_SIZE >= PLATE_SIZE / 2) {
            rectSize++;
        }
    } else {
        if (size % PLATE_SIZE < PLATE_SIZE / 2) {
            rectSize--;
        }
    }
    return rectSize * PLATE_SIZE + BLANK_SIZE;
}
