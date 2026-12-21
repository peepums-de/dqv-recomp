// Dragon Quest V: from DQIV-DECOMP's src/main/effect/ScreenEffectRiremito.cpp, changed to DQV's
// (DQV keeps ScreenEffectRanaruta and the next effect in another file, after ScreenEffectCamera)
#include "main/effect/ScreenEffectRiremito.hpp"
#include "main/dss/Display.hpp"
#include "main/effect/ScreenEffectCamera.hpp"
#include "main/dss/BgBuffer.hpp"
#include "main/object/DSSAObject.hpp"
#include "nnsys/g3d.hpp"
#include "nitro/g3.hpp"
#include "nitro/fx/fx_trig.h"

THUMB void ScreenEffectRiremito::start()
{
    columns_ = 1;
    rows_ = 1;
    alpha_ = 31;
    scale_ = dss::Fix32(0x8000);
    unk_20 = 0xffff;
    unk_28 = 0x8000;
    for (int i = 0; i < 8; i++) {
        unk_30[i] = 0;
    }
    angle_ = 0;
    unk_2c = 0x8000;
    frame_ = 0;
    unk_5c = 0;
    ScreenEffect::start();
}

THUMB void ScreenEffectRiremito::draw()
{
    unkfunc_0202c6e8();
}

THUMB bool ScreenEffectRiremito::isEnd()
{
    return frame_ > 60 || unk_30[0] > 60;
}

#pragma push
#pragma opt_unroll_instr_count 127
#pragma opt_unroll_loops on
THUMB void ScreenEffectRiremito::unkfunc_0202c6e8()
{
    if (flag_.check(2) != false) {
        dss::g_DISPLAYPLUGIN_DOUBLE3D.SetBlur(4, 0xc);
        alpha_ = 31;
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
        unk_2c = (frame_ * 10) >> 1;
        frame_++;
        angle_ += 20;
        if (angle_ >= 0x10000) {
            angle_ -= 0x10000;
        }
        int polygonID = 0;
        for (int i = 0; i < 2; i++) {
            for (int k = 0; k < 4; k++) {
                int dx;
                int dy = frame_ * ((i + 1) * 10);
                dx = dy * 3;
                int corner;
                if (i == 1) {
                    corner = k;
                } else {
                    corner = 3 - k;
                }
                G3_PushMtx();
                switch (corner) {
                    case 0:
                        G3_Translate(dx + tiles_[0].x, dy + tiles_[0].y, tiles_[0].z);
                        break;
                    case 1:
                        G3_Translate(dx + tiles_[0].x, tiles_[0].y - dy, tiles_[0].z);
                        break;
                    case 2:
                        G3_Translate(tiles_[0].x - dx, tiles_[0].y - dy, tiles_[0].z);
                        break;
                    case 3:
                        G3_Translate(tiles_[0].x - dx, dy + tiles_[0].y, tiles_[0].z);
                        break;
                }
                G3_RotZ(FX_SinIdx(angle_), FX_CosIdx(angle_));
                G3_Scale(0x8000, 0x8000, 0x8000);
                int alpha = 15 - k * 4 - (frame_ >> 3);
                if (alpha < 0) {
                    alpha = 0;
                }
                alpha_ = alpha;
                setPolygonParams(polygonID);
                polygonID++;
                G3_Begin(1);
                int v = 3;
                do {
                    G3_Color(0x7fff);
                    G3_TexCoord(tiles_[0].texCoord[3 - v][0], tiles_[0].texCoord[3 - v][1]);
                    G3_Vtx(tiles_[0].vertex[3 - v].vx, tiles_[0].vertex[3 - v].vy, tiles_[0].vertex[3 - v].vz);
                    v--;
                } while (v >= 0);
                G3_PopMtx(1);
            }
        }
    }
}

#pragma pop
