#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Fog.hpp"
#include "main/data/DataObject.hpp"

// DQV's layout: DQIV's table pointers are gone (the records come from the level data
// files: ColorCorrectData, FogData, ClutCodeData, BackColorData). The town stage
// singleton (DqvTownUnk02152b9c) keeps it at +0x00.
struct TownDataManager {
    int correctTime_;                           // 0x00
    dss::Fix32Vector3 rate_;                    // 0x04
    int nextIndex_;                             // 0x10
    DataObject stageData_;                      // 0x14

    TownDataManager();
    ~TownDataManager();
    void terminate();
    void loadStage();                           // DQV: the index is g_Stage.unk_dqv_a0
    void setFloorfog(int index);
    void setTimezone(int index);
    dss::Fix32Vector3 getDefaultPaletteRate();
    void setBackcolor(int index);
    void setRGBRate(dss::Fix32Vector3& rate, int realTime);  // DQV
    int getCurrentBackColor();

    void setNextBackColor(int index) { nextIndex_ = index; }
    int getNextBackColor() { return nextIndex_; }
};
