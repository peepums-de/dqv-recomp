// Dragon Quest V: not in DQIV. The world map's part 9, the scripts (Thumb, ov005):
// ScriptSystem is started on the field type's script ("field", "fieldyw",
// "fieldys", "fielddark") and run each frame; unk_04 counts what holds the
// player (its trigger starts while it is above 0).
#pragma ipa file
#include "ov005/fld/FieldParts.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/script/ScriptSystem.hpp"
#include "main/data/DataObject.hpp"

THUMB DqvFieldPart021346fc::DqvFieldPart021346fc()
{
}

THUMB DqvFieldPart021346fc::~DqvFieldPart021346fc()
{
}

THUMB void DqvFieldPart021346fc::initialize()
{
    unk_04 = 0;
    unk_08 = 0;
    switch (data_0209d6cc.getFieldType()) {
    case 0:
        ScriptSystem::getSingleton()->initialize(data_020d4718.unk_04, "field");
        break;
    case 1:
        ScriptSystem::getSingleton()->initialize(data_020d4718.unk_04, "fieldyw");
        break;
    case 2:
        ScriptSystem::getSingleton()->initialize(data_020d4718.unk_04, "fieldys");
        break;
    case 3:
        ScriptSystem::getSingleton()->initialize(data_020d4718.unk_04, "fielddark");
        break;
    }
}

THUMB void DqvFieldPart021346fc::terminate()
{
    ScriptSystem::getSingleton()->terminate();
}

THUMB void DqvFieldPart021346fc::execute()
{
    ScriptSystem::getSingleton()->execute();
    unk_08 = 0;
}

THUMB void DqvFieldPart021346fc::draw()
{
}

THUMB int DqvFieldPart021346fc::isLocked()
{
    if (unk_04 > 0) {
        return 1;
    }
    return 0;
}

THUMB void DqvFieldPart021346fc::setLock(int flag)
{
    if (flag == 1) {
        unk_04++;
    } else {
        unk_04--;
    }
}

// DQV: not used by any code (its static initializer is ARM)
ARM
DataObject data_ov005_0216d93c;
