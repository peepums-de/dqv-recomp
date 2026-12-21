// Dragon Quest V: from DQIV-DECOMP's src/main/effect/ScreenEffectRiremito.cpp (its second
// half), changed to DQV's: DQV keeps these after ScreenEffectCamera, in a file of their own
#include "main/effect/ScreenEffectRiremito.hpp"
#include "main/dss/Display.hpp"
#include "main/effect/ScreenEffectCamera.hpp"
#include "main/dss/BgBuffer.hpp"
#include "main/object/DSSAObject.hpp"
#include "nnsys/g3d.hpp"
#include "nitro/g3.hpp"
#include "nitro/fx/fx_trig.h"

THUMB void ScreenEffectRanaruta::start()
{
    columns_ = 32;
    rows_ = 24;
    alpha_ = 31;
    scale_ = dss::Fix32(0x8000);
    for (int i = 0; i < 10; i++) {
        waveTiles_[i] = 0x180 + i * 2;
    }
    unk_24 = 0;
    unk_20 = 0;
    waveSpeed_ = -250;
    ScreenEffect::start();
}

THUMB void ScreenEffectRanaruta::draw()
{
    if (flag_.check(2) != false) {
        dss::g_DISPLAYPLUGIN_DOUBLE3D.SetBlur(2, 0xe);
        ScreenEffectCamera::getSingleton()->draw();
        {
            VecFx32 scale = { FX32_ONE, FX32_ONE, FX32_ONE };
            VecFx32 trans = { 0, 0, 0 };
            MtxFx33 rot;
            func_02061b88(&rot);
            func_0206ae30(&scale);
            func_02067940(&rot, &data_0210cf28.prmBaseRot);
            data_0210cf28.flag &= ~0xa4;
            func_0206ae08((dss::Fix32Vector3*)&trans);
            func_0206adcc();
        }
        func_0206dcf0();
        for (int i = 1; i < 23; i++) {
            for (int j = 1; j < 31; j++) {
                int index = j + i * 32;
                for (int k = 0; k < 4; k++) {
                    short z = tiles_[index].vertex[k].vz;
                    short average = (tiles_[index - 1].vertex[k].vz + tiles_[index + 1].vertex[k].vz +
                                     tiles_[index - 24].vertex[k].vz + tiles_[index + 24].vertex[k].vz) >> 2;
                    z += (short)(average - z) >> 2;
                    setSharedVertexZ(index, k, z);
                }
            }
        }
        for (int i = 0; i < 32; i++) {
            for (int j = 0; j < 24; j++) {
                int index = j + i * 24;
                G3_PushMtx();
                G3_Scale(0x8000, 0x8000, 0x8000);
                tiles_[index].z += 80;
                if (getDisplayFrame() & 1) {
                    G3_Translate(tiles_[index].x, tiles_[index].y + unk_24, tiles_[index].z);
                } else {
                    G3_Translate(tiles_[index].x, tiles_[index].y - unk_24, tiles_[index].z);
                }
                setPolygonParams(0x18);
                G3_Begin(1);
                for (int k = 0; k < 4; k++) {
                    tiles_[index].vertex[k].vz -= 40;
                    int color = dss::clamp<int>(tiles_[index].vertex[k].vz / 100 + 31, 0, 31);
                    if (isNight_ != 0) {
                        G3_Color((color << 10) | 0x3ff);
                    } else {
                        G3_Color(color | (color << 5) | (31 << 10));
                    }
                    G3_TexCoord(tiles_[index].texCoord[k][0], tiles_[index].texCoord[k][1]);
                    G3_Vtx(tiles_[index].vertex[k].vx, tiles_[index].vertex[k].vy, tiles_[index].vertex[k].vz);
                }
                G3_PopMtx(1);
            }
        }
        unk_20++;
        unk_24++;
        for (int i = 0; i < 10; i++) {
            setSharedVertexZ(waveTiles_[i], 0, waveZ_);
            setSharedVertexZ(waveTiles_[i], 1, waveZ_);
            setSharedVertexZ(waveTiles_[i], 2, waveZ_);
            setSharedVertexZ(waveTiles_[i], 3, waveZ_);
        }
        waveZ_ += waveSpeed_;
        if (waveZ_ < -10000 || (waveZ_ >= -2000 && waveSpeed_ > 0)) {
            waveSpeed_ = -waveSpeed_;
        }
    }
}

THUMB bool ScreenEffectRanaruta::isEnd()
{
    return unk_24 > 60;
}

THUMB void ScreenEffectRanaruta::setSharedVertexZ(int index, int vertex, short z)
{
    int up = index - 24;
    int down = index + 24;
    tiles_[index].vertex[vertex].vz = z;
    switch (vertex) {
        case 0:
            tiles_[up].vertex[1].vz = z;
            tiles_[up + 1].vertex[2].vz = z;
            tiles_[index + 1].vertex[3].vz = z;
            break;
        case 1:
            tiles_[down].vertex[0].vz = z;
            tiles_[index + 1].vertex[2].vz = z;
            tiles_[down + 1].vertex[3].vz = z;
            break;
        case 2:
            tiles_[down - 1].vertex[0].vz = z;
            tiles_[index - 1].vertex[1].vz = z;
            tiles_[down].vertex[3].vz = z;
            break;
        case 3:
            tiles_[index - 1].vertex[0].vz = z;
            tiles_[up - 1].vertex[1].vz = z;
            tiles_[up].vertex[2].vz = z;
            break;
    }
}
