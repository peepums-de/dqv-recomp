extern "C" void _ZN18DqvTownUnk0214baa89showArrowEii();   // the asm parks call the board's showArrow
// Dragon Quest V: the sugoroku (T 'n' T board) walking and camera commands,
// overlay 28 0x02189BB0-0x0218B4E0 (DQV's own; the names are ours): entering
// and leaving the board, the die, walking square by square (the forks, the
// way back), the camera, and the board's end. Thumb.
#include "ov000/town/TownFurniture.hpp"
#pragma thumb on
#include "ov028/SugorokuCommand_02189bb0.hpp"
#include "ov000/town/TownPlayerManager.hpp"
#include "ov000/town/TownCamera.hpp"
#include "main/dss/Random.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/Global.hpp"
#include "main/global/DqvSugoroku.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/status/PlayerStatus.hpp"
#include "main/window/ShopMenuControl.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/window/NormalControl.hpp"
#include "main/dss/Pad.hpp"
#include "main/menu/UiMsg.hpp"
#include "main/cmn/TalkSoundManager.hpp"
#include "main/dss/ModelResource.hpp"
#include "main/dss/PaletteEffect.hpp"
#include "main/text/TextAPI.hpp"
#include "main/dss/Matrix43.hpp"
#include "main/dss/Camera.hpp"
#include "main/status/HaveEquipment.hpp"
#include "main/sound/SoundManager.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/menu/MaterielMenuWindowManager.hpp"
#include "ov000/town/TownWindowSystem.hpp"
#include "ov000/town/TownStageManager.hpp"
#include "ov000/town/TownActionCalculate.hpp"
#include "ov000/town/TownPlayerAction.hpp"

void unkfunc_dqv_020152c4(short* dirIdx, dss::Fix32Vector3* vec);   // DQV: the direction (an index) of a vector (CommonPartyInfo.cpp)
extern int data_ov028_0218c154[12];             // the arrows' bobbing (their own .data)
extern "C" char data_020dc090[];
extern "C" void _ZN14DqvUnk020dc07c12isMarkWalkedEi();
extern "C" void _ZN14DqvUnk020dc07c4stepEP17DqvSugorokuSquare();
extern "C" void _ZN14DqvUnk020dc07c8getStepsEv();
extern "C" void _ZN14DqvUnk020dc07c9getMarkedEi();
extern "C" void _ZN10TownCamera12getSingletonEv();
extern "C" void _ZN17TownPlayerManager12getSingletonEv();
extern "C" void _ZN3dss12Fix32Vector3aSERKS0_();
extern "C" char data_020dc094[];
extern "C" void _Z20unkfunc_dqv_0214baa8v();
extern "C" char data_020de3c1[];
extern "C" void _ZN17TownPlayerManager8isFinishEv();
extern "C" void _ZN6window13NormalControl13executePlayerEv();
extern "C" void _ZN6window15g_NormalControlE();
extern "C" void _ZN18__cmd_dqv_0218a11426unkfunc_dqv_ov028_0218a234Ev();
extern "C" void _ZN18__cmd_dqv_0218a11426unkfunc_dqv_ov028_0218a5a0Ev();
extern "C" char data_020de114[];
extern "C" void _ZN19TownActionCalculate17getParamDir4ByIdxEs();
extern "C" void _ZN3dss12Fix32Vector39normalizeEv();
extern "C" void _ZN3dss5Fix32C1ERKS0_();
extern "C" void _ZN3dss5Fix32aSEl();
extern "C" void _ZN3dss6Camera12getDirectionEv();
extern "C" void _ZN3dss6Camera8getAngleEv();
extern "C" void _ZN3dss8Matrix4316unkfunc_020886d0Es();
extern "C" void _ZN3dss8Matrix43C1Ev();
extern "C" void _ZNK3dss8Matrix43mlERKNS_12Fix32Vector3E();
extern "C" void _ZN18__cmd_dqv_0218a11426unkfunc_dqv_ov028_0218a4c0EP17DqvSugorokuSquareS1_ii();
extern "C" char data_020de370[];
extern "C" char data_020de374[];
// --- the commands

// the board's start: the player on its first square, facing the next
THUMB void __cmd_dqv_02189bb0::initialize()
{
    dss::Fix32Vector3 pos;
    TownPlayerManager::getSingleton()->setLock(1);
    int count = data_020de0fc.squareCount_;
    for (int i = 0; i < count; i++) {
        if (data_020dc07c.squares_[i].panel_ == 0) {
            DqvSugorokuSquare* square = &data_020dc07c.squares_[i];
            pos = square->pos_;
            data_020dc07c.unk_227c = square;
            data_020dc07c.unk_22e8 = data_020dc07c.unk_227c->id_;
            data_020dc07c.unk_22e4 = data_0209d6cc.mapNo_;
            TownCamera::getSingleton()->resetAngle();
        }
    }
    dss::Fix32Vector3 dir = data_020de27c.unk_7c->next_[0]->pos_ - data_020de27c.unk_7c->pos_;
    short angle;
    unkfunc_dqv_020152c4(&angle, &dir);
    TownPlayerManager::getSingleton()->setPosition(pos);
    TownPlayerManager::getSingleton()->setDirection(angle);
    TownCamera::getSingleton()->resetAngle();
}

THUMB void __cmd_dqv_02189bb0::execute()
{
    TownCamera::getSingleton()->notEqualPreAngle_ = 1;
}

THUMB int __cmd_dqv_02189bb0::isEnd()
{
    if (g_GlobalFade.isFadeEnd()) {
        return 3;
    }
    return 0;
}

