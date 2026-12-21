// Dragon Quest V: from DQIV-DECOMP's src/ov009/casino/Casino_SlotReel.cpp, changed to DQV's:
// Thumb, one reel size (the sizes and speeds are constants), the images
// come from the slot_drum table (getDrum, getImage) instead of the
// machine's tables, and getImageNum takes a row
#include "ov009/casino/Casino_SlotReel.hpp"
#include "main/data/LevelData.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/status/HaveEquipment.hpp"

THUMB Casino_SlotReel::Casino_SlotReel()
{
    m_roll_count = 0;
    m_roll_pos = 0;
    m_roll_first_pos = 0;
    m_roll_stop_pos = -1;
    m_roll_state = ROLLING;
    m_roll_spd = 0;
    deBoostPosition_ = 0;
    deBoostFlag_ = 0;
}

THUMB Casino_SlotReel::~Casino_SlotReel()
{
}

THUMB void Casino_SlotReel::setReel(int type)
{
    m_roll_count = 0;
    m_roll_spd = 0;
    m_roll_state = ROLLING;
    m_slot_tbl_type = type;
    m_roll_stop_pos = -1;
    m_roll_first_pos = 0x10000;
    m_roll_pos = 0x10000;
    m_drum_top = 0;
    unsigned int count = SlotDrumData::s_table.count_;
    for (unsigned int i = 0; i < count; i++) {
        SlotDrumRecord* drum = (SlotDrumRecord*)SlotDrumData::s_table.get(i, SlotDrumData::s_buffer, SlotDrumData::s_file, SlotDrumData::s_arg);
        if (drum->type_ - 1 == type) {
            m_drum_top = i;
            return;
        }
    }
}

THUMB void Casino_SlotReel::setStopImageNum(int num)
{
    num += (num >= REEL_IMG_NUM) ? -REEL_IMG_NUM : 0;
    num += (num < 0) ? REEL_IMG_NUM : 0;
    setStopPosition(num * REEL_IMG_SIZE);
}

THUMB void Casino_SlotReel::setStopPosition(int position)
{
    m_roll_stop_pos = position;
    int count = searchDeBoost(ROLL_UNDER_SPD);
    deBoostPosition_ = m_roll_stop_pos - count * REEL_IMG_SIZE;
    if (deBoostPosition_ < 0) {
        deBoostPosition_ += 0x10000;
    }
    deBoostFlag_ = 0;
}

THUMB void Casino_SlotReel::resetReel()
{
    m_roll_spd = 0;
    m_roll_state = ROLLING;
    m_roll_count = 0;
    m_sub_roll_count = 0;
    m_roll_first_pos = m_roll_pos;
    m_roll_stop_pos = -1;
    deBoostPosition_ = 0;
    deBoostFlag_ = 0;
}

THUMB Casino_SlotReel::SLOT_ROLL_STATE Casino_SlotReel::scrollReel()
{
    if (m_roll_state == ROLLING) {
        rollSpeedUp();
        reelRolling();
        if (deBoostFlag_ && m_roll_count >= 3) {
            if (checkPassingPoint(deBoostPosition_)) {
                if (m_sub_roll_count + 1 <= m_roll_count) {
                    m_roll_state = BRAKE;
                }
            }
        } else {
            m_sub_roll_count = m_roll_count;
        }
    } else if (m_roll_state == BRAKE) {
        rollSpeedDown();
        reelRolling();
        if (checkPassingPoint(m_roll_stop_pos) && m_roll_spd == ROLL_UNDER_SPD) {
            SoundManager::playSe(0x159, 0);
            m_roll_state = STOP;
            m_roll_pos = m_roll_stop_pos;
        }
    } else if (m_roll_state == STOP) {
        return m_roll_state;
    }
    if (checkPassingPoint(m_roll_first_pos)) {
        m_roll_count++;
    }
    return m_roll_state;
}

THUMB void Casino_SlotReel::rollSpeedUp()
{
    if (m_roll_spd >= ROLL_TOP_SPD) {
        return;
    }
    int speed = m_roll_spd + ROLL_UNDER_SPD;
    m_roll_spd = speed + (speed >> 4);
    if (m_roll_spd > ROLL_TOP_SPD) {
        m_roll_spd = ROLL_TOP_SPD;
    }
}

THUMB void Casino_SlotReel::rollSpeedDown()
{
    if (m_roll_spd <= ROLL_UNDER_SPD) {
        return;
    }
    m_roll_spd -= m_roll_spd >> 5;
    if (m_roll_spd < ROLL_UNDER_SPD) {
        m_roll_spd = ROLL_UNDER_SPD;
    }
}

THUMB void Casino_SlotReel::reelRolling()
{
    m_roll_pos += m_roll_spd;
    if (m_roll_pos > 0x10000) {
        m_roll_pos -= 0x10000;
    }
}

THUMB bool Casino_SlotReel::checkPassingPoint(int point)
{
    int prev = m_roll_pos - m_roll_spd;
    if (prev < 0) {
        if (m_roll_pos >= point || prev + 0x10000 <= point) {
            return true;
        }
    } else if (m_roll_pos >= point && prev <= point) {
        return true;
    }
    return false;
}

THUMB int Casino_SlotReel::getImageNum(int row)
{
    int num = m_roll_pos / REEL_IMG_SIZE;
    if (m_roll_pos % REEL_IMG_SIZE > REEL_IMG_SIZE >> 1) {
        num++;
    }
    switch (row) {
    case 2:
        num--;
        if (num < 0) {
            num += REEL_IMG_NUM;
        }
        break;
    case 1:
        num++;
        if (num > REEL_IMG_NUM) {
            num -= REEL_IMG_NUM;
        }
        break;
    }
    return num;
}

THUMB int Casino_SlotReel::searchDeBoost(int speed)
{
    int current = ROLL_TOP_SPD;
    int distance = 0;
    for (;;) {
        if (current <= speed) {
            break;
        }
        current -= current >> 5;
        distance += current;
    }
    return (distance + ROLL_TOP_SPD) / REEL_IMG_SIZE + 1;
}

THUMB SlotDrumRecord* Casino_SlotReel::getDrum(int offset)
{
    return (SlotDrumRecord*)SlotDrumData::s_table.get(m_drum_top + offset, SlotDrumData::s_buffer, SlotDrumData::s_file, SlotDrumData::s_arg);
}

// the drum runs the other way: position num is record 16 - num
THUMB int Casino_SlotReel::getImage(int num)
{
    if (num != 0) {
        num -= REEL_IMG_NUM;
    }
    int offset = status::HaveEquipment::getAbsoluteValue(num);
    switch (m_reel_no) {
    case 0:
        return getDrum(offset)->image0_;
    case 1:
        return getDrum(offset)->image1_;
    case 2:
        return getDrum(offset)->image2_;
    case 3:
        return getDrum(offset)->image3_;
    case 4:
        return getDrum(offset)->image4_;
    }
    return 0;
}
