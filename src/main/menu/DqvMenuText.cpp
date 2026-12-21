// Dragon Quest V: the names the status windows show (main 0x0201C364-0x0201C8E8,
// DQV's own; the file name is ours): a stat's, an item type's or effect's,
// a member's class and state. MenuCommonDraw.cpp's windows use them; the
// function names are ours, extern "C" as the callers declare them; the two text
// tables func_0201c364 and func_0201c5f4 are not understood yet.
#pragma ipa file
#include "main/status/HaveStatusInfo.hpp"
#include "main/status/MemberStore.hpp"
#include "main/status/UseItem.hpp"
#include "main/global/DqvGlobal.hpp"

// DqvPartyApi.cpp
extern "C" {
int getPartyMemberIndex(int member);
int func_0201cd30(int member);
int func_0201cd88(int member);
int isPartyMemberType(int member, int state);
int isPartyMemberInState(int member, int state);
status::HaveStatusInfo* getPartyMemberStatusInfo(int member);
MemberStore* getPartyMemberStore(int member);
}
// a member record's stats (main 0x02032A90-)

extern "C" THUMB int func_0201c364(int index)
{
    int texts[5] = { (int)0xe00000c8, (int)0xe00000c9, (int)0xe00000ca, (int)0xe00000cb, (int)0xe00000cc };
    return texts[index];
}

// a stat's name (getMemberStat's stat)
extern "C" THUMB int getStatName(int kind)
{
    if (kind == 0) {
        return 0xe0000019;
    }
    if (kind == 1) {
        return 0xe000001a;
    }
    if (kind == 2) {
        return 0xe000011c;
    }
    if (kind == 3) {
        return 0xe00000d9;
    }
    if (kind == 4) {
        return 0xe000011e;
    }
    if (kind == 5) {
        return 0xe00000da;
    }
    if (kind == 6) {
        return 0xe00000db;
    }
    if (kind == 8) {
        return 0xe00003dd;
    }
    if (kind == 10) {
        return 0xe00003de;
    }
    return 0;
}

// a member's stat: 0 attack, 1 defence, 2 strength, 3 agility, 4 protection,
// 5 wisdom, 6 luck, 7 HP, 8 max HP, 9 MP, 10 max MP, 11 level, 12 experience
// (current 1: with the battle's changes, party members only)
extern "C" THUMB int getMemberStat(int member, int stat, int current)
{
    status::HaveStatusInfo* info = 0;
    MemberStore* rec = 0;
    int list = data_020ef2f0.unk_10;
    int value = 0;
    if (list == 0) {
        info = getPartyMemberStatusInfo(member);
    } else {
        rec = getPartyMemberStore(member);
    }
    if (stat == 0) {
        if (current == 1) {
            return info->getAttack(1);
        }
        if (list == 0) {
            value = info->getAttack(0);
        } else {
            value = rec->getAttack();
        }
    }
    if (stat == 1) {
        if (current == 1) {
            return info->getDefence(1);
        }
        if (list == 0) {
            value = info->getDefence(0);
        } else {
            value = rec->getDefence();
        }
    }
    if (stat == 2) {
        if (current == 1) {
            return info->getStrength(1);
        }
        if (list == 0) {
            value = info->getStrength(0);
        } else {
            value = rec->getStrength();
        }
    }
    if (stat == 3) {
        if (current == 1) {
            return info->getAgility(1);
        }
        if (list == 0) {
            value = info->getAgility(0);
        } else {
            value = rec->getAgility();
        }
    }
    if (stat == 4) {
        if (current == 1) {
            return info->getProtection(1);
        }
        if (list == 0) {
            value = info->getProtection(0);
        } else {
            value = rec->getProtection();
        }
    }
    if (stat == 5) {
        if (current == 1) {
            return info->getWisdom(1);
        }
        if (list == 0) {
            value = info->getWisdom(0);
        } else {
            value = rec->getWisdom();
        }
    }
    if (stat == 6) {
        if (current == 1) {
            return info->getLuck(1);
        }
        if (list == 0) {
            value = info->getLuck(0);
        } else {
            value = rec->getLuck();
        }
    }
    if (stat == 7) {
        if (list == 0) {
            value = info->getHp();
        } else {
            value = rec->status_.hp_;
        }
    }
    if (stat == 8) {
        if (list == 0) {
            value = info->getHpMax();
        } else {
            value = rec->status_.hpMax_;
        }
    }
    if (stat == 9) {
        if (list == 0) {
            value = info->getMp();
        } else {
            value = rec->status_.mp_;
        }
    }
    if (stat == 10) {
        if (list == 0) {
            value = info->getMpMax();
        } else {
            value = rec->status_.mpMax_;
        }
    }
    if (stat == 11) {
        if (list == 0) {
            value = info->haveStatus_.level_;
        } else {
            value = rec->status_.level_;
        }
    }
    if (stat == 12) {
        if (list == 0) {
            value = info->getExp();
        } else {
            value = rec->status_.exp_;
        }
    }
    return value;
}

