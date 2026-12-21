// Dragon Quest V: not in DQIV (its FieldSystem::execEncount). The world map's
// part 8, the encounters (Thumb, ov005): each frame it gives Encount the land
// under the player and the 256-pixel block (on the world map) or the 4x4 area
// (the other fields) they stand in; two areas of the world map (0x7A5-0x835 x
// 0xE68-0xED8 and 0x833-0xA4B x 0xE28-0xF28) fight on battle ground 9.
#pragma ipa file
#include "ov005/fld/FieldParts.hpp"
#include "main/encount/Encount.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/status/StageStatus.hpp"
#include "main/data/DataObject.hpp"

THUMB DqvFieldPart02134548::DqvFieldPart02134548()
{
}

THUMB DqvFieldPart02134548::~DqvFieldPart02134548()
{
}

THUMB void DqvFieldPart02134548::initialize()
{
    int unk04 = data_020d4718.unk_04;   // read before the calls (DQV's order)
    encount::Encount::getSingleton()->unkfunc_dqv_02023bdc(unk04, data_020d4478.getTimeZone());
}

THUMB void DqvFieldPart02134548::terminate()
{
}

THUMB void DqvFieldPart02134548::execute()
{
    dss::Fix32Vector3 pos = unkfunc_dqv_ov005_02130e54()->getPosition();
    int bx = pos.vx.value / 0x100000;
    int by = pos.vy.value / 0x100000;
    int areaX = dss::clamp(bx - 4, 0, 3);
    int areaY = dss::clamp(by - 4, 0, 3);
    LandType land = unkfunc_dqv_ov005_02130e54()->getLandType();
    g_Stage.setBtlMapNameOnField(land);
    switch (data_0209d6cc.getFieldType()) {
    case 0:
        encount::Encount::getSingleton()->unkfunc_dqv_02023d2c(0, land, bx, by);
        if (land != 0) {
            if (pos.vx.value / 4096 >= 0x7a5 && pos.vx.value / 4096 <= 0x835
             && pos.vy.value / 4096 >= 0xe68 && pos.vy.value / 4096 <= 0xed8) {
                g_Stage.setBtlMapNameOnField((LandType)9);
            }
            if (pos.vx.value / 4096 >= 0x833 && pos.vx.value / 4096 <= 0xa4b
             && pos.vy.value / 4096 >= 0xe28 && pos.vy.value / 4096 <= 0xf28) {
                g_Stage.setBtlMapNameOnField((LandType)9);
            }
        }
        break;
    case 1:
        encount::Encount::getSingleton()->unkfunc_dqv_02023d2c(1, land, areaX, areaY);
        break;
    case 2:
        encount::Encount::getSingleton()->unkfunc_dqv_02023d2c(1, land, areaX, areaY);
        break;
    case 3:
        encount::Encount::getSingleton()->unkfunc_dqv_02023d2c(3, land, areaX, areaY);
        break;
    }
}

THUMB void DqvFieldPart02134548::draw()
{
}

// DQV: not used by any code (its static initializer is ARM)
ARM
DataObject data_ov005_0216d920;
