// Dragon Quest V: DQIV's TownDataManager (ref src/ov000/town/TownDataManager.cpp) with
// the records read from the level data files. No initialize; loadStage takes the
// stage's index from g_Stage and also tints the map's palettes.
#include "ov000/town/TownDataManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "main/data/LevelData.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/dss/PaletteEffect.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/StageStatus.hpp"

THUMB TownDataManager::TownDataManager()
    : correctTime_(0)
{
}

THUMB TownDataManager::~TownDataManager()
{
}

THUMB void TownDataManager::terminate()
{
    setFogEnable(0);
}

THUMB void TownDataManager::loadStage()
{
    int worldtime;
    switch (data_020d4478.getTimeZone()) {
    case TIME_ZONE_MORNING:
        worldtime = 3;
        break;
    case TIME_ZONE_DAYTIME:
        worldtime = 0;
        break;
    case TIME_ZONE_EVENING:
        worldtime = 2;
        break;
    case TIME_ZONE_NIGHT:
        worldtime = 1;
        break;
    default:
        worldtime = 0;
        break;
    }
    correctTime_ = g_Stage.unk_dqv_a0;
    if (correctTime_ >= 0) {
        correctTime_ += worldtime;
    } else if (g_Stage.isTimeZoneEnable()) {
        correctTime_ = worldtime;
    } else {
        correctTime_ = 0;
    }
    setFloorfog(correctTime_);
    setTimezone(correctTime_);
    setBackcolor(correctTime_);
    if (data_0211d434 == 0) {
        TownStageManager::getSingleton()->stage_.m_fld.SetRGBRate((VecFx32*)&rate_, 0);
    }
}

THUMB void TownDataManager::setFloorfog(int index)
{
    if ((char)((ColorCorrectData::get(index)->byte_1 & 0x1c) >> 2) != 0) {
        setFogEnable(1);
        FogRecord* fog = FogData::get((char)((ColorCorrectData::get(index)->byte_1 & 0x1c) >> 2));
        setFogColor(fog->side00_R, fog->side00_G, fog->side00_B);
        setFogColor(fog->side01_R, fog->side01_G, fog->side01_B);
        setFogRate(0, dss::Fix32(fog->side00_rate));
        setFogRate(1, dss::Fix32(fog->side01_rate));
        setFogOffset(0, fog->side00_offset);
        setFogOffset(1, fog->side01_offset);
    } else {
        setFogEnable(0);
    }
}

THUMB void TownDataManager::setTimezone(int index)
{
    ClutCodeRecord* pCLUT = ClutCodeData::get((char)(ColorCorrectData::get(index)->byte_2 & 0xf));
    rate_.vx.value = pCLUT->rPoint;
    rate_.vy.value = pCLUT->gPoint;
    rate_.vz.value = pCLUT->bPoint;
}

THUMB dss::Fix32Vector3 TownDataManager::getDefaultPaletteRate()
{
    dss::Fix32Vector3 rate;
    ClutCodeRecord* pCLUT = ClutCodeData::get((char)(ColorCorrectData::get(correctTime_)->byte_2 & 0xf));
    rate.vx.value = pCLUT->rPoint;
    rate.vy.value = pCLUT->gPoint;
    rate.vz.value = pCLUT->bPoint;
    return rate;
}

THUMB void TownDataManager::setBackcolor(int index)
{
    BackColorRecord* back = BackColorData::get(ColorCorrectData::get(index)->backcolor);
    unsigned char bottomUpLeft[3];
    unsigned char bottomUpRight[3];
    unsigned char bottomDownLeft[3];
    unsigned char bottomDownRight[3];
    unsigned char topUpLeft[3];
    unsigned char topUpRight[3];
    unsigned char topDownLeft[3];
    unsigned char topDownRight[3];
    topUpLeft[0] = back->topUpLeftR;
    topUpLeft[1] = back->topUpLeftG;
    topUpLeft[2] = back->topUpLeftB;
    topUpRight[0] = back->topUpRightR;
    topUpRight[1] = back->topUpRightG;
    topUpRight[2] = back->topUpRightB;
    topDownLeft[0] = back->topDownLeftR;
    topDownLeft[1] = back->topDownLeftG;
    topDownLeft[2] = back->topDownLeftB;
    topDownRight[0] = back->topDownRightR;
    topDownRight[1] = back->topDownRightG;
    topDownRight[2] = back->topDownRightB;
    bottomUpLeft[0] = back->bottomUpLeftR;
    bottomUpLeft[1] = back->bottomUpLeftG;
    bottomUpLeft[2] = back->bottomUpLeftB;
    bottomUpRight[0] = back->bottomUpRightR;
    bottomUpRight[1] = back->bottomUpRightG;
    bottomUpRight[2] = back->bottomUpRightB;
    bottomDownLeft[0] = back->bottomDownLeftR;
    bottomDownLeft[1] = back->bottomDownLeftG;
    bottomDownLeft[2] = back->bottomDownLeftB;
    bottomDownRight[0] = back->bottomDownRightR;
    bottomDownRight[1] = back->bottomDownRightG;
    bottomDownRight[2] = back->bottomDownRightB;
    setBackgroundGradient(bottomUpLeft, bottomUpRight, bottomDownLeft, bottomDownRight, topUpLeft, topUpRight, topDownLeft, topDownRight);
}

THUMB void TownDataManager::setRGBRate(dss::Fix32Vector3& rate, int realTime)
{
    rate_ = rate;
    TownStageManager::getSingleton()->stage_.m_fld.SetRGBRate((VecFx32*)&rate, realTime);
}

THUMB int TownDataManager::getCurrentBackColor()
{
    return ColorCorrectData::get(correctTime_)->backcolor;
}
