// Dragon Quest V: from DQIV-DECOMP's src/main/dss/Pad.cpp, changed to DQV's: keys that stay live
// while a record plays, records played from a file block by block (ended by 0xFFFF), no debug
// start of a record (startRecord does nothing), L and R masked together, a switch that turns the
// keys off
#include "main/dss/Pad.hpp"
#include "main/dss/DssCore.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/data/FileLoader.hpp"
#include "main/menu/MenuManager.hpp"
#include "nitro/os.hpp"
#include "nitro/pad.h"

dss::Pad dss::g_Pad;
static unsigned short g_padRecordBuffer[7201];  // recorded keys (DQV: ended by 0xFFFF)
static int s_keysOff = 0x120071fe;  // DQV: 0x1200F1FE once turned off

ARM void unkfunc_dqv_0204b5fc(int flag)
{
    if (flag) {
        s_keysOff |= 0x8000;
    }
}

ARM int unkfunc_dqv_0204b61c()
{
    return s_keysOff == 0x1200f1fe;
}

ARM void dss::Pad::init()
{
    maskL_ = 0;
    mode_ = 0;
    playIndex_ = 0;
    recordCount_ = 0;
    setMaskL(0);
}

ARM void dss::Pad::readKeys()
{
    unsigned short keys = PAD_Read();
    if ((keys & (PAD_KEY_UP | PAD_KEY_DOWN)) == (PAD_KEY_UP | PAD_KEY_DOWN)) {
        keys ^= PAD_KEY_DOWN;
    }
    if ((keys & (PAD_KEY_RIGHT | PAD_KEY_LEFT)) == (PAD_KEY_RIGHT | PAD_KEY_LEFT)) {
        keys ^= PAD_KEY_LEFT;
    }
    if (unkfunc_dqv_0204b61c()) {
        keys = 0;
    }
    switch (mode_) {
    case 0:
        break;  // DQV: no debug start of a record
    case 1:
        if (wait_ != 0) {
            g_DebugConsole.printf(0x18, 0x17, "REC WAIT");
            keys = 0;
            wait_--;
        } else {
            g_DebugConsole.printf(0x18, 0x17, "REC %4d", 7200 - recordCount_);
            if (PAD_DetectFold()) {
                stopRecord();
            }
            if (keys & PAD_BUTTON_START) {
                stopRecord();
            }
            if (mode_ == 1) {
                recordKeys(keys);
                if (recordCount_ == 7200) {
                    if (unk_0c) {
                        startRecord();
                        return;
                    }
                    stopRecord();
                }
            }
        }
        break;
    case 2:
        if (wait_ != 0) {
            g_DebugConsole.printf(0x17, 0x17, "PLAY WAIT");
            keys = 0;
            wait_--;
        } else {
            g_DebugConsole.printf(0x17, 0x17, "PLAY %4d", playCount_ + 1);
            g_DebugConsole.printf(0x17, 0x16, "%4d/%4d", playIndex_, recordCount_);
            if (PAD_DetectFold()) {
                stopPlay();
            }
            if (keys & PAD_BUTTON_START) {
                stopPlay();
            }
            if (mode_ == 2) {
                unsigned short live = liveKeys_;
                unsigned short play = getPlayKeys() & (unsigned short)(live ^ 0xffff);
                unsigned short mine = keys & live;
                keys = mine | play;
            }
        }
        break;
    }
    trig_ = keys & (keys ^ cont_);
    release_ = cont_ & (keys ^ cont_);
    cont_ = keys;
    for (unsigned int i = 0; i < 12; i++) {
        if (pad() & (1 << i)) {
            repeat_ &= ~(1 << i);
            if (repeatTimer_[i] == 0) {
                repeatTimer_[i] = 0x200000;
                repeat_ |= 1 << i;
            } else {
                if (repeatTimer_[i] & 0x80000000) {
                    repeat_ |= 1 << i;
                }
                repeatTimer_[i] <<= 1;
                if (repeatTimer_[i] == 0) {
                    repeatTimer_[i] = 0x2000000;
                }
            }
        } else {
            repeat_ &= ~(1 << i);
            repeatTimer_[i] = 0;
        }
    }
    if ((pad() & PAD_KEY_UP) && (pad() & PAD_KEY_RIGHT)) {
        dir_ = 1;
        return;
    }
    if ((pad() & PAD_KEY_RIGHT) && (pad() & PAD_KEY_DOWN)) {
        dir_ = 3;
        return;
    }
    if ((pad() & PAD_KEY_DOWN) && (pad() & PAD_KEY_LEFT)) {
        dir_ = 5;
        return;
    }
    if ((pad() & PAD_KEY_LEFT) && (pad() & PAD_KEY_UP)) {
        dir_ = 7;
        return;
    }
    if ((pad() & PAD_KEY_UP) && (pad() & PAD_KEY_UP)) {
        dir_ = 0;
        return;
    }
    if ((pad() & PAD_KEY_RIGHT) && (pad() & PAD_KEY_RIGHT)) {
        dir_ = 2;
        return;
    }
    if ((pad() & PAD_KEY_DOWN) && (pad() & PAD_KEY_DOWN)) {
        dir_ = 4;
        return;
    }
    if ((pad() & PAD_KEY_LEFT) && (pad() & PAD_KEY_LEFT)) {
        dir_ = 6;
    }
}

