// Dragon Quest V: from DQIV-DECOMP's src/main/status/ActionDefence.cpp, reworked as DQV has it
#include "main/status/ActionDefence.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/Random.hpp"

THUMB status::ActionDefence::ActionDefence()
{
}

THUMB status::ActionDefence::~ActionDefence()
{
}

THUMB void status::ActionDefence::setup(int index, CharacterType type)
{
    unk00_ = 0;
    if (type == PLAYER) {
        setupPlayer();
        return;
    }
    setupMonster(index);
}

THUMB void status::ActionDefence::setupPlayer()
{
    characterType_ = PLAYER;
    io_ = 0;
    gira_ = 0;
    mera_ = 0;
    dein_ = 0;
    bagi_ = 0;
    hyado_ = 0;
    manusa_ = 0;
    rariho_ = 0;
    zaki_ = 0;
    nifram_ = 0;
    mahotora_ = 3;
    mahotone_ = 0;
    medapani_ = 0;
    rukani_ = 0;
    megante_ = 3;
    dragon_ = 0;
    metal_ = 0;
    zombi_ = 0;
    air_ = 0;
    slime_ = 0;
    poison_ = 0;
    rest_ = 0;
    antidance_ = 0;
    fire_ = 0;
    blizzard_ = 0;
    clap_ = 0;
    spazz_ = 0;
    army_ = 0;
    unk_26 = 0;
    unk_27 = 0;
}

THUMB void status::ActionDefence::setupMonster(int index)
{
    characterType_ = MONSTER;
    MonsterDataRecord* data = MonsterLevelData::get(index);
    signed char b;
    b = data->resist[1]; io_ = b & 3;
    b = data->resist[0]; gira_ = (b & 0xc0) >> 6;
    b = data->resist[0]; mera_ = (b & 0x30) >> 4;
    b = data->resist[1]; dein_ = (b & 0xc0) >> 6;
    b = data->resist[1]; bagi_ = (b & 0x30) >> 4;
    b = data->resist[1]; hyado_ = (b & 0xc) >> 2;
    b = data->resist[2]; manusa_ = b & 3;
    b = data->resist[7]; rariho_ = b & 3;
    b = data->resist[2]; zaki_ = (b & 0xc) >> 2;
    b = data->resist[2]; nifram_ = (b & 0x30) >> 4;
    b = data->resist[2]; mahotora_ = (b & 0xc0) >> 6;
    b = data->resist[3]; mahotone_ = b & 3;
    b = data->resist[3]; medapani_ = (b & 0xc) >> 2;
    b = data->resist[3]; rukani_ = (b & 0x30) >> 4;
    b = data->resist[3]; megante_ = (b & 0xc0) >> 6;
    b = data->resist[4]; dragon_ = b & 3;
    b = data->resist[4]; metal_ = (b & 0xc) >> 2;
    b = data->resist[4]; slime_ = (b & 0xc0) >> 6;
    b = data->resist[5]; poison_ = b & 3;
    b = data->resist[5]; rest_ = (b & 0x30) >> 4;
    b = data->resist[6]; zombi_ = (b & 0x30) >> 4;
    b = data->resist[6]; air_ = (b & 0xc) >> 2;
    b = data->resist[5]; antidance_ = (b & 0xc) >> 2;
    b = data->resist[4]; unk_28 = (b & 0x30) >> 4;
}