THUMB void __cmd_dqv_02189c8c::initialize()
{
    data_0209d6cc.fadeOutBlack(30, 1);
    TownPlayerManager::getSingleton()->setLock(1);
    g_cmnPartyInfo.unkfunc_dqv_020154fc(1, data_0209d6cc.mapNo_, 1);
    done_ = 0;
}

// back on the board's first square after the fade
THUMB void __cmd_dqv_02189c8c::execute()
{
    if (done_ == 0 && g_GlobalFade.isFadeEnd()) {
        dss::Fix32Vector3 pos;
        data_0209d6cc.fadeInBlack(30);
        TownCamera::getSingleton()->resetAngle();
        int count = data_020de0fc.squareCount_;
        for (int i = 0; i < count; i++) {
            if (data_020dc07c.squares_[i].panel_ == 0) {
                DqvSugorokuSquare* square = &data_020dc07c.squares_[i];
                pos = square->pos_;
                data_020dc07c.unk_227c = square;
                data_020dc07c.unk_22e8 = data_020dc07c.unk_227c->id_;
                data_020dc07c.unk_22e4 = data_0209d6cc.mapNo_;
            }
        }
        TownPlayerManager::getSingleton()->setPosition(pos);
        dss::Fix32Vector3 dir = data_020de27c.unk_7c->next_[0]->pos_ - data_020de27c.unk_7c->pos_;
        short angle;
        unkfunc_dqv_020152c4(&angle, &dir);
        TownPlayerManager::getSingleton()->setDirection(angle);
        done_ = 1;
    }
}

THUMB int __cmd_dqv_02189c8c::isEnd()
{
    if (g_GlobalFade.isFadeEnd() && done_ == 1) {
        return 3;
    }
    return 0;
}

// the square with an id (an inline predicate: DQV compares the square's id with the
// wanted one, `cmp r1, r0`; the test written in place compares the other way)
static inline bool isSquare(DqvSugorokuSquare* square, unsigned short id)
{
    return square->id_ == id;
}

// back on the square data_020dc07c.unk_10 names (the first if none), facing
// the way on (at a fork: the other way when the fork was entered from it)
THUMB void __cmd_dqv_02189da8::initialize()
{
    TownCamera::getSingleton()->resetAngle();
    int count = data_020de0fc.squareCount_;
    dss::Fix32Vector3 pos;
    unsigned short id = data_020dc07c.unk_10;
    bool found = false;
    for (int i = 0; i < count; i++) {
        if (isSquare(&data_020dc07c.squares_[i], id)) {
            DqvSugorokuSquare* square = &data_020dc07c.squares_[i];
            pos = square->pos_;
            data_020de2f8 = square;
            found = true;
        }
    }
    if (!found) {
        pos = data_020dc07c.squares_[0].pos_;
        data_020de27c.unk_7c = &data_020dc07c.squares_[0];
    }
    dss::Fix32Vector3 dir;
    DqvSugorokuSquare* current = data_020de2f8;
    if (current->kind_ == 3) {
        if (data_020de2fc.unk_04 == current->unk_28->id_) {
            dir = current->next_[2]->pos_ - current->pos_;
        } else {
            dir = current->next_[0]->pos_ - current->pos_;
        }
    } else {
        dir = current->next_[0]->pos_ - current->pos_;
    }
    short angle;
    unkfunc_dqv_020152c4(&angle, &dir);
    TownPlayerManager::getSingleton()->setDirection(angle);
    TownPlayerManager::getSingleton()->setLock(1);
    TownPlayerManager::getSingleton()->setPosition(pos);
    switch (data_0209d6cc.mapNo_) {
    case 0x97:
    case 0x20a:
    case 0x21d:
    case 0x222:
    case 0x224:
        TownPlayerManager::getSingleton()->unkVirtual_14();
        break;
    default:
        TownPlayerManager::getSingleton()->unkVirtual_24();
        break;
    }
    TownPlayerManager::getSingleton()->unkVirtual_24();
}

THUMB void __cmd_dqv_02189da8::execute()
{
    TownCamera::getSingleton()->notEqualPreAngle_ = 1;
}

THUMB int __cmd_dqv_02189da8::isEnd()
{
    if (g_GlobalFade.isFadeEnd()) {
        if (data_020de2fc.unk_5c == 1 && data_020de3bc.unk_05 > 0) {
            return 5;
        }
        if (unkfunc_dqv_0214baa8()->isFlag100() == true) {
            return 0x51;
        }
        return 3;
    }
    return 0;
}

// before the die: a player turned round turns back; with gold, a living
// hero and squares to go, the board's shop menu opens
THUMB void __cmd_dqv_02189f74::initialize()
{
    asked_ = 0;
    data_020de37c.unk_24 = 0;
    unkfunc_dqv_0214baa8()->showDie(0);
    if (unkfunc_dqv_0214baa8()->unk_173c == 1) {
        short dir = TownPlayerManager::getSingleton()->getDirection();
        TownPlayerManager::getSingleton()->setDirection(dir - 0x8000);
    }
    unkfunc_dqv_0214baa8()->unk_173c = 0;
    if (data_020de3bc.getPoints() > 0 && status::g_Party.gold_ != 0 && status::g_Party.getPlayerStatus(0)->haveStatusInfo_.getHp() != 0) {
        data_020de3bc.chance_ = 0;
        data_020d9af0.menuType_ = 0x1f;
        data_020d9af0.state_ = 7;
    }
}

THUMB void __cmd_dqv_02189f74::execute()
{
}

