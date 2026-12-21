#pragma once
#include <globaldefs.h>

// DQV: a singleton (a static in getSingleton, at 0x020A1618) that reads the story
// flags at 0x020D432C: whether flag 0xC8 and another are set, and how many of
// flags 1-20 are (the town menu asks it); not named yet
struct DqvUnk020a1618 {
    DqvUnk020a1618();
    ~DqvUnk020a1618();
    static DqvUnk020a1618* getSingleton();
    void initialize();                            // DQV: empty (0x02015B88)
    int unkfunc_dqv_02015b8c(unsigned int flag);  // flag 0xC8 and this one
    int unkfunc_dqv_02015bb0();                   // flags 1-20 set
};
