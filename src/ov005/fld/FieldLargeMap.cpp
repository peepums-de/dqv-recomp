// Dragon Quest V: from DQIV-DECOMP's src/ov001/window/FieldLargeMap.cpp, changed to DQV's
// (Thumb, in the world map overlay ov005): the large map Y shows on the upper
// screen. DQV loads its texture from a file (largemap.tex) and replaces map
// blocks for the castle, the bridge, the magma and the suimon by story flags.
#include "ov001/window/UnkFieldMap.hpp"
#include "ov001/fld/FieldSystem.hpp"
#include "main/data/FileLoader.hpp"
#include "main/dss/UnkMemory.hpp"
#include "main/global/DqvGlobal.hpp"
#include "nitro/os.hpp"

// the point's offset on the map
static int s_pointOffsetX = -2;
static int s_pointOffsetY = 2;
// the map blocks the story flags replace (DQIV's tables, other places); the
// suimon table has two more blocks (1, 0x10) and (2, 0x10) that loadSpecialBlock
// never reaches (it checks four): DQV's data, and the reason the table is laid
// out last (48 bytes in mwcc's size order)
static const dss::Vector2<int> s_castleBlock[4] = {
    dss::Vector2<int>(0xb, 2), dss::Vector2<int>(0xc, 2), dss::Vector2<int>(0xb, 3), dss::Vector2<int>(0xc, 3),
};
static const dss::Vector2<int> s_bridgeBlock(0x13, 9);
static const dss::Vector2<int> s_magmaBlock[4] = {
    dss::Vector2<int>(0x1b, 0xe), dss::Vector2<int>(0x1c, 0xe), dss::Vector2<int>(0x1b, 0xf), dss::Vector2<int>(0x1c, 0xf),
};
static const dss::Vector2<int> s_suimonBlock[6] = {
    dss::Vector2<int>(1, 0xe), dss::Vector2<int>(2, 0xe), dss::Vector2<int>(1, 0xf), dss::Vector2<int>(2, 0xf),
    dss::Vector2<int>(1, 0x10), dss::Vector2<int>(2, 0x10),
};

THUMB FieldLargeMap::FieldLargeMap()
{
}

THUMB FieldLargeMap::~FieldLargeMap()
{
}

THUMB void FieldLargeMap::open(Render* render)
{
    render_ = render;
    load();
}

THUMB void FieldLargeMap::close()
{
    mapSprite_.detachRender();
    pointSprite_.detachRender();
    mapSprite_.unload();
    pointSprite_.unload();
}

THUMB void FieldLargeMap::load()
{
    char path[0x80];
    pointSprite_.setTexCoords(0, 0, 0x20, 0x20);
    dss::sprintf_s(path, sizeof(path), "data/field/large/largemap.tex");
    mapSprite_.loadFile(path, 0);
    mapSprite_.attachRender(render_);
    mapSprite_.setSubScreen();
    mapSprite_.setPolygonID(0x3e);
    mapSprite_.setDepth(0x10);
    mapSprite_.setAlpha(0);
    dss::sprintf_s(path, sizeof(path), "data/field/2d/point.tex");
    pointSprite_.loadFile(path, 0);
    pointSprite_.attachRender(render_);
    pointSprite_.setSubScreen();
    pointSprite_.setPolygonID(0x34);
    pointSprite_.setDepth(0x18);
    pointSprite_.setAlpha(0);
    pointSprite_.setEnabled(1);
    pointSprite_.freeVram();
    mapSprite_.freeVram();
    place();
}

THUMB int FieldLargeMap::loadSpecialBlock(int x, int y, void* buffer)
{
    if (data_020d432c.check(0x82)) {
        for (int i = 0; i < 4; i++) {
            if (x == s_castleBlock[i].vx && y == s_castleBlock[i].vy) {
                dss::g_File.readOffset_ = i << 10;
                dss::g_File.read("data/field/large/castle.bin", buffer, 0);
                return 1;
            }
        }
    }
    if (data_020d432c.check(0x82)) {
        if (s_bridgeBlock.vx == x && s_bridgeBlock.vy == y) {
            dss::g_File.readOffset_ = 0;
            dss::g_File.read("data/field/large/bridge.bin", buffer, 0);
            return 1;
        }
    }
    if (data_020d432c.check(0x176)) {
        for (int i = 0; i < 4; i++) {
            if (x == s_magmaBlock[i].vx && y == s_magmaBlock[i].vy) {
                dss::g_File.readOffset_ = i << 10;
                dss::g_File.read("data/field/large/magma.bin", buffer, 0);
                return 1;
            }
        }
    }
    if (data_020d432c.check(0xde)) {
        for (int i = 0; i < 4; i++) {
            if (x == s_suimonBlock[i].vx && y == s_suimonBlock[i].vy) {
                dss::g_File.readOffset_ = i << 10;
                dss::g_File.read("data/field/large/suimon.bin", buffer, 0);
                return 1;
            }
        }
    }
    return 0;
}

THUMB void FieldLargeMap::loadMapBlocks(int x, int y)
{
    char* src[8];
    void* buffer[8];
    char* dst = (char*)mapSprite_.getTextureData();
    for (int i = 0; i < 8; i++) {
        buffer[i] = dssAlloc(&g_appHeap, 0x400, 0x20);
    }
    int by;
    for (int j = 0; j < 6; j++) {
        int bx;
        by = y + j;
        if (by < 0) {
            by += 0x20;
        }
        if (by >= 0x20) {
            by -= 0x20;
        }
        for (int i = 0; i < 8; i++) {
            bx = x + i;
            if (bx < 0) {
                bx += 0x20;
            }
            if (bx >= 0x20) {
                bx -= 0x20;
            }
            dss::g_File.readSize_ = 0x400;
            if (loadSpecialBlock(bx, by, buffer[i]) == 0) {
                dss::g_File.readOffset_ = (bx << 10) + (by << 15);
                dss::g_File.read("data/field/large/largemap.bin", buffer[i], 0);
            }
            src[i] = (char*)buffer[i];
        }
        for (int k = 0; k < 0x20; k++) {
            for (int i = 0; i < 8; i++) {
                dss::memcpy(dst, src[i], 0x20);
                dst += 0x20;
                src[i] += 0x20;
            }
        }
    }
    DC_CleanAll();
    for (int i = 0; i < 8; i++) {
        dssFree(&g_appHeap, buffer[i]);
    }
}

THUMB void FieldLargeMap::place()
{
    dss::Fix32Vector3 pos = unkfunc_dqv_ov005_02130e54()->getPosition();
    int x = (pos.vx.value + 0x40000) / 0x80000 - 4;
    int y = (pos.vy.value + 0x40000) / 0x80000 - 3;
    loadMapBlocks(x, y);
    OS_Wait();
    mapSprite_.allocVram();
    mapSprite_.transferToVram();
    int px = pos.vx.value - (x << 19);
    int py = pos.vy.value - (y << 19);
    px /= 0x4000;
    py /= 0x4000;
    pointSprite_.allocVram();
    pointSprite_.transferToVram();
    pointSprite_.setSize(0x20, 0x20);
    pointSprite_.setPosition(px + s_pointOffsetX, s_pointOffsetY + (py - 0x20));
    pointX_ = px;
    pointY_ = py;
}

THUMB void FieldLargeMap::setAlpha(unsigned char alpha)
{
    mapSprite_.setAlpha(alpha);
    pointSprite_.setAlpha(alpha);
}

THUMB void FieldLargeMap::update()
{
    pointSprite_.setPosition(pointX_ + s_pointOffsetX, s_pointOffsetY + (pointY_ - 0x20));
}
