// Dragon Quest V: a global object (4 bytes at 0x020EFB48) asking whether the game
// runs part 4 (DQIV's GAME_END_PART); DQV's, not in DQIV
#include "main/global/DqvGameEndCheck.hpp"
#include "main/global/GlobalDQ4.hpp"

// (defined before its constructor: then the destructor's record follows it in .bss, as in DQV)
DqvGameEndCheck data_020efb48;

THUMB DqvGameEndCheck::DqvGameEndCheck()
{
}

THUMB DqvGameEndCheck::~DqvGameEndCheck()
{
}

THUMB bool DqvGameEndCheck::isGameEndPart()
{
    if (g_GlobalDQ4.isPartId(4)) {
        return 1;
    }
    return 0;
}