ARM void dss::Pad::update()
{
    readKeys();
    if (maskL_ == 0) {
        return;
    }
    mask_ = 0xfdff;
    if (!(PAD_Read() & PAD_BUTTON_L)) {
        return;
    }
    // DQV: the keys read directly while L is held, then until R is let go
    do {
        mask_ = 0xfcff;
        unsigned short keys = PAD_Read();
        OS_Wait();
        if (keys & PAD_BUTTON_R) {
            break;
        }
        if (!(keys & PAD_BUTTON_L)) {
            break;
        }
    } while (!isResetComboHeld());
    unsigned short keys;
    do {
        keys = PAD_Read();
        OS_Wait();
    } while (keys & PAD_BUTTON_R);
}

ARM int dss::Pad::pad()
{
    return cont_ & mask_;
}

ARM int dss::Pad::padDir()
{
    return dir_;
}

ARM int dss::Pad::edge()
{
    return trig_ & mask_;
}

ARM int dss::Pad::repeat()
{
    return repeat_ & mask_;
}

ARM int dss::Pad::isResetComboHeld()
{
    return cont_ == (PAD_BUTTON_L | PAD_BUTTON_R | PAD_BUTTON_SELECT | PAD_BUTTON_START);
}

ARM void dss::Pad::setMaskL(int flag)
{
    maskL_ = flag;
    if (flag) {
        mask_ = 0xfcff;  // DQIV: 0xfdff
    } else {
        mask_ = 0xffff;
    }
}

ARM void dss::Pad::startRecord()
{
}

ARM void dss::Pad::stopRecord()
{
    g_DebugConsole.printf(0x18, 0x17, "        ");
    mode_ = 0;
}

ARM int dss::Pad::loadPlayBlock()
{
    int size = 0;
    if (filePlay_ == 0) {
        stopPlay();
        return size;
    }
    dss::memset(g_padRecordBuffer, 0xff, sizeof(g_padRecordBuffer));
    int offset = fileBlock_ * 14400;
    if (unk_98 == 0) {
        size = g_File.readRange(fileName_, g_padRecordBuffer, offset, 14400, 0);
    }
    fileBlock_++;
    if (g_padRecordBuffer[0] == 0xffff) {
        stopPlay();
        return 0;
    }
    recordCount_ = size / 2;
    startPlay();
    return size;
}

ARM void dss::Pad::startPlay(unsigned short liveKeys)
{
    liveKeys_ = liveKeys;
    mode_ = 2;
    playIndex_ = 0;
    playCount_ = 0;
    wait_ = 60;
}

ARM void dss::Pad::startPlay()
{
    liveKeys_ = 0;
    mode_ = 2;
    playIndex_ = 0;
    playCount_ = 0;
    wait_ = 60;
}

ARM void dss::Pad::restartPlay()
{
    mode_ = 2;
    playIndex_ = 0;
    playCount_++;
}

ARM unsigned short dss::Pad::getPlayKeys()
{
    unsigned short keys = g_padRecordBuffer[playIndex_++];
    if (keys == 0xffff) {
        if (filePlay_) {
            loadPlayBlock();
            return 0;
        }
        restartPlay();
        keys = 0;
    }
    return keys;
}

ARM void dss::Pad::recordKeys(unsigned short keys)
{
    g_padRecordBuffer[recordCount_++] = keys;
    g_padRecordBuffer[recordCount_] = 0xffff;
}

ARM void dss::Pad::stopPlay()
{
    g_DebugConsole.printf(0x17, 0x17, "         ");
    g_DebugConsole.printf(0x17, 0x16, "         ");
    mode_ = 0;
}

ARM void dss::Pad::clearRecord()
{
    recordCount_ = 0;
}

ARM void dss::Pad::addRecordKeys(unsigned short keys, int count)
{
    for (int i = 0; i < count; i++) {
        g_padRecordBuffer[recordCount_++] = keys;
    }
    g_padRecordBuffer[recordCount_] = 0xffff;
}

ARM void dss::Pad::addRecordPresses(unsigned short keys, int count)
{
    for (int i = 0; i < count; i++) {
        addRecordKeys(keys, 10);
        addRecordKeys(0, 10);
    }
}
