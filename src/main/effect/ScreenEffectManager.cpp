// Dragon Quest V: from DQIV-DECOMP's src/main/effect/ScreenEffectManager.cpp, changed to DQV's
#include "main/effect/ScreenEffectManager.hpp"
#include "main/dss/Display.hpp"
#include "main/cmn/NonBattleActionManager.hpp"
#include "main/global/Global.hpp"
#include "main/global/GlobalGamePart.hpp"
#include "main/sound/SoundManager.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "ov001/fld/FieldStage.hpp"
#include "main/object/SpriteCharacter.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/object/BillboardCharacter.hpp"

int ScreenEffectManager::unk_020edc40;
ScreenEffectManager data_020c33b4;

THUMB void ScreenEffectManager::initialize()
{
    type_ = 0;
    current_ = NULL;
    count_ = 0;
    if (unk_020edc40 != 0) {
        dss::g_DISPLAYPLUGIN_DOUBLE3D.ReqBlurMode(1);
        dss::g_DISPLAYPLUGIN_DOUBLE3D.SetBlur(0, 0x10);
        data_0209d6cc.setRanarutaFlag(true);
        cmn::NonBattleActionManager::getSingleton()->setAction(cmn::ACTION_TRAVELDOOR);
    }
    active_ = 0;
}

THUMB void ScreenEffectManager::execute()
{
    if (current_ != NULL) {
        if (count_ == 15) {
            switch (type_) {
                case 3:
                    SoundManager::playSe(0x451, 0);
                    break;
                case 5:
                    SoundManager::playSe(0x23d, 0);
                    break;
            }
            count_++;
        }
        count_++;
        if (type_ == 3 && effect3_.reverse_ != 0) {
            if (!current_->flag_.check(2)) {
                data_0209d6cc.fadeOutBlack(1, 1);
            } else if (fadeIn_ == 0) {
                data_0209d6cc.fadeInBlack(60);
            }
            fadeIn_ = current_->flag_.check(2);
        }
        current_->update();
    }
}

THUMB void ScreenEffectManager::draw()
{
    if (type_ == 1) {
        updateWhiteFlash();
    } else if (current_ != NULL) {
        current_->draw();
    }
}

THUMB void ScreenEffectManager::terminate()
{
    if (current_ != NULL) {
        active_ = 0;
        current_->terminate();
        current_ = NULL;
        count_ = 0;
    }
}



THUMB void ScreenEffectManager::stopEffect()
{
    if (current_ != NULL) {
        active_ = 0;
        current_->terminate();
        current_ = NULL;
        if (type_ == 3) {
            unkfunc_dqv_02018eac();
            unkfunc_dqv_02018e6c(1);
        }
        dss::g_DISPLAYPLUGIN_DOUBLE3D.ReqBlurMode(0);
    }
}

THUMB void ScreenEffectManager::startEffect(int type)
{
    type_ = type;
    count_ = 0;
    switch (type_) {
        case 1:
            startWhiteFlash();
            break;
        case 3:
            current_ = &effect3_;
            current_->start();
            if (unk_020edc40 != 0) {
                data_0209d6cc.fadeOutBlack(1, 1);
                effect3_.setReverse(1);
                unk_020edc40 = 0;
            }
            break;
        case 5:
            current_ = &effect5_;
            current_->start();
            break;
        case 4:
            current_ = &effect4_;
            current_->start();
            break;
        case 6:
            current_ = &effect6_;
            current_->start();
            break;
    }
    if (g_GlobalDQ4.isPartId(4)) {
        BillboardCharacter::setAllCharaAnim(0);
    } else if (g_GlobalDQ4.isPartId(6)) {
        SpriteCharacter::setAllCharaAnim(0);
    }
    active_ = 1;
}

THUMB bool ScreenEffectManager::isEffectDrawing()
{
    if (current_ != NULL) {
        return current_->flag_.check(2);
    }
    return false;
}

THUMB bool ScreenEffectManager::isEffectStarted()
{
    if (current_ != NULL) {
        return current_->flag_.check(1);
    }
    return false;
}

THUMB bool ScreenEffectManager::isEnd()
{
    if (current_ == NULL) {
        return true;
    }
    bool end = current_->isEnd();
    if (end) {
        if (g_GlobalDQ4.isPartId(4)) {
            TownStageManager::getSingleton()->unkfunc_dqv_02141be0(0);
            BillboardCharacter::setAllCharaAnim(1);
        } else if (g_GlobalDQ4.isPartId(6)) {
            fld::FieldStage::getSingleton()->fieldData.pause_ = 0;
            unkfunc_dqv_02045638()->unk_08 = 0;
            SpriteCharacter::setAllCharaAnim(1);
        }
    }
    return end;
}

THUMB void ScreenEffectManager::startWhiteFlash()
{
    step_ = 0;
    g_SpriteFade.state_ = GlobalFade::FADE_IN_BLACK;
    g_SpriteFade.count_ = 0;
    g_SpriteFade.frames_ = 30;
    g_SpriteFade.sprite_[0].setColor(0x1f, 0x1f, 0x1f);
    g_SpriteFade.sprite_[1].setColor(0x1f, 0x1f, 0x1f);
    g_GlobalGamePartManager.unkfunc_02058294(&g_SpriteFade);
    TownPlayerManager::getSingleton()->setLock(1);
    SoundManager::playSe(0x469, 0);
}

THUMB void ScreenEffectManager::updateWhiteFlash()
{
    if (g_SpriteFade.count_ == g_SpriteFade.frames_) {
        if (step_ == 0) {
            switch (g_SpriteFade.state_) {
                case GlobalFade::FADE_NONE:
                    g_SpriteFade.state_ = GlobalFade::FADE_OUT_BLACK;
                    break;
                case GlobalFade::FADE_IN_BLACK:
                    g_SpriteFade.state_ = GlobalFade::FADE_OUT_WHITE;
                    break;
                default:
                    g_SpriteFade.state_ = GlobalFade::FADE_OUT_BLACK;
                    break;
            }
            g_SpriteFade.count_ = 0;
            g_SpriteFade.frames_ = 30;
            g_GlobalGamePartManager.unkfunc_02058294(&g_SpriteFade);
            step_ = 1;
        } else {
            SoundManager::playSe(0x1f5, 0);
            TownPlayerManager::getSingleton()->setLock(0);
            type_ = 0;
        }
    }
}

THUMB ScreenEffectManager::~ScreenEffectManager()
{
}
