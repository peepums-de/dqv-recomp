// Dragon Quest V: not in DQIV. A random pick by weights (index i comes
// weights[i] times out of their sum); used by ov028
#include "main/dss/Random.hpp"

static unsigned char s_table[0x400];

ARM unsigned char unkfunc_dqv_020506ac(const unsigned char* weights, unsigned char count)
{
    int n = 0;
    for (unsigned char i = 0; i < count; i++) {
        for (unsigned char j = 0; j < weights[i]; j++) {
            s_table[n] = i;
            n++;
        }
    }
    return s_table[dssrand::rand(n)];
}
