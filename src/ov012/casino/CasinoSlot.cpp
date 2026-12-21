// Dragon Quest V: from DQIV-DECOMP's src/ov009/casino/CasinoSlot.cpp, changed to DQV's:
// Thumb (getStageName ARM), five reels and nine lines, three stages by the
// coin's worth, won lines blink their lamps and light the payout table's
// row (the stage objects below are CasinoStage's)
#pragma ipa file
#include "ov009/casino/CasinoStage.hpp"         // (FLDObject's ARM asm: before the Thumb pragma)
#pragma thumb on  // (the header's inline destructor, generated here, is Thumb)
#include "ov009/casino/CasinoSlot.hpp"
#include "ov009/casino/Casino_Slot.hpp"
#include "ov009/casino/CasinoCamera.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"

#define REEL_INDEX 0x209                        // the reels: five a reel set
#define LAMP_OFF_INDEX 0x1f5                    // a line's lamp, off
#define LAMP_ON_INDEX 0x1f8                     // and on

static char stageNameSlot100[] = "ev09";
static char stageNameSlot[] = "ev07";
static char stageNameSlot10[] = "ev08";

#pragma explicit_zero_data on
static short cameraAngleX = -910;
static short cameraAngleY = 0;
static short cameraAngleZ = 0;
char* CasinoSlot::stageSlot10 = stageNameSlot10;
static int lampBlinkFrame = 64;
char* CasinoSlot::stageSlot100 = stageNameSlot100;
static float cameraDistance = 37.48f;
char* CasinoSlot::stageSlot = stageNameSlot;
#pragma explicit_zero_data reset

THUMB CasinoSlot::CasinoSlot()
{
}

THUMB CasinoSlot* CasinoSlot::getSingleton()
{
    static CasinoSlot casinoSlot;
    return &casinoSlot;
}

THUMB void CasinoSlot::initialize()
{
    dss::Vector3<short> angle(cameraAngleX, cameraAngleY, cameraAngleZ);
    dss::Fix32 distance(cameraDistance);
    CasinoCamera* camera = CasinoCamera::getSingleton();
    camera->camera_.m_camera0.setDistance(distance);
    camera->camera_.m_camera1.setDistance(distance);
    CasinoCamera::getSingleton()->camera_.setRotXYZ(angle);
    CasinoCamera::getSingleton()->camera_.m_cameraNo = 1;
    CasinoCamera::getSingleton()->camera_.unk_d0 = 0;
    CasinoCamera::getSingleton()->camera_.unk_d4 = 0;
    camera = CasinoCamera::getSingleton();
    camera->camera_.m_camera0.setFOV2(12);
    camera->camera_.m_camera1.setFOV2(12);
    hideReels();
    m_bingo_level = 2;
    MaterielMenu_WINDOW_MANAGER::getSingleton()->openMaterielWindow(0x2c);
}

THUMB void CasinoSlot::terminate()
{
}

THUMB void CasinoSlot::execute()
{
    for (int i = 0; i < 9; i++) {
        Casino_Slot::getSingleton();            // unused (as shipped)
        if (m_bingo_line[i]) {
            int count = m_bingo_counter[i] + 1;
            int half = lampBlinkFrame / 2;
            m_bingo_counter[i] = count;
            if (half - 1 == count) {
                setLineLampOn(i);
            }
            if (lampBlinkFrame == m_bingo_counter[i]) {
                setLineLampOff(i);
                m_bingo_counter[i] = 0;
            }
        }
    }
}

THUMB void CasinoSlot::draw()
{
}

