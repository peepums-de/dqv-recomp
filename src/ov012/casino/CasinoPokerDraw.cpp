// Dragon Quest V: from DQIV-DECOMP's src/ov009/casino/CasinoPokerDraw.cpp, changed to DQV's
#pragma ipa file
#include "ov009/casino/CasinoPokerDraw.hpp"
#include "main/object/DSSAObject.hpp"
#include "main/cmn/CommonEffectData.hpp"
#include "nitro/g3.hpp"
#include "nitro/fx/fx_trig.h"

static PolygonVertex s_vertex;
static BillboardTexCoord s_texCoord;
static dss::Vector3<dss::Fix16> s_vertexLeftTop(-0.21f, -0.0f, 0.0f);
static dss::Vector3<dss::Fix16> s_vertexRightTop(0.21f, -0.0f, 0.0f);
static dss::Vector3<dss::Fix16> s_vertexRightBottom(0.21f, -0.0f, -0.64f);
static dss::Vector3<dss::Fix16> s_vertexLeftBottom(-0.21f, -0.0f, -0.64f);
static dss::Vector2<dss::Fix32> s_texCoordLeftTop(0, 0);
static dss::Vector2<dss::Fix32> s_texCoordRightTop(42, 0);
static dss::Vector2<dss::Fix32> s_texCoordRightBottom(42, 64);
static dss::Vector2<dss::Fix32> s_texCoordLeftBottom(0, 64);

THUMB CasinoPokerDraw::CasinoPokerDraw()
{
}

THUMB CasinoPokerDraw::~CasinoPokerDraw()
{
}

THUMB CasinoPokerDraw* CasinoPokerDraw::getSingleton()
{
    static CasinoPokerDraw m_singleton;
    return &m_singleton;
}

THUMB void CasinoPokerDraw::initialize()
{
    m_card_object[0].setup("data/minigame/poker/slime1.tex", 0, 0);
    m_card_object[1].setup("data/minigame/poker/crown1.tex", 0, 0);
    m_card_object[2].setup("data/minigame/poker/tate1.tex", 0, 0);
    m_card_object[3].setup("data/minigame/poker/ken1.tex", 0, 0);
    m_card_object[4].setup("data/minigame/poker/joker_omote.tex", 0, 0);
    m_card_object[5].setup("data/minigame/poker/hikari.tex", 0, 0);
    for (int i = 0; i < 6; i++) {
        m_card_texture[i] = m_card_object[i].getAddr();
        ((TextureObject*)m_card_texture[i])->setupVram(1);
    }
    s_vertex.v[0] = s_vertexLeftTop;
    s_vertex.v[1] = s_vertexRightTop;
    s_vertex.v[2] = s_vertexRightBottom;
    s_vertex.v[3] = s_vertexLeftBottom;
    s_texCoord.v[0] = s_texCoordLeftBottom;
    s_texCoord.v[1] = s_texCoordRightBottom;
    s_texCoord.v[2] = s_texCoordRightTop;
    s_texCoord.v[3] = s_texCoordLeftTop;
    m_card_distance.value = 0x3744;
    m_card_space.value = 0xe64;
    m_card_scale.value = 0x4000;
    m_card_depth.value = -0x2640;
    setPoolPosition();
    setupCardBacks();
    setupCardEffects();
    for (int i = 0; i < 5; i++) {
        m_card[i].setAngle(0x8000);
    }
    unk_c54 = 0x1f;
}

THUMB void CasinoPokerDraw::setPoolPosition()
{
    for (int i = 0; i < 5; i++) {
        dss::Fix32Vector3 pos;
        pos.vy = m_card_distance;
        pos.vx.value = m_card_space.value * (i * 2 - 4);
        pos.vz.value = m_card_depth.value;
        m_default_pos[i] = pos;
        m_card[i].setScale(m_card_scale.value);
        m_card[i].setVertex(&s_vertex);
        m_card[i].setPosition(pos);
        setCardVisible(i, true);
        setCardReverse(i);
    }
}

THUMB void CasinoPokerDraw::showTwoCards()
{
    for (int i = 0; i < 5; i++) {
        setCardVisible(i, false);
    }
    for (int i = 0; i < 2; i++) {
        dss::Fix32Vector3 pos;
        pos.vy = m_card_distance;
        if (i == 0) {
            pos.vx.value = m_card_space.value / 2 + m_card_space.value;
        } else {
            pos.vx.value = -m_card_space.value / 2 - m_card_space.value;
        }
        pos.vz.value = m_card_depth.value;
        m_default_pos[i] = pos;
        m_card[i].setScale(m_card_scale.value);
        m_card[i].setVertex(&s_vertex);
        m_card[i].setPosition(pos);
        setCardVisible(i, true);
        setCardReverse(i);
    }
}

THUMB void CasinoPokerDraw::terminate()
{
    for (int i = 0; i < 6; i++) {
        ((TextureObject*)m_card_texture[i])->freeVram();
        m_card_object[i].cleanup();
    }
}

THUMB void CasinoPokerDraw::draw()
{
    for (int i = 0; i < 5; i++) {
        m_card[i].draw();
    }
}

THUMB void CasinoPokerDraw::setCardReverse(int index)
{
    setCardTexture(index, 4, 1);
}