THUMB int status::ActionDefence::getEffect(int type, unsigned char value)
{
    int randomValue;
    int effectValue = 0;

    if (characterType_ == PLAYER && unk00_ != 0) {
        switch (value) {
        case 1:
            value = 0;
            break;
        case 2:
            value = 1;
            break;
        case 3:
            value = 2;
            break;
        case 4:
            value = 3;
            break;
        case 5:
            value = 4;
            break;
        case 6:
            value = 5;
            break;
        case 7:
            break;
        }
    }
    if (characterType_ == MONSTER && unk00_ != 0) {
        switch (type) {
        case 0:
        case 1:
        case 2:
            type = 1;
            break;
        case 3:
        case 4:
        case 5:
            type = 4;
            break;
        }
    }
    switch (type) {
    case 0:
        randomValue = dssrand::rand(1000);
        effectValue = 0;
        if (value == 0 && randomValue < 1000) effectValue = 1000;
        if (value == 1 && randomValue < 800) effectValue = 1000;
        if (value == 2 && randomValue < 330) effectValue = 1000;
        if (value == 3 && randomValue < 0) effectValue = 1000;
        break;
    case 1:
        randomValue = dssrand::rand(1000);
        effectValue = 0;
        if (value == 0 && randomValue < 1000) effectValue = 1000;
        if (value == 1 && randomValue < 1000) effectValue = 1000;
        if (value == 2 && randomValue < 660) effectValue = 1000;
        if (value == 3 && randomValue < 0) effectValue = 1000;
        break;
    case 2:
        randomValue = dssrand::rand(1000);
        effectValue = 0;
        if (value == 0 && randomValue < 1000) effectValue = 1000;
        if (value == 1 && randomValue < 750) effectValue = 1000;
        if (value == 2 && randomValue < 250) effectValue = 1000;
        if (value == 3 && randomValue < 100) effectValue = 1000;
        break;
    case 3:
        if (value == 0) effectValue = 1000;
        if (value == 1) effectValue = 800;
        if (value == 2) effectValue = 330;
        if (value == 3) effectValue = 0;
        break;
    case 4:
        if (value == 0) effectValue = 1000;
        if (value == 1) effectValue = 1000;
        if (value == 2) effectValue = 660;
        if (value == 3) effectValue = 0;
        break;
    case 5:
        if (value == 0) effectValue = 1000;
        if (value == 1) effectValue = 750;
        if (value == 2) effectValue = 250;
        if (value == 3) effectValue = 100;
        break;
    case 6:
        randomValue = dssrand::rand(1000);
        effectValue = 0;
        if (value == 0 && randomValue < 1000) effectValue = 1000;
        if (value == 1 && randomValue < 750) effectValue = 1000;
        if (value == 2 && randomValue < 660) effectValue = 1000;
        if (value == 3 && randomValue < 500) effectValue = 1000;
        if (value == 4 && randomValue < 330) effectValue = 1000;
        if (value == 5 && randomValue < 250) effectValue = 1000;
        if (value == 6 && randomValue < 100) effectValue = 1000;
        if (value == 7 && randomValue < 0) effectValue = 1000;
        break;
    }
    return effectValue;
}

THUMB int status::ActionDefence::exec(int kind, int type, int actionIndex)
{
    int result = 0;

    if (characterType_ == PLAYER && unk00_ != 0) {
        return 1000;
    }
    switch (kind) {
    case 2:
        result = getEffect(type, io_);
        break;
    case 1:
        result = getEffect(type, gira_);
        break;
    case 0:
        result = getEffect(type, mera_);
        break;
    case 5:
        result = getEffect(type, dein_);
        break;
    case 4:
        result = getEffect(type, bagi_);
        break;
    case 3:
        result = getEffect(type, hyado_);
        break;
    case 9:
        result = getEffect(type, manusa_);
        break;
    case 11:
        result = getEffect(type, rariho_);
        break;
    case 31:
        result = getEffect(type, zaki_);
        break;
    case 6:
        result = getEffect(type, nifram_);
        break;
    case 8:
        result = getEffect(type, mahotora_);
        break;
    case 13:
        result = getEffect(type, mahotone_);
        break;
    case 12:
        result = getEffect(type, medapani_);
        break;
    case 10:
        result = getEffect(type, rukani_);
        break;
    case 15:
        result = getEffect(type, unk_19);
        break;
    case 14:
        result = getEffect(type, megante_);
        break;
    case 32:
        result = getEffect(type, dragon_);
        break;
    case 7:
        result = getEffect(type, metal_);
        break;
    case 18:
        result = getEffect(type, slime_);
        break;
    case 19:
        result = getEffect(type, poison_);
        break;
    case 21:
        result = getEffect(type, rest_);
        break;
    case 16:
        result = getEffect(type, zombi_);
        break;
    case 17:
        result = getEffect(type, air_);
        break;
    case 20:
        result = getEffect(type, antidance_);
        break;
    case 22:
        result = 1000;
        break;
    case 23:
        result = 0;
        if (dssrand::rand(1000) < 500) result = 1000;
        break;
    case 24:
        result = 0;
        if (dssrand::rand(1000) < 250) result = 1000;
        break;
    case 25:
        result = 0;
        if (dssrand::rand(1000) < 166) result = 1000;
        break;
    case 26:
        result = 0;
        if (dssrand::rand(1000) < 125) result = 1000;
        break;
    case 27:
        result = 0;
        if (dssrand::rand(1000) < 750) result = 1000;
        break;
    case 28:
        result = 0;
        if (dssrand::rand(1000) < 375) result = 1000;
        break;
    case 29:
        result = 0;
        if (dssrand::rand(1000) < 625) result = 1000;
        break;
    case 30:
        break;
    }
    return result;
}