extern "C" THUMB int func_0201c5f4(int index)
{
    int texts[20] = {
        (int)0xc00002bd, (int)0xc00002be, (int)0xc00002bf, (int)0xc00002c0, (int)0xc00002c1,
        (int)0xc00002c2, (int)0xc00002c3, (int)0xc00002c4, (int)0xc00002c5, (int)0xc00002c6,
        (int)0xc00002c7, (int)0xc00002c8, (int)0xc00002c9, (int)0xc00002ca, (int)0xc00002cb,
        (int)0xc00002cc, (int)0xc00002cd, (int)0xc00002ce, (int)0xc00002cf, (int)0xc00002d0,
    };
    return texts[index];
}

// an item type's name
extern "C" THUMB int getItemTypeName(int item)
{
    int text = 0;
    int type = status::UseItem::unkfunc_dqv_02022960(item);
    switch (type) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        text = type + 0xe00000c8;
        break;
    case 5:
    case 6:
    case 8:
        text = 0xe00000cd;
        break;
    case 12:
        text = 0xe00000d2;
        break;
    case 7:
        text = 0xe00000cf;
        break;
    case 9:
    case 10:
        text = 0xe00000ce;
        break;
    case 11:
        text = 0xe00000d0;
        break;
    }
    return text;
}

// an item's effect's name
extern "C" THUMB int getItemEffectName(int item)
{
    int text = status::UseItem::unkfunc_dqv_02022fb8(item);
    if (text == 0) {
        switch (status::UseItem::unkfunc_dqv_02022fa4(item)) {
        case 0x19:
            text = 0xe0000019;
            break;
        case 0x1a:
            text = 0xe000001a;
            break;
        case 0xd9:
            text = 0xe00000d9;
            break;
        case 0xda:
            text = 0xe00000da;
            break;
        case 0xdb:
            text = 0xe00000db;
            break;
        }
    }
    return text;
}

// a member's class's name
extern "C" THUMB int getMemberClassName(int member)
{
    int text = func_0201cd30(member);
    int chara = getPartyMemberIndex(member);
    if (isPartyMemberType(member, 1) == 1) {
        switch (getPartyMemberStore(member)->charaIndex_) {
        case 0x3a:
        case 0x3b:
            text = 0xe000010b;
            break;
        case 0x52:
            text = 0xe000010c;
            break;
        default:
            text += 0x60000000;
            break;
        }
    } else {
        text -= 0x20000000;
        if (chara == 1) {
            if (data_020d432c.check(0x82) == 1) {
                text = 0xe00000fb;
            }
            if (data_020d432c.check(0x84) == 1) {
                text = 0xe00000fc;
            }
            if (data_020d432c.check(0xae) == 1) {
                text = 0xe00000fd;
            }
            if (data_020d432c.check(0xc0) == 1) {
                text = 0xe00000fe;
            }
            if ((data_020d432c.check(0x11b) == 1 && data_020d42ac.check(10) == 1) || data_020d432c.check(0x11c) == 1) {
                text = 0xe00000ff;
            }
            if (data_020d432c.check(0x167) == 1) {
                text = 0xe0000100;
            }
        }
        if (chara == 13) {
            if (data_020d432c.check(0x167) == 1) {
                text = 0xe0000109;
            }
        }
        if (chara == 9 || chara == 10 || (chara == 4 && data_020d432c.check(0xeb) == 1)) {
            text = 0xe0000103;
        }
    }
    return text;
}

// a member's state's name (0: none), another form for some members
extern "C" THUMB int getMemberStateName(int member)
{
    int text = 0;
    if (isPartyMemberInState(member, 1) == 1) {
        if (data_020d4718.unk_04 == 1) {
            text = 0xe000002c;
        } else {
            text = 0xe0000023;
        }
    } else if (isPartyMemberInState(member, 4) == 1) {
        text = 0xe000002a;
    } else if (isPartyMemberInState(member, 3) == 1) {
        text = 0xe0000027;
    } else if (isPartyMemberInState(member, 5) == 1 || isPartyMemberInState(member, 6) == 1) {
        text = 0xe000002b;
    }
    int other = 0;
    int job = func_0201cd88(member);
    if (job == 0x115) {
        other = 1;
    }
    if (job != 0x114 && job != 0x115) {
        if (unkfunc_dqv_0203f064(getPartyMemberIndex(member)) == 2) {
            other = 1;
        }
    }
    if (other) {
        if (text == 0xe000002c) {
            text = 0xe000002c + 10;
        }
        if (text == 0xe0000023) {
            text = 0xe0000023 + 10;
        }
        if (text == 0xe000002a) {
            text = 0xe000002a + 10;
        }
        if (text == 0xe0000027) {
            text = 0xe0000027 + 10;
        }
        if (text == 0xe000002b) {
            text = 0xe000002b + 10;
        }
    }
    return text;
}

