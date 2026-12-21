// Dragon Quest V: from DQIV-DECOMP's src/main/global/Global.cpp, changed to DQV's
// (Thumb): DQV's maps go by number (setMapName looks the name up), the fades take
// whether to set the screens' brightness, and the opening's scenes start here
#include "main/global/Global.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "main/dss/Pad.hpp"
#include "main/data/LevelData.hpp"
#include "main/status/StageStatus.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/encount/Encount.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/sound/Sound.hpp"
#include "main/effect/ScreenEffectManager.hpp"

#include "main/global/DqvSaveTargets.hpp"   // status::g_Party
namespace status {
    struct BattleResult;                        // (its header brings PartyStatus, another view of g_Party)
    extern BattleResult g_BattleResult;
}
extern ScreenEffectManager data_020c33b4;

DqvGlobal data_0209d6cc;
GlobalChangePart g_GlobalChangePart;
GlobalFade g_GlobalFade;
GlobalWaitPart g_GlobalWaitPart;
// (the field, the debug town, the first town: the previous file's data)
extern int data_02093e2c[3];
// (as characters, not string literals: those go to sections of their own, after the vtables)
static char s_battleMapName[8] = {'b', 't', 'l', 'd', 'a', '1'};
static char s_firstTownMapName[8] = {'m', 'b', 'o', 'u', 't'};

THUMB DqvGlobal::DqvGlobal()
{
    mapNo_ = data_02093e2c[2];
    dss::strcpy_s(nextMapName_, 32, s_firstTownMapName);
    dss::strcpy_s(battleMapName_, 32, s_battleMapName);
    arenaFlag_ = 0;
    partChangeFlag_ = 0;
    arenaMapNo_ = 0x2d2;
}

THUMB DqvGlobal::~DqvGlobal()
{
}

THUMB void DqvGlobal::initialize()
{
    unkfunc_dqv_0203e4b4(0);
    initializeStatus();
}

THUMB void DqvGlobal::startGame()
{
    g_GlobalChangePart.setNextPart(3);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalChangePart);
    fadeOutBlack(30, 1);
}

THUMB void DqvGlobal::startFirstTown()
{
    setMapName(data_02093e2c[2]);
    g_GlobalChangePart.setNextPart(4);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalChangePart);
    fadeOutBlack(30, 1);
}

THUMB void DqvGlobal::startDebugTown()
{
    setMapName(data_02093e2c[1]);
    g_GlobalChangePart.setNextPart(4);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalChangePart);
    fadeOutBlack(30, 1);
}

THUMB void DqvGlobal::startTown(int mapNo)
{
    setMapName(mapNo);
    g_GlobalChangePart.setNextPart(4);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalChangePart);
    fadeOutBlack(30, 1);
    partChangeFlag_ = 1;
    unkfunc_dqv_0200a254();
}

THUMB void DqvGlobal::startTown(const char* name)
{
    startTown(mapNoOf(name));
}

THUMB void DqvGlobal::unkfunc_dqv_02009c3c()
{
    setMapName(0);
    g_GlobalChangePart.setNextPart(7);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalChangePart);
    fadeOutBlack(30, 1);
    partChangeFlag_ = 1;
}

THUMB void DqvGlobal::unkfunc_dqv_02009c70()
{
    setMapName(0);
    g_GlobalChangePart.setNextPart(9);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalChangePart);
    fadeOutBlack(30, 1);
    partChangeFlag_ = 1;
    unk_048 = 1;
    g_cmnPartyInfo.unk_dqv_9c = 1;
}

THUMB void DqvGlobal::unkfunc_dqv_02009cac()
{
    setMapName(0);
    g_GlobalChangePart.setNextPart(10);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalChangePart);
    fadeOutBlack(30, 1);
    partChangeFlag_ = 1;
    unk_048 = 1;
    g_cmnPartyInfo.unk_dqv_9c = 1;
}

THUMB void DqvGlobal::unkfunc_dqv_02009ce8()
{
    setMapName(0);
    g_GlobalChangePart.setNextPart(8);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalChangePart);
    fadeOutBlack(30, 1);
    partChangeFlag_ = 1;
}

THUMB void DqvGlobal::unkfunc_dqv_02009d1c()
{
    setMapName(0);
    g_GlobalChangePart.setNextPart(22);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalChangePart);
    g_cmnPartyInfo.unk_dqv_9c = 1;
    fadeOutBlack(30, 1);
}

