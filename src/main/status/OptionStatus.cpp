// Dragon Quest V: from DQIV-DECOMP's src/main/status/OptionStatus.cpp, changed to DQV's
#include "main/sound/SoundManager.hpp"
#include "main/status/OptionStatus.hpp"
#include "main/sound/Sound.hpp"

status::OptionStatus g_Option;


THUMB status::OptionStatus::OptionStatus()
{
  this->sackSort_ = '\0';
  this->bgmVolume_ = '\x02';
  this->seVolume_ = '\x02';
  this->stereo_ = '\0';
  this->speaker_ = '\0';
  this->battleSpeed_ = '\x02';
  this->button_ = '\x02';
  return;
}

THUMB status::OptionStatus::~OptionStatus()
{
  return;
}

THUMB void status::OptionStatus::initialize()

{
  setBgmVolume(2);
  setSeVolume(2);
  setBattleSpeed(2);
  return;
}


THUMB void status::OptionStatus::setSackSort(char id)

{
  this->sackSort_ = id;
  return;
}

THUMB char status::OptionStatus::getSackSort()

{
  return this->sackSort_;
}


#ifdef DQ5_PC
// The PC's Settings pages show the game's three settings with the app's
// (TownMenu_OPERATION_SETTING's rows: battle speed, music, sounds; 0-4)
extern "C" int PC_GameOption(int which, int value)
{
    if (value >= 0) {
        if (value > 4) {
            value = 4;
        }
        switch (which) {
        case 0:
            g_Option.setBattleSpeed(value);
            break;
        case 1:
            g_Option.setBgmVolume(value);
            break;
        case 2:
            g_Option.setSeVolume(value);
            break;
        }
    }
    switch (which) {
    case 0:
        return g_Option.getBattleSpeed();
    case 1:
        return g_Option.getBgmVolume();
    case 2:
        return g_Option.getSeVolume();
    }
    return 0;
}
#endif

THUMB void status::OptionStatus::setBgmVolume(char vol) {
    this->bgmVolume_ = vol;
    SoundManager::setBgmVolumeSys((0x7F * (this->bgmVolume_ + 1)) / 5);
}

THUMB char status::OptionStatus::getBgmVolume()

{
  return this->bgmVolume_;
}

THUMB void status::OptionStatus::setSeVolume(char vol) {
    this->seVolume_ = vol;
    SoundManager::setSeVolumeSys((0x7F * (this->seVolume_ + 1)) / 5);
}

THUMB char status::OptionStatus::getSeVolume()

{
  return this->seVolume_;
}

THUMB void status::OptionStatus::setBattleSpeed(char id)

{
  this->battleSpeed_ = id;
  return;
}


THUMB char status::OptionStatus::getBattleSpeed()

{
  return this->battleSpeed_;
}


THUMB char status::OptionStatus::getButton()

{
  return this->button_;
}

