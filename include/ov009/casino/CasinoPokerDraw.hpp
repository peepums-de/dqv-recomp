#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"
#include "main/data/DataObject.hpp"
#include "ov009/casino/PokerCard.hpp"

struct CasinoPokerDraw {
    static const int POKER_CARD_MAX = 5;

    dss::Fix32 m_card_distance;                 // 0x00
    dss::Fix32 m_card_depth;                    // 0x04
    dss::Fix32 m_card_space;                    // 0x08
    dss::Fix32 m_card_scale;                    // 0x0C
    dss::Fix32Vector3 m_default_pos[5];         // 0x10
    DataObject m_card_object[6];                       // 0x4C
    void* m_card_texture[6];                            // 0xAC
    PokerCard m_card[5];                        // 0xC4
    unsigned char unk_c54;                      // 0xC54  DQV (card 0's value from unkfunc_dqv_02129188)

    CasinoPokerDraw();
    ~CasinoPokerDraw();
    static CasinoPokerDraw* getSingleton();     
    void initialize();
    void setPoolPosition();
    void showTwoCards();                // DQV: two cards only, around the middle
    void terminate();
    void draw();
    void setCardReverse(int index);
    void setCardTexture(int index, int type, int number);
    void setupCardBacks();
    void setupCardEffects();
    void setCardPosition(int index, dss::Fix32Vector3 pos);
    dss::Fix32 getDistance();
    dss::Fix32 getSpace();
    void setCardAngle(int index, int angle);
    void setEffect(int index);
    void setCardVisible(int index, bool visible);       // DQV
    void unkfunc_dqv_02129188(int index, int value);    // DQV
    unsigned char unkfunc_dqv_021291b0();               // DQV: unk_c54
    dss::Fix32Vector3 getCardPosition(int index) { return m_card[index].getPosition(); }   // DQV
};