THUMB int __cmd_dqv_02189f74::isEnd()
{
    if (asked_ == 0) {
        if (status::g_Party.getPlayerStatus(0)->haveStatusInfo_.getHp() == 0) {
            return 0x12;
        }
        if (data_020de3bc.getPoints() <= 0) {
            return 0x12;
        }
        if (status::g_Party.gold_ == 0) {
            return 0x12;
        }
        asked_ = 1;
        return 0;
    }
    switch (data_020de37c.unk_00) {
    case 0:
        if (data_020de2fc.unk_58 == 1) {
            return 0x10;
        }
        return 4;
    case 1:
        return 6;
    case 2:
        data_020de2fc.unk_7c = 2;
        return 8;
    }
    return 0;
}

// the die: a number given before, else 1-6 (1-3 while data_020de34c lasts)
THUMB void __cmd_dqv_0218a08c::initialize()
{
    int number = data_020dc07c.chance_.unk_07;
    if (number == 0) {
        if (data_020dc07c.unk_22d0 == 1) {
            number = dssrand::rand(3) + 1;
            data_020dc07c.unk_22d4--;
            if (data_020dc07c.unk_22d4 == 0) {
                data_020dc07c.unk_22d0 = 0;
            }
        } else {
            number = dssrand::rand(6) + 1;
        }
    }
    data_020dc07c.chance_.unk_07 = 0;
    data_020dc07c.chance_.unk_06 = number;
    data_020dc07c.chance_.unk_05 = number;
    unkfunc_dqv_0214baa8()->rollDice(number);
}

THUMB void __cmd_dqv_0218a08c::execute()
{
}

THUMB int __cmd_dqv_0218a08c::isEnd()
{
    if (unkfunc_dqv_0214baa8()->isDiceIdle() == 1) {
        unkfunc_dqv_0214baa8()->showDie(1);
        return 5;
    }
    return 0;
}

THUMB void __cmd_dqv_0218a114::initialize()
{
    walking_ = 0;
    end_ = 0;
    frames_ = 0;
    unk_1c = 0;
    unk_14 = 0;
    data_020dc07c.startWalk();
    unkfunc_dqv_0214baa8()->showDie(1);
    TownPlayerManager::getSingleton()->partyDraw_.setAnimation(1);
}

// a step at a time: the next square (unkfunc_dqv_ov028_0218a234) once the
// player stands, until the die's squares are walked
// (the squares left tested straight from the byte at the top; in the fork
// branch the panel number is written out as panel_ + 0x1b, not the accessor,
// and the byte is read after it: that is DQV's register order)
THUMB void __cmd_dqv_0218a114::execute()
{
    unk_10 = 0;
    if (data_020dc07c.chance_.unk_05 == 0) {
        if (TownPlayerManager::getSingleton()->isFinish() == 1) {
            unkfunc_dqv_0214baa8()->showArrow(0, 0);
            unkfunc_dqv_0214baa8()->showArrow(1, 0);
            end_ = 1;
        }
        frames_++;
    } else if (walking_ == 0) {
        frames_ = 0;
        unk_14 = 0;
        unkfunc_dqv_ov028_0218a5a0();
        window::g_NormalControl.executePlayer();
        if (unkfunc_dqv_ov028_0218a234() == 1) {
            walking_ = 1;
        }
    } else {
        if (TownPlayerManager::getSingleton()->isFinish() == 1) {
            DqvSugorokuSquare* square = data_020dc07c.unk_227c;
            int panel = square->panel_ + 0x1b;
            int left = data_020dc07c.chance_.unk_05;
            if (square->next_[0] == 0) {
                if (panel == 0x1d || panel == 0x1e || panel == 0x5b) {
                    data_020dc07c.chance_.unk_06 = left;
                    unk_10 = 1;
                } else {
                    data_020dc07c.unk_04 = 1;
                    data_020dc07c.chance_.unk_06 = left;
                }
            }
            if (panel == 0x5a && unk_14 == 0) {
                unk_0c = 1;
            }
            walking_ = 0;
            unk_1c = 0;
        }
        frames_++;
    }
    if (frames_ >= 2) {
        unkfunc_dqv_0214baa8()->showArrow(0, 0);
        unkfunc_dqv_0214baa8()->showArrow(1, 0);
    }
}

