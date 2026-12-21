// Dragon Quest V: from DQIV-DECOMP's src/ov001/fld/FieldStage.cpp, changed to DQV's
// (Thumb, in the world map overlay ov005). DQV's stage has one map name for
// every field ("field"), no barriers or rectangle collisions of its own, and
// draws up to three carriers (the player manager's, by the flags at
// data_020d4718) on the world map only; ChangeTime stops the clock on the
// other maps. New: the collision helpers after eraseSymbol (the eight tiles
// around one, clockwise from above).
#pragma ipa file
#include "ov001/fld/FieldStage.hpp"
#include "ov001/fld/FieldActionCalculate.hpp"
#include "ov001/fld/FieldCarrierDraw.hpp"
#include "ov001/fld/FieldRectCollManager.hpp"
#include "main/cmn/CommonCounterInfo.hpp"
#include "main/cmn/WorldLocation.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvSaveTargets.hpp"
#include "main/status/StageStatus.hpp"

THUMB fld::FieldStage::FieldStage()
{
}

THUMB fld::FieldStage::~FieldStage()
{
}

THUMB fld::FieldStage* fld::FieldStage::getSingleton()
{
    static FieldStage fieldStage;
    return &fieldStage;
}

THUMB void fld::FieldStage::initialize()
{
    map_ = data_0209d6cc.getFieldType();
    unk_2878 = 0;
    if (map_ == 0) {
        fieldData.setup(map_, data_020d45f8.unk_5c);
    } else {
        fieldData.setup(map_, 0);
        data_020d4478.setWorldTime((unsigned short)cmn::WorldLocation::unkfunc_dqv_02018930());
    }
    FieldRectCollManager::getSingleton()->setup();
    g_Stage.setMapName("field");
    g_Stage.setBtlMapName("field");
    g_Stage.setEncount(1);
}

THUMB void fld::FieldStage::terminate()
{
    cmn::WorldLocation::setCurrentTimeZone();
    fieldData.cleanup(map_);
}

THUMB fld::FieldData* fld::FieldStage::getFieldData()
{
    return &fieldData;
}

THUMB void fld::FieldStage::execute()
{
}

THUMB void fld::FieldStage::draw()
{
    dss::Vector2<int> pos;
    FieldCarrirerDraw* carrier;
    fieldData.draw();
    if (cmn::WorldLocation::unkfunc_dqv_020189f0(0)) {
        if (data_020d4718.unkfunc_dqv_0203268c(0) == 1) {
            carrier = unkfunc_dqv_ov005_02130e54()->getCarrier(0);
            pos = calcDrawPosition(*unkfunc_dqv_ov005_02130e54()->player_.ship_.getShipPosition(0));
            carrier->draw(pos);
        }
        if (data_020d4718.unkfunc_dqv_0203268c(1) == 1 || unk_2878 == 1) {
            carrier = unkfunc_dqv_ov005_02130e54()->getCarrier(1);
            pos = calcDrawPosition(*unkfunc_dqv_ov005_02130e54()->player_.ship_.getShipPosition(1));
            carrier->draw(pos);
        }
        if (unkfunc_dqv_ov005_02130e54()->player_.getMoveType() != 5) {
            if (data_020d4718.unkfunc_dqv_0203268c(3) == 1) {
                carrier = unkfunc_dqv_ov005_02130e54()->getCarrier(3);
                pos = calcDrawPosition(*carrier->getPosition());
                carrier->draw(pos);
            }
        }
    }
}

THUMB void fld::FieldStage::drawPlayer()
{
    fieldData.setPlayerCamera();
    dss::Vector2<int> pos;
    FieldCarrirerDraw* carrier;
    switch (unkfunc_dqv_ov005_02130e54()->player_.getMoveType()) {
    case 7:
        carrier = unkfunc_dqv_ov005_02130e54()->getCarrier(4);
        pos = calcDrawPosition(*carrier->getPosition());
        carrier->draw(pos);
        carrier->setDepth(8);
        break;
    case 5:
        carrier = unkfunc_dqv_ov005_02130e54()->getCarrier(3);
        pos = calcDrawPosition(*carrier->getPosition());
        carrier->draw(pos);
        carrier->setDepth(8);
        break;
    case 6:
        carrier = unkfunc_dqv_ov005_02130e54()->getCarrier(2);
        pos = calcDrawPosition(*carrier->getPosition());
        carrier->draw(pos);
        break;
    }
}

THUMB void fld::FieldStage::setOffset(int val)
{
    fieldData.offset_ = val;
}

THUMB void fld::FieldStage::setPosition(dss::Fix32Vector3& pos)
{
    fieldData.setPosition(pos);
}

THUMB int fld::FieldStage::getBlockAttr(int bx, int by)
{
    return fieldData.isEnable(bx, by);
}

