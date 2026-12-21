// Dragon Quest V: from DQIV-DECOMP's src/ov001/Commands/FieldCommand.cpp, changed to DQV's
// (Thumb, in the world map overlay ov005). DQV's player manager is reached through
// unkfunc_dqv_ov005_02130e54; the ship is carrier 1 (ride_ and FieldStage's
// unk_2878 show it), setting the player's place also gathers the party, and
// DQIV's erase_symbol, symbol_disp and balloon are gone. New: an area check, a
// party move by two directions, the water gate's animation and a two-sprite
// scroll over the upper screen (glob.tex, glob2.tex).
#pragma ipa file
#include "ov001/Commands/FieldCommand.hpp"
#include "ov001/Commands/FieldScriptCommand.hpp"
#include "ov001/fld/FieldActionCalculate.hpp"
#include "ov001/fld/FieldCarrierDraw.hpp"
#include "ov001/fld/FieldStage.hpp"
#include "main/cmn/CommonCalculate.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/dss/RenderObject.hpp"
#include "main/global/DqvGlobal.hpp"

THUMB int cmd_field_player_set_ship(int* param)
{
    dss::Fix32Vector3 pos = unkfunc_dqv_ov005_02130e54()->getPosition();
    unkfunc_dqv_ov005_02130e54()->player_.setMoveType(1);
    FieldShipDraw* ship = unkfunc_dqv_ov005_02130e54()->ship_;
    ship[1].setPosition(pos);
    unkfunc_dqv_ov005_02130e54()->partyDraw_.setDrawNone();
    unkfunc_dqv_ov005_02130e54()->ship_[1].ride_ = 1;
    fld::FieldStage::getSingleton()->unk_2878 = 1;
    g_cmnPartyInfo.rideOnType_ = cmn::RIDE_ON_SHIP_IKADA;
    return 1;
}

THUMB int cmd_set_field_player_pos(int* param)
{
    dss::Fix32Vector3 pos = cmn::CommonCalculate::setVecByParam(param[0], param[1], param[2]);
    unkfunc_dqv_ov005_02130e54()->setPosition(pos);
    unkfunc_dqv_ov005_02130e54()->party_.setAllPlayerAtFirst();
    return 1;
}

THUMB void __cmd_field_player_move_to::initialize(char* scriptParam)
{
    PARAM_FIELD_PLAYER_MOVE_TO* param = (PARAM_FIELD_PLAYER_MOVE_TO*)scriptParam;
    dss::Fix32Vector3 target;
    target.vx.value = param->endX;
    target.vy.value = param->endY;
    target.vz.value = param->endZ;
    dss::Fix32 rate;
    rate.value = param->rate;
    unkfunc_dqv_ov005_02130e54()->setSimpleMove(target, rate, param->absFlag);
}

THUMB int __cmd_field_player_move_to::isEnd()
{
    if (unkfunc_dqv_ov005_02130e54()->scriptMoveFlag_ == 0) {
        return true;
    }
    return false;
}

THUMB void __cmd_field_move_line::initialize(char* scriptParam)
{
    PARAM_FIELD_MOVE_LINE* param = (PARAM_FIELD_MOVE_LINE*)scriptParam;
    dss::Fix32 target;
    target.value = param->target;
    unkfunc_dqv_ov005_02130e54()->setDirectionMove(target, param->line);
}

THUMB int __cmd_field_move_line::isEnd()
{
    if (unkfunc_dqv_ov005_02130e54()->scriptMoveFlag_ == 0) {
        return true;
    }
    return false;
}

THUMB void __cmd_field_get_down_ship::initialize(char* scriptParam)
{
    PARAM_FIELD_GET_DOWN_SHIP* param = (PARAM_FIELD_GET_DOWN_SHIP*)scriptParam;
    unkfunc_dqv_ov005_02130e54()->setScriptGetDownShip(param->direction);
}

THUMB int __cmd_field_get_down_ship::isEnd()
{
    return unkfunc_dqv_ov005_02130e54()->isEndScriptGetDownShip();
}

THUMB void __cmd_field_dqv_021286c8::initialize(char* scriptParam)
{
    anim_.load("data/field/symbol/watergate.pack");
}

THUMB void __cmd_field_dqv_021286c8::execute()
{
    anim_.update(fld::FieldStage::getSingleton()->fieldData.symbolTexture_[21]);
}

THUMB int __cmd_field_dqv_021286c8::isEnd()
{
    if (anim_.active_ == 0) {
        return true;
    }
    return false;
}

THUMB void __cmd_field_dqv_02128700::initialize(char* scriptParam)
{
    PARAM_FIELD_DQV_02128700* param = (PARAM_FIELD_DQV_02128700*)scriptParam;
    x_ = 0x78L;
    y_ = param->end - param->distance;
    sprite_.loadFile("data/field/symbol/glob.tex", 1);
    sprite_.setPosition(x_, y_);
    sprite_.setDepth(0x10);
    sprite_.setMainScreen();
    sprite2_.loadFile("data/field/symbol/glob2.tex", 1);
    sprite2_.setPosition(x_, y_);
    sprite2_.setDepth(0x12);
    sprite2_.setMainScreen();
    end_ = param->end;
    speed_.value = param->speed;
}

THUMB void __cmd_field_dqv_02128700::execute()
{
    setupOrtho2DBackground();
    sprite_.setPosition(x_, y_);
    sprite_.draw();
    sprite2_.setPosition(x_, y_);
    sprite2_.draw();
    y_.value += speed_.value;
}

THUMB int __cmd_field_dqv_02128700::isEnd()
{
    if (y_.value == end_ << 12) {
        sprite_.unload();
        sprite2_.unload();
        return true;
    }
    return false;
}

THUMB int cmd_field_dqv_02128838(int* param)
{
    dss::Fix32Vector3 pos = cmn::GameManager::getSingleton()->playerManager_->getPosition();
    short dir = cmn::GameManager::getSingleton()->playerManager_->getDirection();
    dss::Fix32Vector3 min;
    dss::Fix32Vector3 max;
    min.set(param[0], param[1], -1);
    max.set(param[2], param[3], 1);
    pos.vz = 0L;
    dss::Fix32Vector3 center = (min + max) / 2 - pos;   // DQV computes it and never uses it
    return cmn::CommonCalculate::areaCheck(pos, dir, min, max, 0, param[4] == 0 ? 7 : 6);
}

THUMB int cmd_field_dqv_021288e4(int* param)
{
    int dirIdx = FieldActionCalculate::getIdxByParam4(param[1]);
    int moveIdx = FieldActionCalculate::getIdxByParam4(param[0]);
    dss::Fix32Vector3 dir = FieldActionCalculate::getVector3ByDir8((short)moveIdx);
    unkfunc_dqv_ov005_02130e54()->party_.setHistoryBehind(dir, dirIdx);
    return 1;
}

__cmd_field_player_move_to g_cmd_field_player_move_to;
__cmd_field_move_line g_cmd_field_move_line;
__cmd_field_get_down_ship g_cmd_field_get_down_ship;
__cmd_field_dqv_021286c8 g_cmd_field_dqv_021286c8;
__cmd_field_dqv_02128700 g_cmd_field_dqv_02128700;
