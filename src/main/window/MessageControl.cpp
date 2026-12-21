// Dragon Quest V: from DQIV-DECOMP's src/main/window/MessageControl.cpp, changed to DQV's
#pragma ipa file
#include "main/window/MessageControl.hpp"
#include "main/object/SpriteCharacter.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/menu/MenuAPI.hpp"

window::MessageControl window::g_MessageControl;

THUMB window::MessageControl::MessageControl()
{
    state_ = CLOSED;
}

THUMB void window::MessageControl::unkfunc_dqv_0201918c()
{
    setup();
}

THUMB void window::MessageControl::setup()
{
    if (g_GlobalDQ4.isPartId(4)) {
        BillboardCharacter::allAnimLock = 1;
    } else if (g_GlobalDQ4.isPartId(6)) {
        back_ = SpriteCharacter::getAllCharaAnim();
        SpriteCharacter::setAllCharaAnim(false);
    }
    state_ = MESSAGE;
}

THUMB void window::MessageControl::execute()
{
    switch (state_) {
        case MESSAGE:
            if (MenuAPI::isFinishMenu()) {
                MenuAPI::changeMenuModeNormal();
                state_ = CLOSE_WAIT;
            }
            break;
        case CLOSE_WAIT:
            if (MenuAPI::isMenuModeNormal()) {
                setupIcon();
                if (g_GlobalDQ4.isPartId(4)) {
                    BillboardCharacter::allAnimLock = 0;
                } else {
                    SpriteCharacter::setAllCharaAnim(back_);
                }
                state_ = CLOSED;
            }
            break;
        case CLOSED:
            break;
    }
}

THUMB void window::MessageControl::openMessage(int message, int count)
{
    MenuAPI::openMessage(message, count);
}

THUMB void window::MessageControl::openCommonMessage()
{
    MenuAPI::openCommonMessage();
}

THUMB void window::MessageControl::addCommonMessage(int message)
{
    MenuAPI::addCommonMessage(message);
}

THUMB void window::MessageControl::waitCommonMessage()
{
    MenuAPI::waitCommonMessage();
}

THUMB void window::MessageControl::clearCommonMessage()
{
    MenuAPI::clearCommonMessage();
}

THUMB void window::MessageControl::addMessageSerial(int message)
{
    MenuAPI::addMessageSerial(message);
}

ARM int window::MessageControl::getPhase()
{
    return PHASE_MESSAGE;
}

ARM window::MessageControl::~MessageControl()
{
}

// the static initializer is Thumb in DQV
#pragma thumb on
