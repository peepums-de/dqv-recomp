// Dragon Quest V: status::getRandomVariation from DQIV-DECOMP's src/main/status/ActionExec.cpp
// (DQV keeps it apart, between dss::arrayToIndex and dss::arrayToMinIndex)
#include "main/dss/Random.hpp"

namespace status {
    int getRandomVariation(int value, int under, int over);
}

THUMB int status::getRandomVariation(int value, int under, int over)
{
    return (dssrand::rand(under + over + 1) + (100 - under)) * value / 100;
}
