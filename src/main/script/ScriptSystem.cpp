// Dragon Quest V: from DQIV-DECOMP's src/main/script/ScriptSystem.cpp, changed to DQV's
// (Thumb). DQV's initialize takes the script's name (the map's when NULL) and
// is skipped while scripts are off (enable_); there is no chapter 6.
#include "main/script/ScriptSystem.hpp"
#include "main/status/StageStatus.hpp"

THUMB ScriptSystem::ScriptSystem()
{
    enable_ = 1;
}

THUMB ScriptSystem::~ScriptSystem()
{
}

THUMB ScriptSystem* ScriptSystem::getSingleton()
{
    static ScriptSystem scriptSystem;
    return &scriptSystem;
}

THUMB void ScriptSystem::setup(char* fname)
{
    dataObject_.setup(fname, 1, 0);
    setup();
}

THUMB void ScriptSystem::setup()
{
    PlacementParameter::setStartFunction(StartFunction);
    ScriptParam::setExecuteCommandFunction((bool (*)(void*))CommandFunction);
    ScriptObject::setSetCtrlIdFunction(setPlacementCtrlId);
    initializeScriptObjectEnable();
    ScriptGroup::setScriptObjectEnableFunction((bool (*)(int))isScriptObjectEnable);
    initializeScriptObjectCtrl();
    ScriptGroup::setScriptObjectCtrlFunction(setScriptObjectCtrl);
    scriptEngine_.setup(dataObject_.getAddr(), chapter_);
    executeEnable_ = 1;
}

THUMB void ScriptSystem::cleanup()
{
    scriptEngine_.cleanup();
    dataObject_.cleanup();
}

THUMB void ScriptSystem::initialize(int chapter, const char* name)
{
    char fname[128];
    if (enable_ == 0) {
        flag_ = 0;
        return;
    }
    chapter_ = chapter;
    if (name == NULL) {
        dss::sprintf_s(fname, sizeof(fname), "data/script/%s.bin", g_Stage.getMapName());
    } else {
        dss::sprintf_s(fname, sizeof(fname), "data/script/%s.bin", name);
    }
    if (dss::g_File.isExist(fname, 1)) {
        setup(fname);
        flag_ = 1;
    } else {
        flag_ = 0;
        return;
    }
    scriptEngine_.initialize();
}

THUMB void ScriptSystem::terminate()
{
    if (flag_ == 0) {
        return;
    }
    scriptEngine_.terminate();
    cleanup();
}

THUMB void ScriptSystem::execute()
{
    if (flag_ == 0 || executeEnable_ == 0) {
        return;
    }
    scriptEngine_.execute();
}
