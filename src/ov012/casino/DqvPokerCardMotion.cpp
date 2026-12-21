// Dragon Quest V: the poker cards' motions (DQV's own; the names are ours).
// DQIV's poker menus moved the cards themselves (hopCard and their
// pokerDealCard/pokerChangeCard); DQV moves them through these four.
#pragma ipa file
#include "ov012/DqvPokerCardMotion.hpp"
#include "ov009/casino/CasinoPokerDraw.hpp"
#include "ov009/casino/PokerManager.hpp"
#include "main/sound/SoundManager.hpp"

THUMB DqvPokerCardMotion* DqvPokerCardMotion::getSingleton()
{
    static DqvPokerCardMotion motion;
    return &motion;
}

THUMB void DqvPokerCardMotion::init()
{
    motions_[STATE_DEAL] = &deal_;
    motions_[STATE_TURN] = &turn_;
    motions_[STATE_SLIDE] = &slide_;
    motions_[STATE_FADE] = &fade_;
    setState(STATE_DEAL);
}

THUMB void DqvPokerCardMotion::execute()
{
    motions_[state_]->execute();
}

THUMB int DqvPokerCardMotion::isEnd()
{
    return motions_[state_]->isEnd();
}

THUMB void DqvPokerCardMotion::setState(int state)
{
    state_ = state;
    if (state != STATE_NONE) {
        motions_[state_]->start();
    }
}

THUMB void DqvPokerCardMotion::setIndex(int index)
{
    motions_[state_]->index_ = index;
}

THUMB int DqvPokerCardMotionBase::isEnd()
{
    if (end_ == 1) {
        end_ = 0;
        return 1;
    }
    return 0;
}

// DQIV's MaterielMenuPokerChangecard::hopCard: the card rises for 8
// frames, then drops
THUMB void DqvPokerCardMotionBase::hopCard(int index)
{
    dss::Fix32Vector3 pos = CasinoPokerDraw::getSingleton()->getCardPosition(index);
    if (gyre_[index] < 8) {
        distance_.value += 0x200;
    }
    if (gyre_[index] > 8) {
        distance_.value -= 0x200;
    }
    pos.vy = distance_.value;
    CasinoPokerDraw::getSingleton()->setCardAngle(index, angle_[index]);
    CasinoPokerDraw::getSingleton()->setCardPosition(index, pos);
}

THUMB void DqvPokerCardFade::start()
{
    end_ = 0;
    for (int i = 0; i < 5; i++) {
        alpha_[i] = CasinoPokerDraw::getSingleton()->unkfunc_dqv_021291b0();
    }
    if (alpha_[0] == 0) {
        fadeIn_ = 1;
    } else {
        fadeIn_ = 0;
    }
}

THUMB void DqvPokerCardFade::execute()
{
    if (fadeIn_ == 1) {
        alpha_[index_]++;
    } else {
        alpha_[index_]--;
    }
    CasinoPokerDraw::getSingleton()->unkfunc_dqv_02129188(index_, alpha_[index_]);
    if (alpha_[index_] == 0 || alpha_[index_] == 31) {
        end_ = 1;
    }
}

THUMB void DqvPokerCardSlide::start()
{
}

THUMB void DqvPokerCardSlide::execute()
{
    dss::Fix32Vector3 pos = CasinoPokerDraw::getSingleton()->getCardPosition(index_);
    dss::Fix32 space = CasinoPokerDraw::getSingleton()->getSpace();   // unused (as shipped)
    switch (direction_) {
    case 0:
    case 1:
    case 2:
        break;
    case 3:
        pos.vx.value -= 0x100;
        if (target_.vx.value >= pos.vx.value) {
            pos.vx.value = target_.vx.value;
            end_ = 1;
        }
        break;
    }
    CasinoPokerDraw::getSingleton()->setCardPosition(index_, pos);
}

THUMB void DqvPokerCardTurn::start()
{
    for (int i = 0; i < 5; i++) {
        angle_[i] = 0;
        gyre_[i] = 0;
    }
    distance_ = CasinoPokerDraw::getSingleton()->getDistance();
    end_ = 0;
    index_ = 0;
}

THUMB void DqvPokerCardTurn::execute()
{
    hopCard(index_);
    gyre_[index_]++;
    angle_[index_] += 0x800;
    if (gyre_[index_] == 8) {
        int type;
        int no = 0;
        if (mode_ == 1) {
            type = PokerManager::getSingleton()->getSelectCardType(index_);
        } else {
            type = PokerManager::getSingleton()->getCardType(index_);
        }
        if (type != TYPE_JOKER) {
            if (mode_ == 1) {
                no = PokerManager::getSingleton()->getSelectCardNo(index_);
            } else {
                no = PokerManager::getSingleton()->getCardNo(index_);
            }
        }
        CasinoPokerDraw::getSingleton()->setCardTexture(index_, type, no);
    }
    if (gyre_[index_] > 16) {
        gyre_[index_] = 0;
        angle_[index_] = 0;
        SoundManager::playSe(0x155, 0);
        end_ = 1;
    }
}

THUMB void DqvPokerCardDeal::start()
{
    for (int i = 0; i < 5; i++) {
        angle_[i] = 0x8000;
        gyre_[i] = 0;
    }
    distance_ = CasinoPokerDraw::getSingleton()->getDistance();
    end_ = 0;
    index_ = 0;
}

THUMB void DqvPokerCardDeal::execute()
{
    hopCard(index_);
    gyre_[index_]++;
    angle_[index_] += 0x800;
    if (gyre_[index_] == 8) {
        int type;
        int no = 0;
        if (mode_ == 1) {
            type = PokerManager::getSingleton()->getSelectCardType(index_);
        } else {
            type = PokerManager::getSingleton()->getCardType(index_);
        }
        if (type != TYPE_JOKER) {
            if (mode_ == 1) {
                no = PokerManager::getSingleton()->getSelectCardNo(index_);
            } else {
                no = PokerManager::getSingleton()->getCardNo(index_);
            }
        }
        CasinoPokerDraw::getSingleton()->setCardTexture(index_, type, no);
    }
    if (gyre_[index_] > 16) {
        gyre_[index_] = 0;
        angle_[index_] = 0x8000;
        SoundManager::playSe(0x155, 0);
        end_ = 1;
    }
}
