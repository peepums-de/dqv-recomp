// Dragon Quest V: where the battle monsters stand (DQV's own; DQIV placed them in
// BattleMonsterDraw2::setArrayPos). Two rows of 256 cells; each monster takes as many
// cells as it is wide; a monster that joins takes the free place nearer the middle.
#include "ov000/btl/BattleMonsterArray.hpp"
#include "main/btl/MonsterData.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/HaveEquipment.hpp"
#include "main/dss/DssUtils.hpp"

THUMB btl::BattleMonsterArray::BattleMonsterArray()
{
}

THUMB btl::BattleMonsterArray::~BattleMonsterArray()
{
}

THUMB void btl::BattleMonsterArray::reset()
{
    for (int i = 0; i < 12; i++) {
        back_.ctrl_[i] = 0xff;
    }
    for (int i = 0; i < 12; i++) {
        front_.ctrl_[i] = 0xff;
    }
}

THUMB void btl::BattleMonsterArray::setup(int* monsterIndex, int* monsterCount)
{
    reset();
    front_.count_ = 0;
    back_.count_ = 0;
    all_.count_ = 0;
    for (int i = 0; i < 12; i++) {
        front_.monster_[i] = 0;
    }
    for (int i = 0; i < 12; i++) {
        back_.monster_[i] = 0;
    }

    int ctrl = 0;
    for (int group = 0; group < 4; group++) {
        for (int j = 0; j < monsterCount[group]; j++) {
            if (!(char)(MonsterLevelData::get(monsterIndex[group])->flags28 & 1)) {
                front_.ctrl_[front_.count_] = ctrl;
                front_.group_[front_.count_] = group;
                front_.monster_[front_.count_] = monsterIndex[group];
                front_.count_++;
                all_.ctrl_[all_.count_] = ctrl;
            } else {
                back_.ctrl_[back_.count_] = ctrl;
                back_.group_[back_.count_] = group;
                back_.monster_[back_.count_] = monsterIndex[group];
                back_.count_++;
                all_.ctrl_[all_.count_] = ctrl;
            }
            all_.monster_[all_.count_] = monsterIndex[group];
            all_.group_[all_.count_] = group;
            all_.count_++;
            ctrl++;
        }
    }
    setArrayPos();
}

THUMB void btl::BattleMonsterArray::setArrayPos()
{
    signed char cells[256];

    front_.width_ = 0;
    for (int i = 0; i < 12; i++) {
        front_.pos_[i] = 0;
    }
    for (int i = 0; i < 256; i++) {
        front_.cells_[i] = -1;
    }
    for (int i = 0; i < front_.count_; i++) {
        int width = getMonsterWidthInt(front_.monster_[i]);
        front_.pos_[i] = front_.width_ + width / 2;
        for (int j = 0; j < width; j++) {
            front_.cells_[front_.width_++] = front_.ctrl_[i];
        }
    }

    back_.width_ = 0;
    for (int i = 0; i < 12; i++) {
        back_.pos_[i] = 0;
    }
    for (int i = 0; i < 256; i++) {
        back_.cells_[i] = -1;
    }
    for (int i = 0; i < back_.count_; i++) {
        int width = getMonsterWidthInt(back_.monster_[i]);
        back_.pos_[i] = back_.width_ + width / 2;
        for (int j = 0; j < width; j++) {
            back_.cells_[back_.width_++] = back_.ctrl_[i];
        }
    }

    for (int i = 0; i < front_.count_; i++) {
        int rest = 256 - front_.width_;
        front_.pos_[i] += (rest + 1) / 2;
        front_.pos_[i] -= 0x80;
    }
    for (int i = 0; i < back_.count_; i++) {
        int rest = 256 - back_.width_;
        back_.pos_[i] += (rest + 1) / 2;
        back_.pos_[i] -= 0x80;
    }

    int space = 0;
    for (int i = 0; i < 256; i++) {
        if (front_.cells_[i] == -1) {
            space++;
        }
    }
    for (int i = 0; i < 256; i++) {
        cells[i] = -1;
    }
    for (int i = 0, x = space / 2; i < 256; i++) {
        if (x >= 256) {
            break;
        }
        cells[x] = front_.cells_[i];
        x++;
    }
    for (int i = 0; i < 256; i++) {
        front_.cells_[i] = cells[i];
    }

    space = 0;
    for (int i = 0; i < 256; i++) {
        if (back_.cells_[i] == -1) {
            space++;
        }
    }
    for (int i = 0; i < 256; i++) {
        cells[i] = -1;
    }
    for (int i = 0, x = space / 2; i < 256; i++) {
        if (x >= 256) {
            break;
        }
        cells[x] = back_.cells_[i];
        x++;
    }
    for (int i = 0; i < 256; i++) {
        back_.cells_[i] = cells[i];
    }
}

THUMB int btl::BattleMonsterArray::getFrontIndex(int ctrl)
{
    for (int i = 0; i < 12; i++) {
        if (ctrl == front_.ctrl_[i]) {
            return i;
        }
    }
    return -1;
}

THUMB int btl::BattleMonsterArray::getBackIndex(int ctrl)
{
    for (int i = 0; i < 12; i++) {
        if (ctrl == back_.ctrl_[i]) {
            return i;
        }
    }
    return -1;
}

THUMB int btl::BattleMonsterArray::getFrontPos(int ctrl)
{
    return front_.pos_[getFrontIndex(ctrl)];
}

THUMB int btl::BattleMonsterArray::getBackPos(int ctrl)
{
    return back_.pos_[getBackIndex(ctrl)];
}