// the pad's way, turned by the camera, to a step: back along the walk, on
// to the square the board's state names, or to a square ahead
// (every step's result goes through `ret` and is returned as it is: DQV's one
// epilogue for all the returns; the angle index is an int holding the sum cut
// to a signed short, so the short parameter cuts it again)
THUMB int __cmd_dqv_0218a114::unkfunc_dqv_ov028_0218a234()
{
    int ret;
    if (TownPlayerManager::getSingleton()->player_.padInput_ != 0) {
        unsigned short padDir = TownPlayerManager::getSingleton()->player_.dirInput_;
        dss::Fix32Vector3 view = TownCamera::getSingleton()->camera_.m_camera0.getDirection();
        view.vy = 0L;
        view.normalize();
        dss::Matrix43 rot;
        rot.unkfunc_020886d0(-padDir);
        view = rot * view;
        view.vy = 0L;
        int index = (short)(0x8000 - padDir + TownCamera::getSingleton()->camera_.m_camera0.getAngle().vy);
        short dir = TownActionCalculate::getParamDir4ByIdx(index);
        DqvSugorokuSquare* square = data_020dc07c.unk_227c;
        if (data_020dc07c.unk_04 == 1) {
            ret = unkfunc_dqv_ov028_0218a4c0(square, square->prev_[0], dir, 1);
            if (ret == 1) {
                return ret;
            }
            if (data_020dc07c.getSteps() > 0) {
                ret = unkfunc_dqv_ov028_0218a4c0(square, data_020de0fc.route_[data_020de27c.unk_78 - 1], dir, 0);
                if (ret == 1) {
                    return ret;
                }
            }
            return 0;
        }
        if (data_020dc07c.getSteps() > 0) {
            ret = unkfunc_dqv_ov028_0218a4c0(square, data_020de0fc.route_[data_020de27c.unk_78 - 1], dir, 0);
            if (ret == 1) {
                return ret;
            }
        }
        if (data_020dc07c.unk_00 != 0 && data_020de37c.unk_24 == 0) {
            DqvSugorokuSquare* to = square->prev_[1];
            if (square->prev_[2] != NULL && data_020dc07c.isMarkWalked(square->prev_[2]->id_) == 1) {
                DqvSugorokuSquare* walked = data_020dc07c.getMarked(square->prev_[2]->id_);
                if (walked == square->prev_[2]) {
                    to = square->prev_[2];
                }
            }
            if (square->kind_ == 3 && square->unk_28->id_ == data_020de2fc.unk_04) {
                if (data_020dc07c.getSteps() == 0) {
                    if (to->id_ == square->next_[2]->id_) {
                        to = square->next_[0];
                    }
                } else {
                    if (to->id_ == square->next_[0]->id_) {
                        to = square->next_[0];
                    }
                }
            }
            int moved = unkfunc_dqv_ov028_0218a4c0(square, to, dir, 1);
            DqvSugorokuSquare* now = data_020dc07c.unk_227c;
            if (now->kind_ == 3 && data_020dc07c.chance_.unk_05 == 0 && moved == 1) {
                if (now->unk_28->id_ == square->id_) {
                    data_020dc07c.step(now->next_[2]);
                } else {
                    data_020dc07c.step(now->next_[0]);
                }
            }
            return moved;
        }
        if (square->kind_ == 3) {
            if (square->unk_28 != NULL) {
                if (square->unk_28->id_ == data_020dc07c.now_.id_) {
                    ret = unkfunc_dqv_ov028_0218a4c0(square, square->next_[2], dir, 1);
                    if (ret == 1) {
                        return ret;
                    }
                } else {
                    for (int i = 0; i < 2; i++) {
                        DqvSugorokuSquare* next = square->next_[i];
                        if (next != NULL && next->id_ != data_020dc07c.now_.id_) {
                            ret = unkfunc_dqv_ov028_0218a4c0(square, next, dir, 1);
                            if (ret == 1) {
                                return ret;
                            }
                        }
                    }
                }
            }
            return 0;
        }
        for (int i = 0; i < 2; i++) {
            ret = unkfunc_dqv_ov028_0218a4c0(square, square->next_[i], dir, 1);
            if (ret == 1) {
                return ret;
            }
        }
    }
    return 0;
}

// a step to the square to, when the pad points its way (dir); flag 1 a step
// on (kept in the walk), else one back
THUMB int __cmd_dqv_0218a114::unkfunc_dqv_ov028_0218a4c0(DqvSugorokuSquare* from, DqvSugorokuSquare* to, int dir, int flag)
{
    if (to != NULL) {
        dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
        dss::Fix32Vector3 target = to->getPos();
        dss::Fix32Vector3 way = target - pos;
        short angle;
        unkfunc_dqv_020152c4(&angle, &way);
        angle = TownActionCalculate::getParamDir4ByIdx(angle);
        int panel = data_020de2f8->panel_;
        if (angle == dir) {
            TownPlayerManager::getSingleton()->setSimpleMove(pos, target, 20);
            data_020de2f8 = to;
            if (flag == 1) {
                data_020dc07c.step(from);
                SoundManager::playSe(0x15b, 0);
            } else {
                unk_14 = 1;
                if (panel + 0x1b == 0x5a) {
                    unk_0c = 0;
                }
                data_020dc07c.stepBack();
                SoundManager::playSe(0x15c, 0);
            }
            return 1;
        }
    }
    return 0;
}

// the arrows over the squares the player can walk to (at most two), bobbing
THUMB void __cmd_dqv_0218a114::unkfunc_dqv_ov028_0218a5a0()
{
    dss::Fix32 bob;
    DqvSugorokuSquare* next[2] = {NULL};
    for (int i = 0; i < 2; i++) {
        next[i] = NULL;
    }
    dss::Fix32Vector3 arrow;
    dss::Fix32Vector3 here;
    DqvSugorokuSquare* square = data_020de27c.unk_7c;
    here = square->pos_;
    if (data_020dc07c.unk_04 != 0) {
        next[0] = square->prev_[0];
    } else if (data_020dc07c.unk_00 != 0 && data_020de37c.unk_24 == 0) {
        next[0] = square->prev_[1];
        if (square->prev_[2] != NULL && data_020dc07c.isMarkWalked(square->prev_[2]->id_) == 1) {
            DqvSugorokuSquare* walked = data_020dc07c.getMarked(square->prev_[2]->id_);
            if (walked == square->prev_[2]) {
                next[0] = square->prev_[2];
            }
        }
        if (square->kind_ == 3 && square->unk_28->id_ == data_020de2fc.unk_04 && data_020dc07c.getSteps() == 0 && next[0]->id_ == square->next_[2]->id_) {
            next[0] = square->next_[0];
        }
    } else if (square->kind_ == 3) {
        if (square->unk_28 != NULL) {
            if (square->unk_28->id_ == data_020de300) {
                next[0] = square->next_[2];
            } else {
                for (int i = 0; i < 2; i++) {
                    if (square->next_[i] != NULL && data_020de300 != square->next_[i]->id_) {
                        next[i] = square->next_[i];
                    }
                }
            }
        }
    } else {
        for (int i = 0; i < 2; i++) {
            next[i] = square->next_[i];
        }
    }
    for (int i = 0; i < 2; i++) {
        if (next[i] != NULL) {
            arrow = next[i]->pos_;
            dss::Fix32Vector3 way = here - arrow;
            short dir;
            unkfunc_dqv_020152c4(&dir, &way);
            arrow.vy.value += 0x555;
            bob.value = data_ov028_0218c154[(unk_1c / 8) % 12] / 4;
            arrow += way / 3 - way * bob;
            unkfunc_dqv_0214baa8()->setArrowDir(i, dir);
            unkfunc_dqv_0214baa8()->arrowPos_[i] = arrow;
            unkfunc_dqv_0214baa8()->showArrow(i, 1);
        } else {
            unkfunc_dqv_0214baa8()->showArrow(i, 0);
        }
    }
    unk_1c++;
}

