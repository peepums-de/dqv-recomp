#pragma once
#include <globaldefs.h>

enum {
    TYPE_SLIME,
    TYPE_CROWN,
    TYPE_SWORD,
    TYPE_SHIELD,
    TYPE_JOKER,
};
typedef int CARD_TYPE;

// DQV: three bytes (DQIV: shorts)
typedef struct {
    signed char defaultNo_;                     // 0x00
    signed char type_;                          // 0x01
    signed char no_;                            // 0x02
} POKER_CARD;

// DQV: the double-up, high and low over ten cards, a member of PokerManager
// (src/ov012/casino/PokerHighAndLow.cpp; DQIV had PokerDoubleupSelectCard and
// PokerDoubleupHighAndLow); the class name is ours
struct DqvPokerUnk {
    signed char count_;                         // 0x00  rounds played
    signed char current_;                       // 0x01  the card shown
    signed char cards_[10];                     // 0x02  the cards to come
    int answer_[10];                            // 0x0C  1: high

    void allClear();                // reset (PokerManager::allClear)
    void dealCards(int except);      // deal eleven cards (not this one)
    int nextCard();                 // the next card
    void setAnswer(bool high);       // the answer
    int judge();                 // judge: 0 lost, 1 won, 2 a draw (dealt again)
    int getCardRank(int card);         // a card's rank (the ace 13, the joker 14)
};

struct PokerManager {
    int defaultNo_[5];                          // 0x00
    int chengeCard_[5];                         // 0x14
    int cardNo_[5];                             // 0x28
    CARD_TYPE cardType_[5];                     // 0x3C
    int cardPosition_;                          // 0x50
    int winningCombination_;                    // 0x54
    int combinationCard_[5];                    // 0x58 
    int betCoin_;                               // 0x6C
    int getCoin_;                               // 0x70
    // DQV: no groundSlum_ here (PokerJudgement reads the cards at 0x74)
    POKER_CARD gameCard_[5];                    // 0x74
    POKER_CARD changeCard_[5];                  // 0x83
    POKER_CARD debugCard_[5];                   // 0x92
    DqvPokerUnk unk_a4;                         // 0xA4  DQV

    static PokerManager* getSingleton();
    void allClear();
    void clearCard();
    void clearDebugCard(int index);
    void dealCard(int index);
    void setBetCoin(int bet);                   // DQV: capped by the party's casino coins
    int judgementCombination();
    int getMultiple();
    void resetCombinationCard();
    // DQV: the double-up through unk_a4 (DQIV's high and low is gone)
    void startSelectCard();
    void setSelectCard(int active);
    int getSelectCard();
    int getSelectCardType(int active);
    int getSelectCardNo(int active);
    void setGameCard(POKER_CARD* card, int index, int defaultNo);
    int changeCardNo(int cardNo);
    int changeCardType(int cardNo);
    int getCardNo(int index) { return gameCard_[index].no_; }
    int getCardType(int index) { return gameCard_[index].type_; }
    void setGetCoin(int get) { getCoin_ = get; }
};
