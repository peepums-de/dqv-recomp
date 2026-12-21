// Dragon Quest V: not in DQIV (main 0x0203092C-0x02030B24). data_020c3d30, a
// jingle (the inn's, the church's, the casino's...) played over the music:
// the music stops for it and comes back after it.
#include "main/global/DqvGlobal.hpp"
#include "main/sound/SoundManager.hpp"

DqvUnk020c3d30 data_020c3d30;

THUMB void DqvUnk020c3d30::reset()
{
    unk_08 = 0;
    unk_0c = 0;
    unk_10 = 0;
    unk_14 = 0;
    unk_1c = 0;
    unk_18 = -1;
    unk_20 = 0;
    unk_00 = 0;
    unk_04 = 0;
}

THUMB void DqvUnk020c3d30::unkfunc_dqv_02030944(int sound, int a)
{
    unk_20 = 1;
    unk_04 = 1;
    unk_08 = sound;
    unk_18 = 0;
    unk_10 = 30;
    unk_1c = SoundManager::bgmIndex_;
    unk_00 = a;
    switch (unk_08) {
    case 1:
        unk_0c = 0x2D;
        unk_14 = 200;
        unk_04 = 0;
        break;
    case 2:
        unk_0c = 0x24;
        unk_14 = 420;
        break;
    case 3:
        unk_0c = 0x25;
        unk_14 = 480;
        unk_10 = 30;
        break;
    case 4:
    case 18:
        unk_10 = 60;
        unk_0c = 0x26;
        unk_14 = 240;
        unk_04 = 0;
        break;
    case 5:
        unk_0c = 0x30;
        unk_14 = 2460;
        break;
    case 6:
        unk_0c = 0x31;
        unk_14 = 300;
        unk_04 = 0;
        break;
    case 7:
        unk_0c = 0x32;
        unk_14 = 1260;
        unk_04 = 0;
        break;
    case 8:
        unk_0c = 0x27;
        unk_14 = 200;
        break;
    case 9:
        unk_0c = 0x28;
        unk_14 = 530;
        break;
    case 10:
        unk_0c = 0x29;
        unk_14 = 1320;
        break;
    case 11:
        unk_0c = 0x2A;
        unk_14 = 180;
        break;
    case 12:
        unk_0c = 0x2B;
        unk_14 = 150;
        break;
    case 13:
        unk_0c = 0x2C;
        unk_14 = 240;
        break;
    case 14:
        unk_0c = 0x2E;
        unk_14 = 120;
        break;
    case 15:
        unk_0c = 0x2F;
        unk_14 = 150;
        break;
    case 16:
        unk_0c = 0x33;
        unk_14 = 1620;
        break;
    case 17:
        unk_0c = 0x34;
        unk_14 = 300;
        break;
    case 19:
        unk_0c = 0x25;
        unk_14 = 480;
        unk_10 = 0;
        break;
    }
    if (unk_00 == 1) {
        SoundManager::play(unk_0c, 5);
    }
}

THUMB void DqvUnk020c3d30::unkfunc_dqv_02030a84()
{
    if (unk_18 == unk_10) {
        if (unk_00 == 0) {
            if (unk_1c != 0) {
                SoundManager::restart_ = unk_04;
            }
            SoundManager::play(unk_0c, 5);
        }
        unk_18++;
    } else if (unk_18 < unk_14) {
        unk_18++;
    } else if (unk_18 == unk_14) {
        if (unk_00 == 1) {
            SoundManager::stopBgm(0);
        }
        unk_18++;
    } else if (unk_18 > unk_14) {
        unk_18 = 0;
        unk_20 = 0;
        if (unk_08 != 4 && unk_08 != 11 && unk_00 == 0 && unk_1c != 0) {
            SoundManager::play(unk_1c, 5);
        }
    }
}

THUMB void DqvUnk020c3d30::unkfunc_dqv_02030b04(int a)
{
    if (SoundManager::bgmIndex_ != 0) {
        SoundManager::restart_ = 1;
        SoundManager::startFade(a);
    }
}