THUMB int __cmd_dqv_0218a114::isEnd()
{
    DqvSugorokuSquare* square = data_020de27c.unk_7c;
    unsigned short panel = square->panel_;
    if (data_020dc07c.unk_00 == 1 && walking_ == 0 && square->prev_[1] == 0) {
        return 10;
    }
    if (unk_0c == 1) {
        TextAPI::setMACRO0(0x69, 0xf0000000, 500);
        TownWindowSystem::getSingleton()->openMessage(0xca684, 1);
        MaterielMenu_WINDOW_MANAGER::getSingleton()->openMoneyWindow(0);
        unk_0c = 2;
        return 0;
    }
    if (end_ == 1 && unk_0c != 4 && panel + 0x1b == 0x5a) {
        TextAPI::setMACRO0(0x69, 0xf0000000, 500);
        TownWindowSystem::getSingleton()->openMessage(0xca684, 1);
        MaterielMenu_WINDOW_MANAGER::getSingleton()->openMoneyWindow(0);
        data_020de2fc.unk_60 = 1;
        unk_0c = 4;
        return 0;
    }
    if (unk_0c == 2) {
        unk_0c = 3;
    }
    if (unk_10 == 1) {
        SoundManager::playSe(0x131, 0);
        return 10;
    }
    if (end_ == 1) {
        if (data_020dc07c.unk_04 == 1) {
            unkfunc_dqv_0214baa8()->unk_173c = 1;
            data_020de37c.unk_24 = 1;
        }
        if (data_020dc07c.unk_00 != 0) {
            unkfunc_dqv_0214baa8()->unk_173c = 1;
        }
        data_020dc07c.unk_04 = 0;
        if (unk_0c == 3 || (unk_0c != 4 && data_020de2fc.unk_60 != 0)) {
            data_020de2fc.unk_60 = 0;
            TextAPI::setMACRO0(0x69, 0xf0000000, 500);
            TownWindowSystem::getSingleton()->openMessage(0xca687, 1);
            MaterielMenu_WINDOW_MANAGER::getSingleton()->openMoneyWindow(0);
            int left = status::g_Party.gold_ - 500;
            if (left < 0) {
                left = 0;
            }
            status::g_Party.setGold(left);
            unk_0c = 4;
            if (left == 0) {
                return 0x12;
            }
            return 0;
        }
        if (unk_0c == 4) {
            unk_0c = 0;
        }
        data_020dc07c.endWalk();
        unkfunc_dqv_0214baa8()->showDie(0);
        data_020dc07c.unk_00 = 0;
        return panel + 0x1b;
    }
    return 0;
}

THUMB void __cmd_dqv_0218a90c::initialize()
{
    data_020de2fc.unk_7c = 1;
    data_020c3d30.unkfunc_dqv_02030944(9, 0);
    frames_ = 0;
}

THUMB void __cmd_dqv_0218a90c::execute()
{
    frames_++;
}

THUMB int __cmd_dqv_0218a90c::isEnd()
{
    return -(frames_ >= 10);
}

// the camera follows a point the pad moves (followPos_), from the player
THUMB void __cmd_dqv_0218a948::initialize()
{
    TownPlayerManager::getSingleton()->setLock(1);
    TownCamera::getSingleton()->setFollowRemote(1);
    dss::Fix32Vector3 pos = TownPlayerManager::getSingleton()->getPosition();
    TownCamera::getSingleton()->followPos_ = pos;
}

THUMB void __cmd_dqv_0218a948::execute()
{
    window::g_NormalControl.executePlayer();
    dss::Fix32Vector3 pos = TownCamera::getSingleton()->followPos_;
    short dir;
    TownActionCalculate::normalMove(pos, dir, TownPlayerAction::walkSpeed);
    TownCamera::getSingleton()->followPos_ = pos;
}

THUMB int __cmd_dqv_0218a948::isEnd()
{
    if (dss::g_Pad.edge() & 2) {
        return 7;
    }
    return 0;
}

THUMB void __cmd_dqv_0218aa14::initialize()
{
    TownCamera::getSingleton()->setMoveTargetPlayer(60);
}

THUMB void __cmd_dqv_0218aa14::execute()
{
}

THUMB int __cmd_dqv_0218aa14::isEnd()
{
    if (TownCamera::getSingleton()->cameraMove_.isEnd() == 1) {
        TownPlayerManager::getSingleton()->setLock(0);
        TownCamera::getSingleton()->setCameraLock(false);
        TownCamera::getSingleton()->remote_ = 0;
        return 3;
    }
    return 0;
}

THUMB void __cmd_dqv_0218aa64::initialize()
{
    data_020a10f8.setExtraLinkTown(data_020dc07c.getSavedBoard(), data_020dc07c.getSavedPos(), data_020dc07c.getSavedDir());
}

THUMB void __cmd_dqv_0218aa64::execute()
{
}

THUMB int __cmd_dqv_0218aa64::isEnd()
{
    return -1;
}