// the line's lamps, its row's payout and (100 coins or more) the big lamps
THUMB void CasinoSlot::setLineLampOn(int line)
{
    short row = line % 3;
    short anim = Casino_Slot::getSingleton()->m_slot_machine.m_line_anim[row];
    short payout = anim + 0x233;
    short payoutOff = anim + 0x221;
    short bigOff = anim + 0x245;
    short big = anim + 0x257;
    CasinoStage::getSingleton()->setObjectDraw(line + LAMP_ON_INDEX, 1, 1);
    CasinoStage::getSingleton()->setObjectDraw(line + LAMP_OFF_INDEX, 0, 1);
    CasinoStage::getSingleton()->setObjectDraw(row + LAMP_OFF_INDEX, 0, 1);
    if (m_bingo_level != 2) {
        CasinoStage::getSingleton()->setObjectDraw(payout, 1, 1);
        CasinoStage::getSingleton()->setObjectDraw(payoutOff, 0, 1);
        if (m_bingo_level == 1) {
            CasinoStage::getSingleton()->setObjectDraw(0x202, 1, 1);
            CasinoStage::getSingleton()->setObjectDraw(0x201, 0, 1);
        }
    } else {
        CasinoStage::getSingleton()->setObjectDraw(big, 1, 1);
        CasinoStage::getSingleton()->setObjectDraw(bigOff, 0, 1);
        CasinoStage::getSingleton()->setObjectDraw(0x203, 1, 1);
        CasinoStage::getSingleton()->setObjectDraw(0x202, 0, 1);
        CasinoStage::getSingleton()->setObjectDraw(0x21e, 1, 1);
        CasinoStage::getSingleton()->setObjectDraw(0x21d, 0, 1);
    }
}

THUMB void CasinoSlot::setLineLampOff(int line)
{
    short row = line % 3;
    short anim = Casino_Slot::getSingleton()->m_slot_machine.m_line_anim[row];
    short payout = anim + 0x233;
    short payoutOff = anim + 0x221;
    short bigOff = anim + 0x245;
    short big = anim + 0x257;
    CasinoStage::getSingleton()->setObjectDraw(line + LAMP_ON_INDEX, 0, 1);
    CasinoStage::getSingleton()->setObjectDraw(row + LAMP_OFF_INDEX, 1, 1);
    if (m_bingo_level != 2) {
        CasinoStage::getSingleton()->setObjectDraw(payout, 0, 1);
        CasinoStage::getSingleton()->setObjectDraw(payoutOff, 1, 1);
        if (m_bingo_level == 1) {
            CasinoStage::getSingleton()->setObjectDraw(0x202, 0, 1);
            CasinoStage::getSingleton()->setObjectDraw(0x201, 1, 1);
        }
    } else {
        CasinoStage::getSingleton()->setObjectDraw(big, 0, 1);
        CasinoStage::getSingleton()->setObjectDraw(bigOff, 1, 1);
        CasinoStage::getSingleton()->setObjectDraw(0x203, 0, 1);
        CasinoStage::getSingleton()->setObjectDraw(0x202, 1, 1);
        CasinoStage::getSingleton()->setObjectDraw(0x21e, 0, 1);
        CasinoStage::getSingleton()->setObjectDraw(0x21d, 1, 1);
    }
}

THUMB void CasinoSlot::setSlotType(int type)
{
    m_slot_type = type;
    for (int i = 0; i < 5; i++) {
        setReelDraw(i, 0);
        unkfunc_dqv_0212ac60();
    }
    for (int i = 0; i < 3; i++) {
        m_bingo_line[i] = 0;
        m_bingo_counter[i] = 0;
    }
    setReelDraw(type, 1);
}

THUMB void CasinoSlot::rotReel(int reel, unsigned short position)
{
    dss::Fix32Vector3 rot;
    rot.vx.value = position;
    CasinoStage::getSingleton()->setRotObjectUid(m_reel_id[reel], rot);
}

THUMB char* CasinoSlot::getSlotStageName(int minigame)
{
    if (minigame == 100) {
        return stageSlot100;
    }
    if (minigame == 10) {
        return stageSlot10;
    }
    return stageSlot;
}

THUMB void CasinoSlot::stopEventAnim()
{
    CasinoStage::getSingleton()->stage_.eventAnim(0, 0);
    for (int i = 0; i < 9; i++) {
        m_bingo_line[i] = 0;
        m_bingo_counter[i] = 0;
    }
}