THUMB int fld::FieldStage::getBlockAttr2(int bx, int by)
{
    return fieldData.getAttr(bx, by);
}

THUMB dss::Fix32Vector3 fld::FieldStage::getSymbolPosition(int index)
{
    return fieldData.getSymbolPosition(index);
}

THUMB int fld::FieldStage::getSearchSymbolAttach(dss::Fix32Vector3 pos, int* id)
{
    return fieldData.getSearchSymbolAttach(pos, id);
}

THUMB void fld::FieldStage::ChangeTime(int apply)
{
    dss::Fix32Vector3 rgbRate;
    int t = data_020d4478.getWorldTime();
    if (t % 16 == 0 || apply == 1) {
        if (map_ == 0) {
            rgbRate = cmn::WorldLocation::calcPaletteRate(t);
            fieldData.setPaletteRate(map_, rgbRate);
        } else {
            rgbRate = cmn::WorldLocation::calcYamiPaletteRate();
            fieldData.setPaletteRate(map_, rgbRate);
        }
    }
    if (g_Stage.unk_dqv_ac == 1) {
        return;
    }
    if (data_020d4718.unk_04 == 1) {
        return;
    }
    if (data_0209d6cc.getFieldType() != 0) {
        return;
    }
    if (apply == 0) {
        t++;
    }
    if (t == 0) {
        data_020d4274.setChangeDay();
    }
    if (t >= cmn::WorldLocation::unkfunc_dqv_020189c0()) {
        t = 0;
    }
    data_020d4478.setWorldTime((unsigned short)t);
}

THUMB dss::Vector2<int> fld::FieldStage::calcDrawPosition(dss::Fix32Vector3& pos)
{
    dss::Fix32Vector3 fieldPos(fieldData.position_);
    dss::Vector2<int> posXY;
    int offset = fieldData.offset_ + 0x20;
    posXY.vx = pos.vx.value / FX32_ONE;
    posXY.vy = pos.vy.value / FX32_ONE;
    if (posXY.vx < offset + 0x100) {
        if (fieldPos.vx.value / FX32_ONE > 0xf00 - offset) {
            posXY.vx += 0x1000;
        }
    }
    if (posXY.vx > 0xf00 - offset) {
        if (fieldPos.vx.value / FX32_ONE < offset + 0x100) {
            posXY.vx -= 0x1000;
        }
    }
    if (posXY.vy < offset + 0xc0) {
        if (fieldPos.vy.value / FX32_ONE > 0xf40 - offset) {
            posXY.vy += 0x1000;
        }
    }
    if (posXY.vy > 0xf40 - offset) {
        if (fieldPos.vy.value / FX32_ONE < offset + 0xc0) {
            posXY.vy -= 0x1000;
        }
    }
    return posXY;
}

THUMB void fld::FieldStage::setSymbolFlag(int uid)
{
    for (int i = 0; i < FieldSymbolData::s_table.count_; i++) {
        if (uid == FieldSymbolData::get(i)->uid) {
            data_020d4478.setSymbolFlag(i);
            return;
        }
    }
}

THUMB void fld::FieldStage::eraseSymbol(int id)
{
    fieldData.setDispSymbol(id, 0);
    data_020a10f8.setLinkData(id, 0, 4, NULL, NULL);
}

THUMB void fld::FieldStage::unkfunc_dqv_02133478(int bx, int by, int* attr)
{
    attr[0] = getBlockAttr2(bx, by - 1);
    attr[1] = getBlockAttr2(bx + 1, by - 1);
    attr[2] = getBlockAttr2(bx + 1, by);
    attr[3] = getBlockAttr2(bx + 1, by + 1);
    attr[4] = getBlockAttr2(bx, by + 1);
    attr[5] = getBlockAttr2(bx - 1, by + 1);
    attr[6] = getBlockAttr2(bx - 1, by);
    attr[7] = getBlockAttr2(bx - 1, by - 1);
}

THUMB void fld::FieldStage::unkfunc_dqv_021334e0(int bx, int by, FieldCollInfo* coll)
{
    coll->blockColl[0] = unkfunc_dqv_02133548(bx, by - 1);
    coll->blockColl[1] = unkfunc_dqv_02133548(bx + 1, by - 1);
    coll->blockColl[2] = unkfunc_dqv_02133548(bx + 1, by);
    coll->blockColl[3] = unkfunc_dqv_02133548(bx + 1, by + 1);
    coll->blockColl[4] = unkfunc_dqv_02133548(bx, by + 1);
    coll->blockColl[5] = unkfunc_dqv_02133548(bx - 1, by + 1);
    coll->blockColl[6] = unkfunc_dqv_02133548(bx - 1, by);
    coll->blockColl[7] = unkfunc_dqv_02133548(bx - 1, by - 1);
}