// a square that leaves the board: to its map and square, or the board's end
THUMB void __cmd_dqv_0218aaa0::initialize()
{
    int panel = data_020dc07c.unk_227c->panel_;
    dss::Fix32Vector3 pos = data_020dc07c.unk_22f0;
    int map;
    int square;
    switch (panel + 0x1b) {
    case 0x5f:
        map = data_020dc07c.unk_227c->exitMap_;
        square = data_020dc07c.unk_227c->exitSquare_;
        if (square != 0) {
            data_020dc07c.unk_0c = 3;
        } else {
            data_020dc07c.unk_0c = 0;
            pos = dss::Fix32Vector3(data_020dc07c.unk_22f0);
            data_020dc07c.unk_22fc = 6;
        }
        SoundManager::playSe(0x138, 0);
        break;
    case 0x5b:
        unkfunc_dqv_0214baa8()->getBoardExit(&map, &square);
        break;
    case 0x4b:
        map = data_020dc07c.unk_22e4;
        square = data_020dc07c.unk_22e8;
        data_020dc07c.unk_0c = 5;
        break;
    case 0x4a:
        switch (data_020dc07c.chance_.chance_ + 0x60) {
        case 0x77:
            map = data_020dc07c.unk_22ec;
            pos = dss::Fix32Vector3(data_020dc07c.unk_22f0);
            data_020dc07c.unk_22fc = 6;
            SoundManager::playSe(0x138, 0);
            break;
        case 0x6f:
            map = data_020dc07c.unk_22e4;
            square = data_020dc07c.unk_22e8;
            data_020dc07c.unk_0c = 5;
            break;
        case 0x7b:
            unkfunc_dqv_ov028_0218ad7c(&map, &square);
            data_020dc07c.unk_0c = 10;
            break;
        case 0x80:
            unkfunc_dqv_ov028_0218acec();
            return;
        }
        break;
    case 0x53:
    case 0x54:
    case 0x55:
        map = data_020dc07c.unk_22ec;
        pos = dss::Fix32Vector3(data_020dc07c.unk_22f0);
        data_020dc07c.unk_22fc = 6;
        SoundManager::playSe(0x138, 0);
        break;
    case 0x1d:
    case 0x1e:
        map = data_020dc07c.unk_227c->exitMap_;
        square = data_020dc07c.unk_227c->exitSquare_;
        data_020dc07c.unk_0c = 8;
        break;
    case 0x5c:
        unkfunc_dqv_ov028_0218acec();
        return;
    default:
        map = data_020dc07c.unk_227c->exitMap_;
        square = data_020dc07c.unk_227c->exitSquare_;
        if (square != 0) {
            data_020dc07c.unk_0c = 3;
        } else {
            data_020dc07c.unk_22fc = 6;
        }
        break;
    }
    if (data_020dc07c.unk_00 == 1 && data_020dc07c.unk_227c->exitMap_ == 0) {
        map = data_020dc07c.leftMap_;
        square = data_020dc07c.leftSquare_;
        data_020dc07c.unk_0c = 8;
    }
    data_020dc07c.leftMap_ = data_0209d6cc.mapNo_;
    data_020dc07c.leftSquare_ = data_020dc07c.unk_227c->id_;
    data_020a10f8.setExtraLinkTown(map, &pos, 0);
    data_020dc07c.unk_10 = square;
}

// to the board's own map (by the board: 3, 4, 5), kept to come back to
THUMB void __cmd_dqv_0218aaa0::unkfunc_dqv_ov028_0218acec()
{
    dss::Fix32Vector3 pos;
    data_020dc07c.unk_0c = 6;
    data_020de37c.unk_10 = data_0209d6cc.mapNo_;
    data_020de37c.unk_14 = data_020de27c.unk_7c->id_;
    TownPlayerManager::getSingleton()->getDirection();     // unused (as shipped)
    int map;
    switch (unkfunc_dqv_0214baa8()->unk_1450) {
    case 3:
        map = 0x20e;
        break;
    case 4:
        map = 0x212;
        break;
    case 5:
        map = 0x217;
        break;
    default:
        map = 0x20e;
        break;
    }
    pos.vx.value = 0x1800;
    pos.vy.value = 0;
    pos.vz.value = 0x1000;
    data_020a10f8.setExtraLinkTown(map, &pos, 0);
}

THUMB void __cmd_dqv_0218aaa0::unkfunc_dqv_ov028_0218ad7c(int* map, int* square)
{
    int count = data_020de0fc.squareCount_;
    int best = 0;
    for (int i = 0; i < count; i++) {
        DqvSugorokuSquare* candidate = &data_020dc07c.squares_[i];
        if (candidate->getPanelNo() == 0x51) {
            if (best != 0) {
                int id = candidate->id_;
                int here = data_020de2f8->id_;
                if (status::HaveEquipment::getAbsoluteValue(here - best) <= status::HaveEquipment::getAbsoluteValue(id - here)) {
                    continue;
                }
            }
            best = candidate->id_;
        }
    }
    if (best != 0) {
        *square = best;
        *map = data_0209d6cc.mapNo_;
        return;
    }
    switch (data_0209d6cc.mapNo_) {
    case 0x20a:
    case 0x20b:
        *map = 0x20b;
        *square = 0x7577;
        return;
    case 0x222:
    case 0x223:
        *map = 0x223;
        *square = 0x7696;
        return;
    }
    *map = data_0209d6cc.mapNo_;
}

THUMB void __cmd_dqv_0218aaa0::execute()
{
}

THUMB int __cmd_dqv_0218aaa0::isEnd()
{
    return -1;
}

THUMB void __cmd_dqv_0218ae6c::initialize()
{
    data_0209d6cc.fadeOutBlack(30, 1);
}