THUMB void DqvGlobal::setMinigame(int type)
{
    minigame_ = type;
}

THUMB int DqvGlobal::getMinigame()
{
    return minigame_;
}

THUMB void DqvGlobal::setOpeningScene(int scene)
{
    openingScene_ = scene;
}

THUMB int DqvGlobal::getOpeningScene()
{
    return openingScene_;
}

THUMB void DqvGlobal::setGameStatus(int status)
{
    gameStatus_ = status;
}

THUMB int DqvGlobal::getGameStatus()
{
    return gameStatus_;
}

THUMB void DqvGlobal::setRanarutaFlag(int flag)
{
    ranarutaFlag_ = flag;
}

THUMB int DqvGlobal::getRanarutaFlag()
{
    return ranarutaFlag_;
}

THUMB char* DqvGlobal::getMapName()
{
    return nextMapName_;
}

THUMB void DqvGlobal::setMapName(int mapNo)
{
    char temp[32];
    prevMapNo_ = mapNo_;
    mapNo_ = mapNo;
    getMapNameOf(temp, mapNo);
    dss::strcpy_s(prevMapName_, 0x20, nextMapName_);
    dss::strcpy_s(nextMapName_, 0x20, temp);
}

THUMB void DqvGlobal::getMapNameOf(char* dst, int mapNo)
{
    dss::strcpy_s(dst, 0x20, g_charaData.getFloorName(mapNo));
}

THUMB int DqvGlobal::mapNoOf(const char* name)
{
    char key[10] = {0};
    dss::strcpy(key, name);
    return g_charaData.getFloorMapNo(key);
}

THUMB bool DqvGlobal::isAreaChange()
{
    if (prevMapName_[0] == nextMapName_[0] && prevMapName_[1] == nextMapName_[1]) {
        return false;
    }
    return true;
}

THUMB int DqvGlobal::getFieldType()
{
    return fieldType_;
}

THUMB void DqvGlobal::startField()
{
    setMapName(data_02093e2c[0]);
    g_GlobalChangePart.setNextPart(6);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalChangePart);
    fadeOutBlack(30, 1);
    partChangeFlag_ = 1;
}

THUMB void DqvGlobal::acceptBattle()
{
    SoundManager::battlePlay(encount::Encount::getSingleton()->tile_.music_);
    cmn::PlayerManager::setLock(1);
    currentGamePart_ = g_GlobalDQ4.getPartId();
    g_GlobalChangePart.setNextPart(5);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalChangePart);
    partChangeFlag_ = 1;
    SoundManager::stopSeWithIndex(0x44c, 10);
    data_020c33b4.startEffect(4);
    fadeOutBlack(125, 1);
}

THUMB void DqvGlobal::directStartBattle()
{
    cmn::PlayerManager::setLock(1);
    SoundManager::battlePlay(10);
    currentGamePart_ = g_GlobalDQ4.getPartId();
    g_GlobalChangePart.setNextPart(5);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalChangePart);
    partChangeFlag_ = 1;
    fadeOutBlack(15, 1);
}

THUMB void DqvGlobal::endBattle(int wipeout)
{
    cmn::PlayerManager::setLock(0);
    if (arenaFlag_ != 0 && wipeout == 1) {
        data_020d43ac.clear();
        arenaFlag_ = 0;
        data_020a10f8.setExtraLinkTown(arenaMapNo_, &arenaPosition_, arenaDirection_);
        g_cmnPartyInfo.unk_100 = 0;
        data_020d4478.unkfunc_dqv_02031e58();
    } else if (wipeout == 0) {
        g_GlobalChangePart.setNextPart(currentGamePart_);
        g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalChangePart);
    } else {
        status::g_BattleResult.playerDemolitionMessage_ = 0;
        data_020d43ac.clear();
        if (!data_020d432c.check(0x140)) {
            data_020d42ac.clear();
        }
        data_020d4478.unkfunc_dqv_02032078();
        g_Stage.unkfunc_dqv_020398dc();
        data_020d4478.unkfunc_dqv_020324c4();
        status::g_Party.setGold(status::g_Party.gold_ / 2);
        status::g_Party.battleExp_ = 0;
        status::g_Party.battleGold_ = 0;
        status::g_Party.battleMonsterCount_ = 0;
        g_cmnPartyInfo.unkfunc_dqv_02015470();
        g_cmnPartyInfo.unk_100 = 0;
    }
    fadeOutBlack(30, 1);
}

