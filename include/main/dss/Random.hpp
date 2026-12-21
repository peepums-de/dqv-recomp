#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"

class dssrand {
public:
    struct Random {
        unsigned int state;      // Offset +0 (0x0211a7c4)
        unsigned int multiplier; // Offset +4 (0x0211a7c8)
        unsigned int increment;  // Offset +8 (0x0211a7cc)
    };

    static void unkfunc_02080cec();     // seed from OS_GetLowEntropyData (MATH_InitRand32-like)
    static int rand(int n);
#ifdef DQ5_PC
    static Random state_;  // mwcc's dssrand::dssrand (clang refuses a member named as its class): pc/game/Random.cpp
#else
    static Random dssrand; 
#endif
};

extern "C" void OS_GetLowEntropyData(unsigned int buffer[8]);

// DQV: a random index by weights (src/main/dss/RandomTable.cpp; ov028)
unsigned char unkfunc_dqv_020506ac(const unsigned char* weights, unsigned char count);
