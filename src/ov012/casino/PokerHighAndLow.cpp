// Dragon Quest V (no DQIV counterpart; the names are ours): the poker
// double-up, high and low over ten cards (see PokerManager.hpp)
#include "ov009/casino/PokerManager.hpp"
#include "main/dss/Random.hpp"

THUMB void DqvPokerUnk::allClear()
{
    current_ = 0;
    count_ = 0;
    for (int i = 0; i < 10; i++) {
        cards_[i] = 0;
        answer_[i] = 1;
    }
}

THUMB void DqvPokerUnk::dealCards(int except)
{
    allClear();
    signed char deck[11] = {0};
    for (int i = 0; i < 11; i++) {
        deck[i] = 0;
    }
    for (int i = 0; i < 11; i++) {
        deck[i] = dssrand::rand(53);
        if (i > 0) {
            int j = 0;
            while (j < i) {
                if (deck[i] == deck[j]) {
                    deck[i] = dssrand::rand(53);
                    j = 0;
                } else {
                    j++;
                }
                if (except != -1 && except == deck[j]) {
                    deck[i] = dssrand::rand(53);
                    j = 0;
                }
            }
        }
    }
    current_ = deck[0];
    for (int i = 1; i < 11; i++) {
        cards_[i - 1] = deck[i];
    }
}

THUMB int DqvPokerUnk::nextCard()
{
    return cards_[count_ % 10];
}

THUMB void DqvPokerUnk::setAnswer(bool high)
{
    answer_[count_ % 10] = high;
}

THUMB int DqvPokerUnk::judge()
{
    int index = count_ % 10;
    int result = 1;
    count_++;
    int now = getCardRank(current_);
    int next = getCardRank(cards_[index]);
    if (now > next && answer_[index] == 1) {
        result = 0;
    } else if (now < next && answer_[index] == 0) {
        result = 0;
    } else if (now == next) {
        result = 2;
        dealCards(-1);
    }
    if (result != 2) {
        signed char card = cards_[index];
        if (index == 9) {
            dealCards(card);
        }
        current_ = card;
    }
    return result;
}

THUMB int DqvPokerUnk::getCardRank(int card)
{
    signed char rank = card % 13;
    if (card == 52) {
        return 14;
    }
    if (rank == 0) {
        return 13;
    }
    return rank;
}