THUMB void DqvGlobal::setArenaReturn(int mapNo, const dss::Fix32Vector3& pos, short direction)
{
    arenaMapNo_ = mapNo;
    arenaPosition_ = pos;
    arenaDirection_ = direction;
    arenaFlag_ = 1;
}

THUMB void DqvGlobal::startTitle()
{
    setMapName(0x2cd);
    data_020d4718.unkfunc_dqv_020326dc(4);
    g_GlobalChangePart.setNextPart(11);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalChangePart);
    fadeOutBlack(30, 1);
    Sound::unkfunc_020559ec(10);
    partChangeFlag_ = 1;
    setOpeningScene(1);
}

THUMB void DqvGlobal::startStaffRoll()
{
    setMapName(0);
    data_020d4718.unkfunc_dqv_020326dc(4);
    g_GlobalChangePart.setNextPart(11);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalChangePart);
    fadeOutBlack(30, 1);
    Sound::unkfunc_020559ec(10);
    partChangeFlag_ = 1;
    setOpeningScene(0);
}

THUMB void DqvGlobal::startEndingPetals()
{
    setMapName(0);
    data_020d4718.unkfunc_dqv_020326dc(5);
    g_GlobalChangePart.setNextPart(11);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalChangePart);
    fadeOutBlack(30, 1);
    Sound::unkfunc_020559ec(10);
    partChangeFlag_ = 1;
    setOpeningScene(2);
}

THUMB void DqvGlobal::startTheEnd()
{
    setMapName(0);
    data_020d4718.unkfunc_dqv_020326dc(5);
    g_GlobalChangePart.setNextPart(11);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalChangePart);
    fadeOutBlack(30, 1);
    Sound::unkfunc_020559ec(10);
    partChangeFlag_ = 1;
    setOpeningScene(3);
}

THUMB void DqvGlobal::startLogo()
{
    g_GlobalChangePart.setNextPart(0);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalChangePart);
    fadeOutBlack(30, 1);
}

THUMB bool DqvGlobal::isNextPart(int part)
{
    if (part == g_GlobalDQ4.getNextPartId()) {
        return true;
    }
    return false;
}

THUMB void DqvGlobal::fadeOutBlack(int frames, int brightness)
{
    if (g_GlobalFade.isFadeOutBlack() == 0 && g_GlobalFade.isFadeOutWhite() == 0) {
        if (g_GlobalFade.isFadeInBlack() != 0) {
            g_GlobalGamePartManager.unkfunc_020582b8(&g_GlobalFade);
        }
        g_GlobalFade.fadeOutBlack(frames, brightness);
        g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalFade);
    }
}

THUMB void DqvGlobal::fadeOutWhite(int frames, int brightness)
{
    if (g_GlobalFade.isFadeOutWhite() == 0) {
        g_GlobalFade.fadeOutWhite(frames, brightness);
        g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalFade);
    }
}

THUMB void DqvGlobal::fadeInBlack(int frames)
{
    g_GlobalFade.fadeInBlack(frames);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalFade);
}

THUMB void DqvGlobal::fadeInWhite(int frames)
{
    g_GlobalFade.fadeInWhite(frames);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalFade);
}

THUMB void DqvGlobal::fadeIn(int frames)
{
    g_GlobalFade.fadeIn(frames);
    g_GlobalGamePartManager.unkfunc_02058294(&g_GlobalFade);
}

THUMB void DqvGlobal::updateMapType()
{
    prevMapType_ = mapType_;
    mapType_ = g_charaData.getFloorMapType(mapNo_);
}

THUMB void DqvGlobal::unkfunc_dqv_0200a254()
{
    if (unkfunc_dqv_02086e24()) {
        data_020d42ac.remove(5);
        data_020d432c.remove(0x70);
        data_020d432c.remove(0x3d);
    }
}

THUMB void DqvGlobal::unkfunc_dqv_0200a280()
{
    if (unkfunc_dqv_02086e24()) {
        data_020d432c.clear();
    }
}

THUMB int DqvGlobal::unkfunc_dqv_0200a298()
{
    if (unkfunc_dqv_02086e24()) {
        unkfunc_dqv_0204b5fc(1);
        return 1;
    }
    return 0;
}

THUMB void GlobalChangePart::update()
{
    if (g_GlobalFade.isFadeEnd()) {
        g_GlobalDQ4.setNextPartId(nextPart_);
        nextPart_ = 0x1A;
    }
}

THUMB int GlobalChangePart::isEnd()
{
    if (nextPart_ == 0x1A) {
        return true;
    }
    return false;
}