THUMB void __cmd_dqv_0218ae6c::execute()
{
}

THUMB int __cmd_dqv_0218ae6c::isEnd()
{
    if (g_GlobalFade.isFadeEnd() == 1) {
        return 14;
    }
    return 0;
}

THUMB void __cmd_dqv_0218ae9c::initialize()
{
    data_0209d6cc.fadeInBlack(30);
    switch (data_020de27c.unk_7c->getPanelNo()) {
    case 0x51:
        unkfunc_dqv_0214baa8()->loadPicture(0);
        break;
    case 0x52:
        unkfunc_dqv_0214baa8()->loadPicture(1);
        break;
    }
}

THUMB void __cmd_dqv_0218ae9c::execute()
{
}

THUMB int __cmd_dqv_0218ae9c::isEnd()
{
    if (g_GlobalFade.isFadeEnd() == 1) {
        return 15;
    }
    return 0;
}

// the shop squares open their menus (0x20 with the inn type 2, 0x21)
THUMB void __cmd_dqv_0218aef4::initialize()
{
    switch (data_020de27c.unk_7c->getPanelNo()) {
    case 0x51:
        data_020d9af0.menuType_ = 0x20;
        data_020d9af0.state_ = 7;
        MaterielMenu_WINDOW_MANAGER::getSingleton()->extraInnType_ = 2;
        break;
    case 0x52:
        data_020d9af0.menuType_ = 0x21;
        data_020d9af0.state_ = 7;
        break;
    }
}

THUMB void __cmd_dqv_0218aef4::execute()
{
}

THUMB int __cmd_dqv_0218aef4::isEnd()
{
    if (data_020d9af0.state_ == 8) {
        return 12;
    }
    return 0;
}

THUMB void __cmd_dqv_0218af48::initialize()
{
    data_0209d6cc.fadeOutBlack(30, 1);
}

THUMB void __cmd_dqv_0218af48::execute()
{
}

THUMB int __cmd_dqv_0218af48::isEnd()
{
    if (g_GlobalFade.isFadeEnd() == 1) {
        unkfunc_dqv_0214baa8()->unloadPicture();
        return 11;
    }
    return 0;
}

THUMB void __cmd_dqv_0218af80::initialize()
{
    data_0209d6cc.fadeInBlack(30);
}

THUMB void __cmd_dqv_0218af80::execute()
{
}

THUMB int __cmd_dqv_0218af80::isEnd()
{
    if (g_GlobalFade.isFadeEnd() == 1) {
        return 3;
    }
    return 0;
}

// the checks before the die: a dead hero comes back with 1 HP, no points or
// no gold ends the board
THUMB void __cmd_dqv_0218afac::initialize()
{
    asked_ = 0;
    if (status::g_Party.getPlayerStatus(0)->haveStatusInfo_.getHp() == 0) {
        data_020de2fc.unk_7c = 5;
        status::g_Party.getPlayerStatus(0)->haveStatusInfo_.setHp(1);
        asked_ = 1;
        return;
    }
    if (data_020de3bc.getPoints() <= 0) {
        data_020de2fc.unk_7c = 3;
        TownWindowSystem::getSingleton()->openMessage(0xc9e9e, 1);
        return;
    }
    if (status::g_Party.gold_ == 0) {
        data_020de2fc.unk_7c = 4;
        TownWindowSystem::getSingleton()->openMessage(0xc9ea4, 1);
    }
}

THUMB void __cmd_dqv_0218afac::execute()
{
}

THUMB int __cmd_dqv_0218afac::isEnd()
{
    if (asked_ == 1) {
        return 8;
    }
    asked_ = 1;
    return 0;
}

// the die turns (1-6, a face every 30 frames) until A or Y stops it
THUMB void __cmd_dqv_0218b044::initialize()
{
    frames_ = 0;
    number_ = 1;
    stopped_ = 0;
    unkfunc_dqv_0214baa8()->setDie(number_);
    data_020de2fc.unk_58 = 0;
    SoundManager::playSe(0x15a, 0);
}

THUMB void __cmd_dqv_0218b044::execute()
{
    if ((dss::g_Pad.edge() & 1) || (dss::g_Pad.edge() & 0x400)) {
        stopped_ = 1;
        data_020de3bc.unk_07 = 0;
        data_020de3bc.unk_06 = number_;
        data_020de3bc.unk_05 = number_;
    }
    if (frames_ > 30) {
        frames_ = 0;
        number_++;
        if (number_ > 6) {
            number_ = 1;
        }
        unkfunc_dqv_0214baa8()->setDie(number_);
    }
    frames_++;
}

THUMB int __cmd_dqv_0218b044::isEnd()
{
    if (stopped_ == 1) {
        unkfunc_dqv_0214baa8()->die_ = 0;
        SoundManager::stopSeWithIndex(0x15a, 0);
        return 5;
    }
    return 0;
}

THUMB void __cmd_dqv_0218b104::initialize()
{
}

THUMB void __cmd_dqv_0218b104::execute()
{
    TownPlayerManager::getSingleton()->flagMapLink_ = 1;
    data_020de37c.unk_20--;
}

THUMB int __cmd_dqv_0218b104::isEnd()
{
    if (TownStageManager::getSingleton()->getHitSurfaceIdByType(1) != -1) {
        if (onSurface_ == 0) {
            onSurface_ = 1;
            return 0x18;
        }
    } else {
        onSurface_ = 0;
    }
    if (data_020de37c.unk_20 <= 0) {
        TownWindowSystem::getSingleton()->openMessage(0xc9eb9, 1);
        return 0x15;
    }
    return 0;
}