THUMB int fld::FieldStage::unkfunc_dqv_02133548(int bx, int by)
{
    int ret = 0;
    if (getBlockAttr2(bx, by) == 8 || bx < 0 || by < 0 || bx >= 0x100 || by >= 0x100) {
        ret = 1;
    }
    return ret;
}

THUMB void fld::FieldStage::unkfunc_dqv_02133574(int bx, int by, FieldCollInfo* coll)
{
    coll->blockColl[0] = unkfunc_dqv_021335dc(bx, by - 1);
    coll->blockColl[1] = unkfunc_dqv_021335dc(bx + 1, by - 1);
    coll->blockColl[2] = unkfunc_dqv_021335dc(bx + 1, by);
    coll->blockColl[3] = unkfunc_dqv_021335dc(bx + 1, by + 1);
    coll->blockColl[4] = unkfunc_dqv_021335dc(bx, by + 1);
    coll->blockColl[5] = unkfunc_dqv_021335dc(bx - 1, by + 1);
    coll->blockColl[6] = unkfunc_dqv_021335dc(bx - 1, by);
    coll->blockColl[7] = unkfunc_dqv_021335dc(bx - 1, by - 1);
}

THUMB int fld::FieldStage::unkfunc_dqv_021335dc(int bx, int by)
{
    if (bx < 0 || by < 0 || bx >= 0x100 || by >= 0x100) {
        return 1;
    }
    if (getBlockAttr2(bx, by) == 8) {
        return 1;
    }
    if (getBlockAttr2(bx, by) == 9) {
        return 1;
    }
    if (getBlockAttr2(bx, by) == 7) {
        return 1;
    }
    if (getBlockAttr2(bx, by) == 5) {
        return 0;
    }
    if (getBlockAttr2(bx, by) == 4) {
        return 0;
    }
    if (getBlockAttr(bx, by)) {
        return 1;
    }
    return 0;
}

THUMB void fld::FieldStage::unkfunc_dqv_02133668(int bx, int by, FieldCollInfo* coll)
{
    coll->blockColl[0] = getBlockAttr(bx, by - 1);
    coll->blockColl[1] = getBlockAttr(bx + 1, by - 1);
    coll->blockColl[2] = getBlockAttr(bx + 1, by);
    coll->blockColl[3] = getBlockAttr(bx + 1, by + 1);
    coll->blockColl[4] = getBlockAttr(bx, by + 1);
    coll->blockColl[5] = getBlockAttr(bx - 1, by + 1);
    coll->blockColl[6] = getBlockAttr(bx - 1, by);
    coll->blockColl[7] = getBlockAttr(bx - 1, by - 1);
    if (getBlockAttr2(bx, by) == 9) {
        int up = getBlockAttr2(bx, by - 1);
        int upRight = getBlockAttr2(bx + 1, by - 1);
        int right = getBlockAttr2(bx + 1, by);
        int downRight = getBlockAttr2(bx + 1, by + 1);
        int down = getBlockAttr2(bx, by + 1);
        int downLeft = getBlockAttr2(bx - 1, by + 1);
        int left = getBlockAttr2(bx - 1, by);
        int upLeft = getBlockAttr2(bx - 1, by - 1);
        if (up == 7 && down == 7) {
            if (right == 7) {
                coll->blockColl[2] = 0;
            }
            if (left == 7) {
                coll->blockColl[6] = 0;
            }
        }
        if (right == 7 && left == 7) {
            if (up == 7) {
                coll->blockColl[0] = 0;
            }
            if (down == 7) {
                coll->blockColl[4] = 0;
            }
        }
        if (up == 7 && down == 8) {
            if (right == 7) {
                coll->blockColl[6] = 0;
            }
            if (left == 7) {
                coll->blockColl[2] = 0;
            }
        }
    }
    if (fieldData.unkfunc_dqv_0212f828(bx, by - 1)) {
        coll->blockColl[0] = 0;
    }
    if (fieldData.unkfunc_dqv_0212f828(bx + 1, by - 1)) {
        coll->blockColl[1] = 0;
    }
    if (fieldData.unkfunc_dqv_0212f828(bx + 1, by)) {
        coll->blockColl[2] = 0;
    }
    if (fieldData.unkfunc_dqv_0212f828(bx + 1, by + 1)) {
        coll->blockColl[3] = 0;
    }
    if (fieldData.unkfunc_dqv_0212f828(bx, by + 1)) {
        coll->blockColl[4] = 0;
    }
    if (fieldData.unkfunc_dqv_0212f828(bx - 1, by + 1)) {
        coll->blockColl[5] = 0;
    }
    if (fieldData.unkfunc_dqv_0212f828(bx - 1, by)) {
        coll->blockColl[6] = 0;
    }
    if (fieldData.unkfunc_dqv_0212f828(bx - 1, by - 1)) {
        coll->blockColl[7] = 0;
    }
}

#include "main/dss/DssVectorDefault.hpp"
