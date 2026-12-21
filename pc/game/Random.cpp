// PC build: src/main/dss/Random.cpp with the state renamed dssrand::state_
// (mwcc's dssrand::dssrand: a member named as its class, which clang
// refuses). Same code; pc/datamap.txt gives state_ the retail address.
#include <globaldefs.h>
#include "main/dss/Random.hpp"

dssrand::Random dssrand::state_;

void dssrand::unkfunc_02080cec()
{
    unsigned int buffer[8];
    unsigned int seed = 0;
    OS_GetLowEntropyData(buffer);
    for (int i = 0; i < 8; i++) {
        seed += buffer[i];
    }
    state_.state = seed;
    state_.multiplier = 0x5d588b65;
    state_.increment = 0x269ec3;
}

int dssrand::rand(int n) {
    unsigned int masked_n;

    state_.state = state_.multiplier * state_.state + state_.increment;

    masked_n = (unsigned int)n & 0xFFFF;

    if (masked_n != 0) {
        return ((((state_.state >> 16) * masked_n) >> 16) & 0xFFFF);
    }
    return ((state_.state >> 16) & 0xFFFF);
}
