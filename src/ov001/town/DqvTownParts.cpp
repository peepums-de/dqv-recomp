// Dragon Quest V: not in DQIV. Ten of the town's parts and the event count
// (TownSystem's members, run by DqvPartManager): the encounters, the
// furniture, the shop menu (data_020d9af0), the menus, the messages, the
// player manager, the rising icons, the scripts (the event count), the
// stage, DqvTownUnk0214baa8 and the camera. Each forwards its initialize,
// terminate, execute and draw to its manager (what DQIV's TownSystem did
// itself). No `#pragma ipa file`: the vtables come at the end, in the
// reverse of the classes' order in TownSystem.hpp.
#include "ov000/town/TownSystem.hpp"
#include "ov000/town/TownCamera.hpp"
#include "ov000/town/TownExtraMapObjManager.hpp"
#include "ov000/town/TownFurniture.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/riseup/TownRiseup.hpp"
#include "main/data/LevelData.hpp"
#include "main/encount/Encount.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvUnk020d45f8.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/script/ScriptSystem.hpp"
#include "ov000/Commands/TownScriptCommand.hpp"
#include "main/status/BattleResult.hpp"
#include "main/status/StageStatus.hpp"
#include "main/window/MenuControl.hpp"
#include "main/window/MessageControl.hpp"
#include "main/window/NormalControl.hpp"
#include "main/window/ShopMenuControl.hpp"

THUMB DqvTownPart02130f94::DqvTownPart02130f94()
{
}

THUMB DqvTownPart02130f94::~DqvTownPart02130f94()
{
}

THUMB void DqvTownPart02130f94::initialize()
{
    int state = data_020d4718.unk_04;
    encount::Encount::getSingleton()->unkfunc_dqv_02023b84(state, data_020d4478.getTimeZone(), data_0209d6cc.mapNo_);
}

THUMB void DqvTownPart02130f94::terminate()
{
}

THUMB void DqvTownPart02130f94::execute()
{
}

THUMB void DqvTownPart02130f94::draw()
{
}

THUMB DqvTownPart02130ff0::DqvTownPart02130ff0()
{
}

THUMB DqvTownPart02130ff0::~DqvTownPart02130ff0()
{
}

THUMB void DqvTownPart02130ff0::initialize()
{
    TownFurnitureManager::getSingleton()->initialize();
}

THUMB void DqvTownPart02130ff0::terminate()
{
    TownFurnitureManager::getSingleton()->terminate();
}

THUMB void DqvTownPart02130ff0::execute()
{
    TownFurnitureManager::getSingleton()->execute();
}

THUMB void DqvTownPart02130ff0::draw()
{
    TownFurnitureManager::getSingleton()->draw();
}

THUMB DqvTownPart02131040::DqvTownPart02131040()
{
}

THUMB DqvTownPart02131040::~DqvTownPart02131040()
{
}

THUMB void DqvTownPart02131040::initialize()
{
}

THUMB void DqvTownPart02131040::terminate()
{
}

THUMB void DqvTownPart02131040::execute()
{
    data_020d9af0.execute();
}

THUMB void DqvTownPart02131040::draw()
{
}

THUMB DqvTownPart0213107c::DqvTownPart0213107c()
{
}

THUMB DqvTownPart0213107c::~DqvTownPart0213107c()
{
}

THUMB void DqvTownPart0213107c::initialize()
{
}

THUMB void DqvTownPart0213107c::terminate()
{
}

THUMB void DqvTownPart0213107c::execute()
{
    window::g_MenuControl.execute();
}

THUMB void DqvTownPart0213107c::draw()
{
}

THUMB DqvTownPart021310b8::DqvTownPart021310b8()
{
}

THUMB DqvTownPart021310b8::~DqvTownPart021310b8()
{
}

THUMB void DqvTownPart021310b8::initialize()
{
}

THUMB void DqvTownPart021310b8::terminate()
{
}

THUMB void DqvTownPart021310b8::execute()
{
    window::g_MessageControl.execute();
}

THUMB void DqvTownPart021310b8::draw()
{
}

THUMB DqvTownPart021310f4::DqvTownPart021310f4()
{
}

THUMB DqvTownPart021310f4::~DqvTownPart021310f4()
{
}

THUMB void DqvTownPart021310f4::initialize()
{
    TownPlayerManager::getSingleton()->initialize();
    TownPlayerManager::getSingleton()->setup();
}

THUMB void DqvTownPart021310f4::terminate()
{
    TownPlayerManager::getSingleton()->cleanup();
    BillboardCharacter::allAnimLock = 0;
    TownPlayerManager::getSingleton()->terminate();
}

THUMB void DqvTownPart021310f4::execute()
{
    window::g_NormalControl.execute();
    TownPlayerManager::getSingleton()->execute();
}

THUMB void DqvTownPart021310f4::draw()
{
    TownPlayerManager::getSingleton()->draw();
}

