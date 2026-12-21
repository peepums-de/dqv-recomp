// Dragon Quest V: from DQIV-DECOMP's src/ov009/casino/PokerManager.cpp, changed to DQV's
#include "ov009/casino/PokerManager.hpp"
#include "ov009/casino/PokerJudgement.hpp"
#include "ov009/casino/PokerDoubleupSelectCard.hpp"
#include "ov009/casino/PokerDoubleupHighAndLow.hpp"
#include "main/dss/Random.hpp"
#include "main/status/PartyStatus.hpp"

THUMB PokerManager* PokerManager::getSingleton()
{
    static PokerManager pokerManager;
    return &pokerManager;
}

THUMB void PokerManager::allClear()
{
    for (int i = 0; i < 5; i++) {
        defaultNo_[i] = 0;
        chengeCard_[i] = 0;
        cardNo_[i] = 0;
        cardType_[i] = TYPE_SLIME;
        combinationCard_[i] = 0;
    }
    betCoin_ = 0;
    cardPosition_ = 0;
    winningCombination_ = 0;
    clearCard();
    clearDebugCard(-1);
    unk_a4.allClear();
}

THUMB void PokerManager::clearCard()
{
    for (int i = 0; i < 5; i++) {
        gameCard_[i].defaultNo_ = -1;
        gameCard_[i].type_ = -1;
        gameCard_[i].no_ = -1;
        changeCard_[i].defaultNo_ = -1;
        changeCard_[i].type_ = -1;
        changeCard_[i].no_ = -1;
    }
}

THUMB void PokerManager::clearDebugCard(int index)
{
    if (index == -1) {
        for (int i = 0; i < 5; i++) {
            debugCard_[i].defaultNo_ = -1;
            debugCard_[i].type_ = -1;
            debugCard_[i].no_ = -1;
        }
    } else {
        debugCard_[index].defaultNo_ = -1;
        debugCard_[index].type_ = -1;
        debugCard_[index].no_ = -1;
    }
}

THUMB void PokerManager::dealCard(int index)
{
    signed char count = 0;
    if (index == -1) {
        for (int i = 0; i < 5; i++) {
            chengeCard_[i] = -1;
        }
        for (int i = 0; i < 5; i++) {
            if (debugCard_[i].defaultNo_ != -1) {
                setGameCard(gameCard_, i, debugCard_[i].defaultNo_);
            } else {
                signed char changeCard = dssrand::rand(53);
                combinationCard_[i] = 0;
                while (count < i) {
                    if (changeCard == gameCard_[count].defaultNo_) {
                        changeCard = dssrand::rand(53);
                        count = 0;
                    } else {
                        count++;
                    }
                }
                setGameCard(gameCard_, i, changeCard);
                count = 0;
            }
        }
        clearDebugCard(-1);
    } else if (debugCard_[index].defaultNo_ != -1) {
        changeCard_[index].defaultNo_ = gameCard_[index].defaultNo_;
        setGameCard(gameCard_, index, debugCard_[index].defaultNo_);
    } else {
        signed char changeCard = dssrand::rand(53);
        while (count < 5) {
            if (changeCard == gameCard_[count].defaultNo_) {
                changeCard = dssrand::rand(53);
                count = 0;
            } else if (changeCard_[count].defaultNo_ != -1) {
                if (changeCard == changeCard_[count].defaultNo_) {
                    changeCard = dssrand::rand(53);
                    count = 0;
                } else {
                    count++;
                }
            } else {
                count++;
            }
        }
        changeCard_[index].defaultNo_ = gameCard_[index].defaultNo_;
        setGameCard(gameCard_, index, changeCard);
    }
}

THUMB void PokerManager::setBetCoin(int bet)
{
    if (bet > status::g_Party.unk_24) {
        betCoin_ = status::g_Party.unk_24;
    } else {
        betCoin_ = bet;
    }
}

THUMB int PokerManager::judgementCombination()
{
    winningCombination_ = PokerJudgement::getSingleton()->JudgeCombination();
    if (winningCombination_ == PokerJudgement::NO_PAIRS || winningCombination_ == PokerJudgement::ONE_PAIRS) {
        return PokerJudgement::NO_PAIRS;
    }
    return winningCombination_;
}

THUMB int PokerManager::getMultiple()
{
    static int diameter[] = {1, 1, 2, 4, 5, 10, 20, 50, 100, 500};  // DQV's payouts
    if (judgementCombination() == PokerJudgement::NO_PAIRS) {
        return 0;
    }
    return diameter[judgementCombination() - PokerJudgement::TWO_PAIRS];
}

THUMB void PokerManager::resetCombinationCard()
{
    for (int i = 0; i < 5; i++) {
        combinationCard_[i] = 0;
    }
}

THUMB void PokerManager::startSelectCard()
{
    unk_a4.dealCards(-1);
}

THUMB void PokerManager::setSelectCard(int active)
{
    bool b = false;
    if (active == 1) {
        b = true;
    }
    unk_a4.setAnswer(b);
}

THUMB int PokerManager::getSelectCard()
{
    return unk_a4.judge();
}

THUMB int PokerManager::getSelectCardType(int active)
{
    int type = changeCardType(unk_a4.nextCard());
    if (active == 1) {
        type = changeCardType(unk_a4.current_);
    }
    return type;
}

THUMB int PokerManager::getSelectCardNo(int active)
{
    int no = changeCardNo(unk_a4.nextCard());
    if (active == 1) {
        no = changeCardNo(unk_a4.current_);
    }
    return no;
}

THUMB void PokerManager::setGameCard(POKER_CARD* card, int index, int defaultNo)
{
    card[index].defaultNo_ = defaultNo;
    card[index].type_ = defaultNo / 13;
    if (defaultNo == 52) {
        card[index].no_ = -1;
    } else {
        card[index].no_ = defaultNo % 13;
    }
}

THUMB int PokerManager::changeCardNo(int cardNo)
{
    if (cardNo == 52) {
        return -1;
    }
    return cardNo % 13;
}

THUMB int PokerManager::changeCardType(int cardNo)
{
    return cardNo / 13;
}
