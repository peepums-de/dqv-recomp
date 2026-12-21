// Dragon Quest V: the surechigai (wireless envoy exchange) game part (main
// 0x02042E64-0x02043430), ported from DQIV's. DQV's is Thumb, its exchange
// lives in overlay 6 and sends a copy of my envoy (DqvMuseum020f0ed8).
#pragma ipa file
#include "main/part/MPExchangePart.hpp"
#include "main/dss/Display.hpp"
#include "main/dss/DisplayPlugin.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/OverlaySlot.hpp"
#include "main/dss/Pad.hpp"
#include "main/dss/SleepControl.hpp"
#include "main/dss/TextConvert.hpp"
#include "main/dss/VramManager.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/DqvMuseum.hpp"
#include "main/global/Global.hpp"
#include "main/global/StageLink.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/sound/Sound.hpp"
#include "nitro/pad.h"

MPExchangePart g_MPExchangePart;

THUMB MPExchangePart::MPExchangePart()
{
}

THUMB void MPExchangePart::initialize()
{
    loadOverlay((int)&OVERLAY_6_ID);
    ov006_entry();
    g_VramTransfer.initVramManagers(0x40000, 0x4000);
    changeDisplayPlugin(&dss::g_DISPLAYPLUGIN_SINGLE3D);
    lcdCounter_ = 0;
    data_0209d6cc.fadeIn(30);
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
    setSleepEnabled(0);
    setState(0);
}

THUMB void MPExchangePart::terminate()
{
    setSleepEnabled(1);
    g_VramTransfer.unkfunc_02086278();
    unloadOverlay((int)&OVERLAY_6_ID);
}