THUMB int status::ActionDefence::getEffectAI(int type, unsigned char value)
{
    int randomValue;
    int effectValue = 0;

    switch (type) {
    case 0:
        randomValue = dssrand::rand(1000);
        effectValue = 0;
        if (value == 0 && randomValue < 1000) effectValue = 1000;
        if (value == 1) effectValue = 800;
        if (value == 2) effectValue = 330;
        if (value == 3) effectValue = 0;
        break;
    case 1:
        dssrand::rand(1000);
        effectValue = 0;
        if (value == 0) effectValue = 1000;
        if (value == 1) effectValue = 1000;
        if (value == 2) effectValue = 660;
        if (value == 3) effectValue = 0;
        break;
    case 2:
        dssrand::rand(1000);
        effectValue = 0;
        if (value == 0) effectValue = 1000;
        if (value == 1) effectValue = 750;
        if (value == 2) effectValue = 250;
        if (value == 3) effectValue = 0;
        break;
    case 3:
        if (value == 0) effectValue = 1000;
        if (value == 1) effectValue = 800;
        if (value == 2) effectValue = 330;
        if (value == 3) effectValue = 0;
        break;
    case 4:
        if (value == 0) effectValue = 1000;
        if (value == 1) effectValue = 1000;
        if (value == 2) effectValue = 660;
        if (value == 3) effectValue = 0;
        break;
    case 5:
        if (value == 0) effectValue = 1000;
        if (value == 1) effectValue = 750;
        if (value == 2) effectValue = 250;
        if (value == 3) effectValue = 100;
        break;
    }
    return effectValue;
}

THUMB int status::ActionDefence::execAI(int kind, int type, int actionIndex)
{
    switch (kind) {
    case 2:
        return getEffectAI(type, io_);
    case 1:
        return getEffectAI(type, gira_);
    case 0:
        return getEffectAI(type, mera_);
    case 5:
        return getEffectAI(type, dein_);
    case 4:
        return getEffectAI(type, bagi_);
    case 3:
        return getEffectAI(type, hyado_);
    case 9:
        return getEffectAI(type, manusa_);
    case 11:
        return getEffectAI(type, rariho_);
    case 31:
        return getEffectAI(type, zaki_);
    case 6:
        return getEffectAI(type, nifram_);
    case 8:
        return getEffectAI(type, mahotora_);
    case 13:
        return getEffectAI(type, mahotone_);
    case 12:
        return getEffectAI(type, medapani_);
    case 10:
        return getEffectAI(type, rukani_);
    case 15:
        return getEffectAI(type, unk_19);
    case 14:
        return getEffectAI(type, megante_);
    case 32:
        return getEffectAI(type, dragon_);
    case 7:
        return getEffectAI(type, metal_);
    case 18:
        return getEffectAI(type, slime_);
    case 19:
        return getEffectAI(type, poison_);
    case 21:
        return getEffectAI(type, rest_);
    case 16:
        return getEffectAI(type, zombi_);
    case 17:
        return getEffectAI(type, air_);
    case 20:
        return getEffectAI(type, antidance_);
    case 22:
        return 1000;
    case 23:
        return 500;
    case 24:
        return 250;
    case 25:
        return 166;
    case 26:
        return 125;
    case 27:
        return 750;
    case 28:
        return 375;
    case 29:
        return 625;
    case 30:
        break;
    }
}

THUMB int status::ActionDefence::execAction(int actionIndex)
{
    int kind = ActionData::get(actionIndex)->defenceKind;
    int type = (signed char)((ActionData::get(actionIndex)->defence & 0x38) >> 3);
    if (characterType_ == PLAYER) {
        ActionData::get(actionIndex);
        return getEffect(6, (signed char)(ActionData::get(actionIndex)->defence & 7));
    }
    return exec(kind, type, actionIndex);
}

THUMB int status::ActionDefence::execActionAI(int actionIndex)
{
    int kind = ActionData::get(actionIndex)->defenceKind;
    int type = (signed char)((ActionData::get(actionIndex)->defence & 0x38) >> 3);
    if (characterType_ == PLAYER) {
        ActionData::get(actionIndex);
        return getEffect(6, (signed char)(ActionData::get(actionIndex)->defence & 7));
    }
    return execAI(kind, type, actionIndex);
}
