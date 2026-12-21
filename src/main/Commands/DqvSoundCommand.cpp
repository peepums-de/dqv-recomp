// Dragon Quest V: the script's sound commands (main 0x02035A38-0x02035B50):
// sound effects, the map's music, the second music track, and a fade of the
// music's volume (data_020d4a00). DQIV had cmd_set_se and cmd_cut_se in
// CommonCommand.cpp.
#pragma ipa file
#include "main/Commands/CommonCommand.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/sound/SoundManager.hpp"

// DQV: the music fades in (or out) over a number of frames
struct DqvMusicFadeCommand : ScriptCommand {
    int bgm_;                                   // 0x04
    int frame_;                                 // 0x08
    int frames_;                                // 0x0C
    int step_;                                  // 0x10  the volume step (x100), negative fading out
    int volume_;                                // 0x14  the volume (x100)

    virtual void initialize(char* scriptParam);
    virtual void execute();
    virtual void terminate();
    virtual int isEnd();
    ~DqvMusicFadeCommand();
};

THUMB int cmd_set_se(int* param)
{
    SoundManager::playSe(param[0], 0);
    return 1;
}

THUMB int cmd_cut_se(int* param)
{
    SoundManager::stopSeWithIndex(param[0], 0);
    return 1;
}

THUMB int cmd_set_bgm(int* param)
{
    if (g_GlobalDQ4.isPartId(4)) {
        if (param[0] == 0) {
            SoundManager::stop(5);
        } else {
            SoundManager::townPlay(param[0]);
        }
    } else {
        if (param[0] == 0) {
            SoundManager::stop(5);
        } else {
            SoundManager::fieldPlay(param[0]);
        }
    }
    SoundManager::setTownPlayDisable();
    return 1;
}

THUMB int cmd_set_sub_bgm(int* param)
{
    SoundManager::playSub(param[0], 0);
    return 1;
}

THUMB int cmd_cut_sub_bgm(int* param)
{
    SoundManager::stopSub(15);
    return 1;
}

THUMB void DqvMusicFadeCommand::initialize(char* scriptParam)
{
    int* param = (int*)scriptParam;
    bgm_ = param[0];
    frame_ = 0;
    frames_ = param[1];
    step_ = 12700 / frames_;
    volume_ = 0;
    if (param[2]) {
        volume_ = 12700;
        step_ = -step_;
    } else {
        SoundManager::stopBgm(0);
        SoundManager::bgmIndex_ = 0;
        SoundManager::playBgm(bgm_, 0);
    }
    SoundManager::setBgmVolume(volume_ / 100);
}

THUMB void DqvMusicFadeCommand::execute()
{
}

THUMB int DqvMusicFadeCommand::isEnd()
{
    volume_ += step_;
    SoundManager::setBgmVolume(volume_ / 100);
    frame_++;
    if (frame_ >= frames_) {
        if (step_ < 0) {
            SoundManager::stopBgm(0);
        }
        return 1;
    }
    return 0;
}

THUMB void DqvMusicFadeCommand::terminate()
{
}

THUMB DqvMusicFadeCommand::~DqvMusicFadeCommand()
{
}

DqvMusicFadeCommand data_020d4a00;
