// Dragon Quest V (PC build): the int instantiations of dss::max, min, clamp and loop
// (include/main/dss/DssUtils.hpp). Retail has them at 0x02009368, 0x02009370, 0x02009358 and
// 0x020091f4 (Thumb), but no source file of the decomp defines them; the bodies follow that code.
#include "main/dss/DssUtils.hpp"

namespace dss {
    template <> int max<int>(int a, int b);
    template <> int min<int>(int a, int b);
    template <> int clamp<int>(int a, int b, int c);
    template <> int loop<int>(int x, int a, int b);
}

template <> int dss::max<int>(int a, int b)
{
    return a > b ? a : b;
}

template <> int dss::min<int>(int a, int b)
{
    return a < b ? a : b;
}

// min(max(a, b), c): the callers pass the value first or second (ScriptCommand.cpp passes 0 first)
template <> int dss::clamp<int>(int a, int b, int c)
{
    return min(max(a, b), c);
}

// Wraps x into [a, b]: past b it becomes a, below a it becomes b
template <> int dss::loop<int>(int x, int a, int b)
{
    if (x > b) {
        return a;
    }
    if (x < a) {
        return b;
    }
    return x;
}
