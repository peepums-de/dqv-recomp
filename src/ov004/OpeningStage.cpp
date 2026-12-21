// Dragon Quest V: the opening's and ending's stage, the castle of map ev17
// (overlay 4); DQV's own
#pragma ipa file
#include "ov004/Opening.hpp"

static const char* s_mapPath = "data/map";

THUMB OpeningStage::OpeningStage()
{
}

THUMB OpeningStage::~OpeningStage()
{
}

THUMB OpeningStage* OpeningStage::getSingleton()
{
    static OpeningStage s_instance;
    return &s_instance;
}

THUMB void OpeningStage::load()
{
    stage_.setPath(s_mapPath);
    if (data_0209d6cc.mapNo_) {
        stage_.load("ev17");
        stage_.setup();
        loaded_ = 1;
    } else {
        loaded_ = 0;
    }
}

THUMB void OpeningStage::unload()
{
    if (loaded_) {
        stage_.cleanup();
        stage_.terminate();
    }
}

THUMB void OpeningStage::draw()
{
    if (loaded_) {
        stage_.draw();
    }
}