THUMB void GlobalChangePart::setNextPart(int part)
{
    nextPart_ = part;
}

THUMB GlobalFade::GlobalFade()
{
    state_ = FADE_NONE;
    brightness_ = 0;
    count_ = 0;
    frames_ = 0;
    setBrightness_ = 1;
    skipNext_ = 0;
}

THUMB void GlobalFade::update()
{
}

THUMB void GlobalFade::draw()
{
    count_++;
    count_ = dss::clamp<int>(count_, 0, frames_);
    brightness_ = (count_ << 4) / frames_;
    switch (state_) {
        case FADE_NONE:
            break;
        case FADE_OUT_BLACK:
            brightness_ = -brightness_;
            brightness_ = dss::clamp<int>(brightness_, -16, 0);
            break;
        case FADE_IN_BLACK:
            brightness_ -= 16;
            brightness_ = dss::clamp<int>(brightness_, -16, 0);
            break;
        case FADE_OUT_WHITE:
            break;
        case FADE_IN_WHITE:
            brightness_ = 16 - brightness_;
            break;
    }
    if (setBrightness_) {
        setMainBrightness(brightness_);
        setSubBrightness(brightness_);
    }
}

THUMB int GlobalFade::isEnd()
{
    if (isFadeEnd()) {
        return true;
    }
    return false;
}

THUMB void GlobalFade::fadeOutBlack(int frames, int setBrightness)
{
    if (!checkSkip()) {
        setBrightness_ = setBrightness;
        state_ = FADE_OUT_BLACK;
        count_ = 0;
        frames_ = frames;
        count_ = (-brightness_ * frames) / 16;
        count_ = dss::clamp<int>(count_, 0, frames_);
    }
}

THUMB void GlobalFade::fadeOutWhite(int frames, int setBrightness)
{
    if (!checkSkip()) {
        setBrightness_ = setBrightness;
        state_ = FADE_OUT_WHITE;
        count_ = 0;
        frames_ = frames;
    }
}

THUMB void GlobalFade::fadeInBlack(int frames)
{
    if (!checkSkip()) {
        if (state_ == FADE_OUT_BLACK) {
            state_ = FADE_IN_BLACK;
        } else if (state_ == FADE_OUT_WHITE) {
            state_ = FADE_IN_WHITE;
        } else {
            state_ = FADE_IN_BLACK;
        }
        count_ = 0;
        frames_ = frames;
    }
}

THUMB void GlobalFade::fadeInWhite(int frames)
{
    if (!checkSkip()) {
        state_ = (state_ == FADE_OUT_BLACK) ? FADE_IN_BLACK : FADE_IN_WHITE;
        count_ = 0;
        frames_ = frames;
    }
}

THUMB void GlobalFade::fadeIn(int frames)
{
    if (!checkSkip()) {
        switch (state_) {
            case FADE_OUT_BLACK:
                state_ = FADE_IN_BLACK;
                break;
            case FADE_OUT_WHITE:
                state_ = FADE_IN_WHITE;
                break;
            default:
                state_ = FADE_IN_BLACK;
                break;
        }
        count_ = 0;
        frames_ = frames;
    }
}

THUMB int GlobalFade::isFadeEnd()
{
    return count_ == frames_;
}

THUMB int GlobalFade::isFadeOutBlack()
{
    if (state_ == FADE_OUT_BLACK && brightness_ < 0) {
        return 1;
    }
    return 0;
}

THUMB int GlobalFade::isFadeInBlack()
{
    if (state_ == FADE_IN_BLACK && brightness_ < 0) {
        return 1;
    }
    return 0;
}

THUMB int GlobalFade::isFadeOutWhite()
{
    if (state_ == FADE_OUT_WHITE && brightness_ > 0) {
        return 1;
    }
    return 0;
}

THUMB void GlobalWaitPart::update()
{
}

THUMB void GlobalWaitPart::draw()
{
    count_++;
    count_ = dss::clamp<int>(count_, 0, frames_);
}

THUMB int GlobalWaitPart::isEnd()
{
    if (isRunning() == 0) {
        return true;
    }
    return false;
}

THUMB int GlobalWaitPart::isRunning()
{
    if (count_ == frames_) {
        dss::g_DISPLAYPLUGIN_DOUBLE3D.SetBlur(8, 8);
        return 0;
    }
    return 1;
}

THUMB void GlobalPartBase::draw()
{
}