THUMB void MPExchangePart::onExecutePart()
{
    switch (state_) {
        case 0:
            if (counter_ > 30) {
                setState(1);
            }
            break;
        case 1:
            if (counter_ == 0) {
                g_TownMenuMessage.openMessageForTALK();
                g_TownMenuMessage.addMessage(0xcc605);
                g_TownMenuMessage.suspendInput_ = 1;
                message_ = 0;
            }
            if (counter_ > 120) {
                setState(4);
            }
            break;
        case 4: {
            exchange_.start();
            // a copy (bound to a reference: DQV keeps its address in a register)
            const DqvEnvoy& envoy = DqvEnvoy(data_020f0ed8.myEnvoy_);
            DqvEnvoy* data = (DqvEnvoy*)&envoy;
            convertUtf8ToSjisWork((char*)data->name_);
            convertUtf8ToSjisWork((char*)data->heroName_);
            convertUtf8ToSjisWork((char*)data->comment_);
            exchange_.setSendData(data);
            setState(2);
            break;
        }
        case 2:
            if (exchange_.mode_ == SYSMODE_FATAL_ERROR) {
                setState(8);
            } else if (exchange_.mode_ == SYSMODE_READY) {
                exchange_.startRoleSelection();
                setState(3);
            }
            break;
        case 3:
            if (message_ == 0) {
                if (counter_ == 0) {
                    g_TownMenuMessage.openMessageForTALK();
                    g_TownMenuMessage.addMessage(0xcc607);
                    message_ = 1;
                }
                if (counter_ == 30) {
                    setState(5);
                }
            } else {
                setState(5);
            }
            break;
        case 5:
            updateLcdPower();
            playWaitSe();
            if (exchange_.mode_ == SYSMODE_FATAL_ERROR) {
                setState(6);
            } else if (exchange_.mode_ == SYSMODE_LIGHT_ERROR) {
                setState(7);
            } else if (exchange_.mode_ == SYSMODE_FINISH_WAIT) {
                setState(9);
            } else if (PAD_DetectFold() == FALSE && (dss::g_Pad.edge() & PAD_BUTTON_A)) {
                setState(10);
            }
            break;
        case 6:
            if (counter_ == 0) {
                g_TownMenuMessage.openMessageForMENU();
                g_TownMenuMessage.addMessage(0xcc620);
                message_ = 0;
                exchange_.abort();
            }
            if (counter_ > 60 && g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
                setState(13);
            }
            break;
        case 7:
            setState(4);
            break;
        case 8:
            restoreLcdAndSleep();
            if (counter_ == 0) {
                g_TownMenuMessage.openMessageForMENU();
                g_TownMenuMessage.addMessage(0xcc620);
                message_ = 0;
                exchange_.abort();
            }
            if (counter_ > 60 && g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
                setState(13);
            }
            break;
        case 9: {
            DqvEnvoyData* data = (DqvEnvoyData*)exchange_.getReceivedData();
            if (exchange_.receiveCount_ <= 4) {
                setState(7);
                break;
            }
            if (PAD_DetectFold() == FALSE) {
                Sound::sePlay(0x146);
            }
            if (data_020f0ed8.findEnvoy(data->unk_04) == -1) {
                known_ = FALSE;
            } else {
                known_ = TRUE;
            }
            data_020f0ed8.unkfunc_dqv_02042990(data, 1);
            convertUtf8ToSjisWork((char*)data->name_);
            convertUtf8ToSjisWork((char*)data->heroName_);
            convertUtf8ToSjisWork((char*)data->comment_);
            setState(12);
            break;
        }
        case 10:
            data_020f0ed8.unkfunc_dqv_02042990(NULL, 0);
            setState(11);
            break;
        case 11:
            restoreLcdAndSleep();
            if (counter_ == 0) {
                g_TownMenuMessage.close();
                g_TownMenuMessage.openMessageForTALK();
                g_TownMenuMessage.addMessage(0xcc60a);
                g_TownMenuMessage.setYesNo(1);
                message_ = 0;
                exchange_.cancelRequest_ = 1;
            }
            if (counter_ > 60) {
                if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_CANCEL) {
                    g_TownMenuMessage.close();
                    setState(13);
                }
                if (g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
                    g_TownMenuMessage.close();
                    setSleepEnabled(0);
                    setState(4);
                }
            }
            break;
        case 12:
            restoreLcdAndSleep();
            if (counter_ == 0) {
                int message;
                if (known_ != 0) {
                    message = 0xcc616;
                } else if (data_020f0ed8.unkfunc_dqv_020424b4() == 1) {
                    message = 0xcc613;
                } else {
                    message = 0xcc617;
                }
                g_TownMenuMessage.close();
                g_TownMenuMessage.openMessageForMENU();
                g_TownMenuMessage.addMessage(message);
                message_ = 0;
            }
            if (counter_ > 60 && g_TownMenuMessage.stat_ == menu::MenuBase::MENUBASE_STAT_OK) {
                setState(13);
            }
            break;
        case 13:
            restoreLcdAndSleep();
            if (counter_ == 0) {
                g_TownMenuMessage.close();
                exchange_.cancelRequest_ = 1;
                data_0209d6cc.fadeOutBlack(30, 1);
            }
            if (counter_ > 30 && exchange_.mode_ == SYSMODE_FINISH_WAIT) {
                cmn::PlayerManager::setLock(1);
                StageLink::resetTownExitIndex();
                data_0209d6cc.startTown("xdb1b");
                data_020d4678.unk_78 = 1;
                data_020f0ed8.unkfunc_dqv_020426d4();
                setState(14);
            }
            break;
    }
    exchange_.update();
    updateState();
}

THUMB void MPExchangePart::onDebugPart()
{
    exchange_.updateDataSharing();
}

THUMB void MPExchangePart::setState(int state)
{
    nextState_ = state;
}

/* not original: without it nextState_ is loaded before state_ (ldmib) */
#pragma push
#pragma opt_common_subs off
THUMB void MPExchangePart::updateState()
{
    if (state_ != nextState_) {
        state_ = nextState_;
        counter_ = 0;
    } else {
        counter_++;
    }
}
#pragma pop

THUMB void MPExchangePart::updateLcdPower()
{
    if (PAD_DetectFold()) {
        if (func_0207c0d8() == TRUE) {
            PM_SetLCDPower(PM_LCD_POWER_OFF);
            lcdCounter_ = 0;
        }
    }
    if (PAD_DetectFold() == FALSE && lcdCounter_ > 10 && func_0207c0d8() == FALSE) {
        PM_SetLCDPower(PM_LCD_POWER_ON);
        lcdCounter_ = 0;
    }
    lcdCounter_++;
}

THUMB void MPExchangePart::playWaitSe()
{
    if (counter_ % 60 == 0) {
        Sound::sePlay(0x12f);
    }
}

THUMB void MPExchangePart::restoreLcdAndSleep()
{
    if (func_0207c0d8() == FALSE) {
        PM_SetLCDPower(PM_LCD_POWER_ON);
    }
    setSleepEnabled(1);
}

THUMB void MPExchangePart::onWindowPart()
{
}

THUMB void MPExchangePart::onDrawPart()
{
}
