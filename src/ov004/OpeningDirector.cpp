// Dragon Quest V: runs one opening or ending scene (overlay 4); DQV's own
#pragma ipa file
#include "ov004/Opening.hpp"
#include "main/script/ScriptSystem.hpp"

THUMB OpeningDirector::OpeningDirector()
{
}

THUMB OpeningDirector::~OpeningDirector()
{
}

THUMB OpeningDirector* OpeningDirector::getSingleton()
{
    static OpeningDirector s_instance;
    return &s_instance;
}

THUMB void OpeningDirector::initialize()
{
    switch (data_0209d6cc.getOpeningScene()) {
    case 0:
        part_ = OpeningStaffPart::getSingleton();
        break;
    case 1:
        part_ = OpeningLogoPart::getSingleton();
        break;
    case 2:
        part_ = EndingPetalPart::getSingleton();
        break;
    case 3:
        if (unkfunc_dqv_020464e8() == 1) {
            part_ = EndingTheEndPart::getSingleton();
        } else {
            part_ = unkfunc_dqv_0208ae8c();
        }
        break;
    }
    cmn::CommonEffectLocation::getSingleton()->initialize();
    OpeningStage::getSingleton()->load();
    OpeningCamera::getSingleton()->setup();
    ScriptSystem::getSingleton()->initialize(data_020d4718.unk_04, "ev17");
    part_->initialize();
}

THUMB void OpeningDirector::terminate()
{
    ScriptSystem::getSingleton()->terminate();
    cmn::CommonEffectLocation::getSingleton()->terminate();
    OpeningCamera::getSingleton()->cleanup();
    OpeningStage::getSingleton()->unload();
    part_->terminate();
}

THUMB void OpeningDirector::execute()
{
    cmn::CommonEffectLocation::getSingleton()->execute();
    ScriptSystem::getSingleton()->execute();
    part_->execute();
}

THUMB void OpeningDirector::draw()
{
    OpeningCamera::getSingleton()->apply();
    OpeningStage::getSingleton()->draw();
    part_->draw();
}

extern "C" THUMB void ov004_entry(void)
{
}