// off the board: DqvGameStart to its way out, and the square to come back to
THUMB void __cmd_dqv_0218b16c::initialize()
{
    int map = data_020de37c.unk_10;
    int square = data_020de37c.unk_14;
    short dir = TownPlayerManager::getSingleton()->getDirection();
    dss::Fix32Vector3 pos(0, 0, 0);
    data_020a10f8.setExtraLinkTown(map, &pos, dir);
    data_020dc07c.unk_10 = square;
    data_020dc07c.unk_0c = 3;
    unkfunc_dqv_0214baa8()->showTimer(0);
    SoundManager::playSe(0x131, 0);
}

THUMB void __cmd_dqv_0218b16c::execute()
{
}

THUMB int __cmd_dqv_0218b16c::isEnd()
{
    return 0;
}

THUMB void __cmd_dqv_0218b1d0::initialize()
{
    unkfunc_dqv_0214baa8()->showTimer(0);
    TownWindowSystem::getSingleton()->openMessage(0xc9eb6, 1);
    g_TownMenuMessage.setYesNo();
    answer_ = 0;
}

THUMB void __cmd_dqv_0218b1d0::execute()
{
    TownPlayerManager::getSingleton()->flagMapLink_ = 1;
    int stat = g_TownMenuMessage.stat_;
    if (stat == 1) {
        answer_ = 1;
    }
    if (stat == 2) {
        answer_ = 2;
        unkfunc_dqv_0214baa8()->showTimer(1);
    }
}

THUMB int __cmd_dqv_0218b1d0::isEnd()
{
    if (answer_ == 1) {
        return 0x15;
    }
    if (answer_ == 2) {
        return 0x16;
    }
    return 0;
}

// the timed board: two dice give the steps (ten times the first, plus the
// second), sixty frames each
THUMB void __cmd_dqv_0218b248::initialize()
{
    TownPlayerManager::getSingleton()->setLock(1);
    data_020dc07c.unk_0c = 7;
    if (g_cmnPartyInfo.unk_c0[0] != -1) {
        ui_MsgSndSet(cmn::g_talkSound.getCharacterVoice(g_cmnPartyInfo.unk_c0[0]));
    } else {
        ui_MsgSndSet(0x32);
    }
    int message = 0;
    switch (data_0209d6cc.mapNo_) {
    case 0x20e:
        message = 0xc9ec5;
        break;
    case 0x212:
        message = 0xc9ec0;
        break;
    case 0x217:
        message = 0xc9eb1;
        break;
    }
    TownWindowSystem::getSingleton()->unkfunc_dqv_02148d6c(message, 3);
    phase_ = 0;
    total_ = 0;
    done_ = 0;
}

THUMB void __cmd_dqv_0218b248::execute()
{
    if (TownWindowSystem::getSingleton()->unkfunc_dqv_02148dec() == 1) {
        return;
    }
    if (unkfunc_dqv_0214baa8()->isDiceIdle() == 1) {
        switch (phase_) {
        case 0:
            number_ = dssrand::rand(6) + 1;
            total_ = number_ * 10;
            unkfunc_dqv_0214baa8()->rollDice(number_);
            phase_ = 1;
            break;
        case 1:
            unkfunc_dqv_0214baa8()->setDie(number_);
            if ((dss::g_Pad.edge() & 1) || (dss::g_Pad.edge() & 0x400)) {
                unkfunc_dqv_0214baa8()->setDie(0);
                number_ = dssrand::rand(6) + 1;
                total_ += number_;
                unkfunc_dqv_0214baa8()->rollDice(number_);
                phase_ = 2;
            }
            break;
        case 2:
            unkfunc_dqv_0214baa8()->setDie(number_);
            if ((dss::g_Pad.edge() & 1) || (dss::g_Pad.edge() & 0x400)) {
                unkfunc_dqv_0214baa8()->setDie(0);
                TextAPI::setMACRO0(0x71, 0xf0000000, total_);
                int message = 0;
                switch (data_0209d6cc.mapNo_) {
                case 0x20e:
                    message = 0xc9ec8;
                    break;
                case 0x212:
                    message = 0xc9ec3;
                    break;
                case 0x217:
                    message = 0xc9eb4;
                    break;
                }
                TownWindowSystem::getSingleton()->unkfunc_dqv_02148d6c(message, 1);
                phase_ = 3;
            }
            break;
        case 3:
            data_020de37c.unk_20 = total_ * 60;
            done_ = 1;
            break;
        }
    }
}

THUMB int __cmd_dqv_0218b248::isEnd()
{
    if (done_ == 1) {
        unkfunc_dqv_0214baa8()->unk_1738 = 1;
        TownPlayerManager::getSingleton()->setLock(0);
        unkfunc_dqv_0214baa8()->unk_1460 = 1;
        return 0x17;
    }
    return 0;
}

THUMB void __cmd_dqv_0218b458::initialize()
{
}

THUMB void __cmd_dqv_0218b458::execute()
{
}

THUMB int __cmd_dqv_0218b458::isEnd()
{
    return 0;
}

// leaving the board: the models' colours back, the saved board's map
THUMB void __cmd_dqv_0218b464::initialize()
{
    NNSG3dResTex* texture = getLastModelTexture();
    dss::Fix32Vector3 rate(0, 0, 0);
    applyModelPaletteRgbRate(texture, rate);
    TownPlayerManager::getSingleton()->setLock(1);
    data_020a10f8.setExtraLinkTown(data_020dc07c.getSavedBoard(), data_020dc07c.getSavedPos(), data_020dc07c.getSavedDir());
}

THUMB void __cmd_dqv_0218b464::execute()
{
}

THUMB int __cmd_dqv_0218b464::isEnd()
{
    return -1;
}