THUMB void CasinoSlot::setReelDraw(int type, int draw)
{
    for (int i = 0; i < 5; i++) {
        int id = type * 5 + REEL_INDEX + i;
        CasinoStage::getSingleton()->setObjectDraw(id, draw, 1);
        if (draw) {
            m_reel_id[i] = id;
        }
    }
}

THUMB void CasinoSlot::setLineLamp(int line, bool flag)
{
    if (flag) {
        CasinoStage::getSingleton()->setObjectDraw(line + LAMP_ON_INDEX, 1, 1);
        CasinoStage::getSingleton()->setObjectDraw(line + LAMP_OFF_INDEX, 0, 1);
    } else {
        CasinoStage::getSingleton()->setObjectDraw(line + LAMP_ON_INDEX, 0, 1);
        CasinoStage::getSingleton()->setObjectDraw(line + LAMP_OFF_INDEX, 1, 1);
    }
}

THUMB void CasinoSlot::hideReels()
{
    for (int i = 0; i < 20; i++) {
        CasinoStage::getSingleton()->setObjectDraw(REEL_INDEX + i, 0, 1);
    }
    unkfunc_dqv_0212ac60();
}

// every lamp off, then the three rows' lamps and the payout table
THUMB void CasinoSlot::unkfunc_dqv_0212ac60()
{
    for (int i = 0; i < 16; i++) {
        CasinoStage::getSingleton()->setObjectDraw(LAMP_OFF_INDEX + i, 0, 1);
    }
    for (int i = 0; i < 74; i++) {
        CasinoStage::getSingleton()->setObjectDraw(0x21d + i, 0, 1);
    }
    for (int i = 0; i < 3; i++) {
        CasinoStage::getSingleton()->setObjectDraw(LAMP_OFF_INDEX + i, 1, 1);
    }
    for (int i = 0; i < 18; i++) {
        CasinoStage::getSingleton()->setObjectDraw(0x21f + i, 1, 1);
    }
    CasinoStage::getSingleton()->setObjectDraw(0x201, 1, 1);
    CasinoStage::getSingleton()->setObjectDraw(0x21d, 1, 1);
}

THUMB void CasinoSlot::setLineBingo(int line)
{
    m_bingo_line[line] = 1;
}

THUMB int CasinoSlot::setBingoAnim(int image, int count)
{
    CasinoStage::getSingleton()->setObjectDraw(0x202, 1, 1);
    int anim = image * 3;
    CasinoStage::getSingleton()->setObjectDraw(0x233 - (count - 2) + anim, 1, 1);
    CasinoStage::getSingleton()->setObjectDraw(0x221 - (count - 2) + anim, 0, 1);
    CasinoStage::getSingleton()->setObjectDraw(0x201, 1, 1);
    return anim - (count - 2);
}

THUMB void CasinoSlot::setBingoLevel(int level)
{
    if (m_bingo_level < level) {
        m_bingo_level = level;
    }
}

// as unkfunc_dqv_0212ac60 with the 10000-coin table, and the stage's event
THUMB void CasinoSlot::unkfunc_dqv_0212ad78()
{
    for (int i = 0; i < 16; i++) {
        CasinoStage::getSingleton()->setObjectDraw(LAMP_OFF_INDEX + i, 0, 1);
    }
    for (int i = 0; i < 74; i++) {
        CasinoStage::getSingleton()->setObjectDraw(0x21d + i, 0, 1);
    }
    for (int i = 0; i < 3; i++) {
        CasinoStage::getSingleton()->setObjectDraw(LAMP_OFF_INDEX + i, 1, 1);
    }
    for (int i = 0; i < 18; i++) {
        CasinoStage::getSingleton()->setObjectDraw(0x243 + i, 1, 1);
    }
    CasinoStage::getSingleton()->setObjectDraw(0x202, 1, 1);
    CasinoStage::getSingleton()->setObjectDraw(0x21d, 1, 1);
    CasinoStage::getSingleton()->setObjectDraw(0x204, 1, 1);
    CasinoStage::getSingleton()->stage_.eventAnim(1, 0);
}

ARM char* CasinoSlot::getStageName()
{
    return stageSlot100;
}