THUMB void CasinoPokerDraw::setCardTexture(int index, int type, int number)
{
    int x = number % 6;
    int y = number / 6;
    dss::Vector2<dss::Fix32> leftTop(x * 42, y * 64);
    dss::Vector2<dss::Fix32> rightTop((x + 1) * 42, y * 64);
    dss::Vector2<dss::Fix32> rightBottom((x + 1) * 42, (y + 1) * 64);
    dss::Vector2<dss::Fix32> leftBottom(x * 42, (y + 1) * 64);
    m_card[index].setFrontTexture(m_card_object[type].getAddr());
    s_texCoord.v[0] = leftBottom;
    s_texCoord.v[1] = rightBottom;
    s_texCoord.v[2] = rightTop;
    s_texCoord.v[3] = leftTop;
    m_card[index].setFrontTexCoord(&s_texCoord);
}

THUMB void CasinoPokerDraw::setupCardBacks()
{
    for (int i = 0; i < 5; i++) {
        dss::Vector2<dss::Fix32> leftTop(42, 0);
        dss::Vector2<dss::Fix32> rightTop(84, 0);
        dss::Vector2<dss::Fix32> rightBottom(84, 64);
        dss::Vector2<dss::Fix32> leftBottom(42, 64);
        m_card[i].setBackTexture(m_card_object[4].getAddr());
        s_texCoord.v[0] = leftBottom;
        s_texCoord.v[1] = rightBottom;
        s_texCoord.v[2] = rightTop;
        s_texCoord.v[3] = leftTop;
        m_card[i].setBackTexCoord(&s_texCoord);
    }
}

THUMB void CasinoPokerDraw::setupCardEffects()
{
    for (int i = 0; i < 5; i++) {
        dss::Vector2<dss::Fix32> leftTop(0, 0);
        dss::Vector2<dss::Fix32> rightTop(42, 0);
        dss::Vector2<dss::Fix32> rightBottom(42, 64);
        dss::Vector2<dss::Fix32> leftBottom(0, 64);
        m_card[i].setShineTexture(m_card_object[5].getAddr());
        s_texCoord.v[0] = leftBottom;
        s_texCoord.v[1] = rightBottom;
        s_texCoord.v[2] = rightTop;
        s_texCoord.v[3] = leftTop;
        m_card[i].setShineTexCoord(&s_texCoord);
    }
    for (int i = 0; i < 5; i++) {
        dss::Vector2<dss::Fix32> leftTop(42, 0);
        dss::Vector2<dss::Fix32> rightTop(84, 0);
        dss::Vector2<dss::Fix32> rightBottom(84, 64);
        dss::Vector2<dss::Fix32> leftBottom(42, 64);
        m_card[i].setGlowTexture(m_card_object[5].getAddr());
        s_texCoord.v[0] = leftBottom;
        s_texCoord.v[1] = rightBottom;
        s_texCoord.v[2] = rightTop;
        s_texCoord.v[3] = leftTop;
        m_card[i].setGlowTexCoord(&s_texCoord);
    }
}

THUMB void CasinoPokerDraw::setCardPosition(int index, dss::Fix32Vector3 pos)
{
    m_card[index].setPosition(pos);
}

THUMB dss::Fix32 CasinoPokerDraw::getDistance()
{
    return m_card_distance;
}

THUMB dss::Fix32 CasinoPokerDraw::getSpace()
{
    return m_card_space;
}

THUMB void CasinoPokerDraw::setCardAngle(int index, int angle)
{
    m_card[index].setAngle(angle);
}

THUMB void CasinoPokerDraw::setEffect(int index)
{
    m_card[index].setEffect();
}

THUMB void CasinoPokerDraw::setCardVisible(int index, bool visible)
{
    m_card[index].setVisible(visible);
}

THUMB void CasinoPokerDraw::unkfunc_dqv_02129188(int index, int value)
{
    m_card[index].setAlpha(value);
    if (index == 0) {
        unk_c54 = value;
    }
}

THUMB unsigned char CasinoPokerDraw::unkfunc_dqv_021291b0()
{
    return unk_c54;
}

THUMB PokerCardPolygon::PokerCardPolygon()
{
    angle_ = 0;
}

THUMB PokerCardPolygon::~PokerCardPolygon()
{
}

THUMB void PokerCardPolygon::draw()
{
    if (alpha_ == 0 || !enable_) {
        return;
    }
    func_0206adcc();
    func_0206dcf0();
    G3_PushMtx();
    G3_Translate(position_.vx.value, position_.vy.value, position_.vz.value);
    G3_RotZ(FX_SinIdx(angle_), FX_CosIdx(angle_));
    G3_Scale(scale_.vx.value, scale_.vy.value, scale_.vz.value);
    G3_MaterialColorDiffAmb(0x7fff, 0x4210, 1);
    G3_MaterialColorSpecEmi(0x4210, 0, 0);
    if (texture_) {
        ((TextureObject*)texture_)->setTexImageParam();
        ((TextureObject*)texture_)->setTexPlttBase();
    } else {
        disableTexture();
    }
    setPolygonAttr();
    G3_Begin(1);
    for (int i = 0; i < 4; i++) {
        G3_Color(0x7fff);
        G3_TexCoord(texCoord_.v[i].vx.value, texCoord_.v[i].vy.value);
        G3_Vtx(vertex_.v[i].vx.value, vertex_.v[i].vy.value, vertex_.v[i].vz.value);
    }
    G3_End();
    G3_PopMtx(1);
}

// The original TU also emitted RenderObject3D's weak vtable (merged with main's by the linker).
// Our headers keep it external, so this dead-stripped stand-in recreates that 0x3C vtable for the data layout.
struct CasinoPokerDrawWeakVtable : RenderObject, Position {
};

void CasinoPokerDraw_weakVtable()
{
    CasinoPokerDrawWeakVtable unused;
}

#include "main/dss/DssVectorDefault.hpp"