THUMB void btl::BattleMonsterArray::add(int ctrl, int group, int monsterIndex)
{
    if (!(char)(MonsterLevelData::get(monsterIndex)->flags28 & 1)) {
        int index = 0;
        for (int i = 0; i < 12; i++) {
            if (front_.ctrl_[i] == 0xff) {
                index = i;
                break;
            }
        }
        front_.ctrl_[index] = ctrl;
        front_.group_[index] = group;
        front_.monster_[index] = monsterIndex;

        int width = getMonsterWidthInt(monsterIndex);
        int right = searchRight(front_.cells_, width);
        int left = searchLeft(front_.cells_, width);
        int rightPos;
        int leftPos;
        leftPos = left - width / 2 - 0x80;
        rightPos = right + width / 2 - 0x80;
        if (status::HaveEquipment::getAbsoluteValue(rightPos) < status::HaveEquipment::getAbsoluteValue(leftPos)) {
            fill(front_.cells_, right, width, ctrl);
            front_.pos_[index] = rightPos;
        } else {
            fill(front_.cells_, left - width, width, ctrl);
            front_.pos_[index] = leftPos;
        }
    } else {
        int index = 0;
        for (int i = 0; i < 12; i++) {
            if (back_.ctrl_[i] == 0xff) {
                index = i;
                break;
            }
        }
        back_.ctrl_[index] = ctrl;
        back_.group_[index] = group;
        back_.monster_[index] = monsterIndex;

        int width = getMonsterWidthInt(monsterIndex);
        int right = searchRight(back_.cells_, width);
        int left = searchLeft(back_.cells_, width);
        int rightPos;
        int leftPos;
        leftPos = left - width / 2 - 0x80;
        rightPos = right + width / 2 - 0x80;
        if (status::HaveEquipment::getAbsoluteValue(rightPos) < status::HaveEquipment::getAbsoluteValue(leftPos)) {
            fill(back_.cells_, right, width, ctrl);
            back_.pos_[index] = rightPos;
        } else {
            fill(back_.cells_, left - width, width, ctrl);
            back_.pos_[index] = leftPos;
        }
    }
}

THUMB void btl::BattleMonsterArray::remove(int ctrl)
{
    for (int i = 0; i < 12; i++) {
        if (ctrl == front_.ctrl_[i]) {
            front_.ctrl_[i] = 0xff;
            front_.group_[i] = 0xff;
            front_.monster_[i] = 0xff;
            front_.pos_[i] = 0;
            for (int j = 0; j < 256; j++) {
                if (ctrl == front_.cells_[j]) {
                    front_.cells_[j] = -1;
                }
            }
            return;
        }
    }
    for (int i = 0; i < 12; i++) {
        if (ctrl == back_.ctrl_[i]) {
            back_.ctrl_[i] = 0xff;
            back_.group_[i] = 0xff;
            back_.monster_[i] = 0xff;
            back_.pos_[i] = 0;
            for (int j = 0; j < 256; j++) {
                if (ctrl == back_.cells_[j]) {
                    back_.cells_[j] = -1;
                }
            }
            return;
        }
    }
}

THUMB bool btl::BattleMonsterArray::isSpace(int monsterIndex)
{
    if (!(char)(MonsterLevelData::get(monsterIndex)->flags28 & 1)) {
        int width = getMonsterWidthInt(monsterIndex);
        int right = searchRight(front_.cells_, width);
        int left = searchLeft(front_.cells_, width);
        if (right == -1 && left == -1) {
            return false;
        }
    } else {
        int width = getMonsterWidthInt(monsterIndex);
        int right = searchRight(back_.cells_, width);
        int left = searchLeft(back_.cells_, width);
        if (right == -1 && left == -1) {
            return false;
        }
    }
    return true;
}

THUMB void btl::BattleMonsterArray::change(int ctrl, int newCtrl)
{
    for (int i = 0; i < 12; i++) {
        if (ctrl == front_.ctrl_[i]) {
            front_.ctrl_[i] = newCtrl;
            for (int j = 0; j < 256; j++) {
                if (ctrl == front_.cells_[j]) {
                    front_.cells_[j] = newCtrl;
                }
            }
            return;
        }
    }
    for (int i = 0; i < 12; i++) {
        if (ctrl == back_.ctrl_[i]) {
            back_.ctrl_[i] = newCtrl;
            for (int j = 0; j < 256; j++) {
                if (ctrl == back_.cells_[j]) {
                    back_.cells_[j] = newCtrl;
                }
            }
            return;
        }
    }
}

THUMB int btl::BattleMonsterArray::searchRight(signed char* cells, int width)
{
    for (int x = 0x80 - width / 2; x < 256; x++) {
        if ((unsigned char)cells[x] == 0xff) {
            bool space = true;
            for (int i = 0; i < width; i++) {
                if (cells[x + i] != -1) {
                    space = false;
                }
            }
            if (space) {
                return x;
            }
        }
    }
    return -1;
}

THUMB int btl::BattleMonsterArray::searchLeft(signed char* cells, int width)
{
    for (int x = width / 2 + 0x80; x > 0; x--) {
        if ((unsigned char)cells[x] == 0xff) {
            bool space = true;
            for (int i = 0; i < width; i++) {
                if (cells[x - i] != -1) {
                    space = false;
                }
            }
            if (space) {
                return x;
            }
        }
    }
    return -1;
}

THUMB void btl::BattleMonsterArray::fill(signed char* cells, int start, int width, int ctrl)
{
    for (int i = 0; i < width; i++) {
        cells[start + i] = ctrl;
    }
}