THUMB DqvTownPart0213116c::DqvTownPart0213116c()
{
}

THUMB DqvTownPart0213116c::~DqvTownPart0213116c()
{
}

THUMB void DqvTownPart0213116c::initialize()
{
    TownRiseupManager::getSingleton()->initialize();
}

THUMB void DqvTownPart0213116c::terminate()
{
    TownRiseupManager::getSingleton()->terminate();
}

THUMB void DqvTownPart0213116c::execute()
{
    TownRiseupManager::getSingleton()->execute();
}

THUMB void DqvTownPart0213116c::draw()
{
    TownRiseupManager::getSingleton()->draw();
}

THUMB TownEventCount::TownEventCount()
{
}

THUMB TownEventCount::~TownEventCount()
{
}

THUMB void TownEventCount::initialize()
{
    count_ = 0;
    unk0c_ = 0;
    data_ov001_0216bbfc.count_ = 0;
    data_ov001_0216bbfc.current_ = -1;
    if (status::g_BattleResult.playerDemolitionMessage_ != 2) {
        data_020d46f8[2] = 1;
    }
    ScriptSystem::getSingleton()->initialize(data_020d4718.unk_04, 0);
    data_020d46f8[2] = 0;
    if (TownPlayerManager::getSingleton()->player_.action19_.unk_d38 != 0) {
        TownSystem::getSingleton()->part1_.start_.active_ = 0;
    }
    if (g_Stage.unkfunc_dqv_02039484() == false) {
        VehiclesData::load();
        int mapNo = data_0209d6cc.mapNo_;
        if (data_020d4718.unk_04 == 2 && mapNo == 0x70) {
            mapNo = 0x65;
        }
        int fieldType = g_charaData.getTownSymbol(mapNo);
        if (fieldType != -1) {
            data_020d45f8.unk_7c = fieldType;
        }
        VehiclesData::unload();
    }
    g_Stage.unkfunc_dqv_02039498(0);
}

THUMB void TownEventCount::terminate()
{
    ScriptSystem::getSingleton()->terminate();
}

THUMB void TownEventCount::execute()
{
    unk04_ = 1;
    ScriptSystem::getSingleton()->execute();
    unk0c_ = 0;
}

THUMB void TownEventCount::draw()
{
}

THUMB void TownEventCount::unkfunc_dqv_021312b4(int flag)
{
    if (flag == 1) {
        count_++;
    } else {
        count_--;
    }
}

THUMB bool TownEventCount::isActive()
{
    return count_ > 0;
}

THUMB DqvTownPart021312d8::DqvTownPart021312d8()
{
}

THUMB DqvTownPart021312d8::~DqvTownPart021312d8()
{
}

THUMB void DqvTownPart021312d8::initialize()
{
    TownCamera::getSingleton()->initialize();
    TownStageManager::getSingleton()->initialize();
    data_020a10f8.setup();
    TownExtraMapObjManager::getSingleton()->setup();
}

THUMB void DqvTownPart021312d8::terminate()
{
    TownStageManager::getSingleton()->terminate();
}

THUMB void DqvTownPart021312d8::execute()
{
    TownStageManager::getSingleton()->execute();
}

THUMB void DqvTownPart021312d8::draw()
{
    TownStageManager::getSingleton()->draw();
}

THUMB DqvTownPart02131344::DqvTownPart02131344()
{
}

THUMB DqvTownPart02131344::~DqvTownPart02131344()
{
}

THUMB void DqvTownPart02131344::initialize()
{
    unkfunc_dqv_0214baa8()->initialize();
}

THUMB void DqvTownPart02131344::terminate()
{
    unkfunc_dqv_0214baa8()->terminate();
}

THUMB void DqvTownPart02131344::execute()
{
    unkfunc_dqv_0214baa8()->execute();
}

THUMB void DqvTownPart02131344::draw()
{
    unkfunc_dqv_0214baa8()->draw();
}

THUMB DqvTownPart02131394::DqvTownPart02131394()
{
}

THUMB DqvTownPart02131394::~DqvTownPart02131394()
{
}

THUMB void DqvTownPart02131394::initialize()
{
}

THUMB void DqvTownPart02131394::terminate()
{
    TownCamera::getSingleton()->terminate();
}

THUMB void DqvTownPart02131394::execute()
{
    TownCamera::getSingleton()->execute();
}

THUMB void DqvTownPart02131394::draw()
{
    TownCamera::getSingleton()->draw();
    bool mainCamera = TownCamera::getSingleton()->camera_.m_cameraNo == 0;
    if (mainCamera == true) {
        TownStageManager::getSingleton()->stage_.m_fld.mainCameraFlag_ = 1;
    } else {
        TownStageManager::getSingleton()->stage_.m_fld.mainCameraFlag_ = 0;
    }
}
