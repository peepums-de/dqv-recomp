// Dragon Quest V: from DQIV-DECOMP's src/main/profile/Profile.cpp, changed to DQV's
// (Thumb; DQV's save: 0x80 bytes of flags, the record cleared here, copy helpers)
#include "main/profile/Profile.hpp"
#include "main/status/GameFlag.hpp"

#define PROFILE_MAGIC 0x65747261                // 'arte'
#define PROFILE_VERSION 0x0bf807ce

THUMB void profile::Profile::presetMember()
{
    this->pSYSTEM = &this->profiledata_.system;
    this->pPARTY = &this->profiledata_.party;
    this->pPLAYER = this->profiledata_.player;
    this->pPLACE = &this->profiledata_.place;
    this->pSTATE = &this->profiledata_.state;
    this->pMONSTER = this->profiledata_.monster;
    this->pENVOY = this->profiledata_.envoy;
    dss::memset(&this->profiledata_, 0xd5, sizeof(this->profiledata_));
    dss::memset(this->profiledummy_, 0xc5, sizeof(this->profiledummy_));
}

THUMB void profile::Profile::collectGameFlag(unsigned char* flagBuf, status::GameFlag* gameFlag)
{
    for (int i = 0; i < 0x80; i++) {
        int bits = 0;
        for (int j = 0; j < 8; j++) {
            bits <<= 1;
            bits |= gameFlag->check(i * 8 + j);
        }
        flagBuf[i] = bits;
    }
}

THUMB void profile::Profile::deliverGameFlag(status::GameFlag* gameFlag, unsigned char* flagBuf)
{
    for (int i = 0; i < 0x80; i++) {
        int bits = flagBuf[i];
        int mask = 0x80;
        for (int j = 0; j < 8; j++) {
            if (bits & mask) {
                gameFlag->set(i * 8 + j);
            } else {
                gameFlag->remove(i * 8 + j);
            }
            mask >>= 1;
        }
    }
}

THUMB int profile::Profile::calcCheckSum()
{
    PROFILE_RECORD* data = &profiledata_;
    unsigned int oldSum = data->system.CHECKSUM;
    int sum = 0;

    data->system.CHECKSUM = 0;

    unsigned char* p = (unsigned char*)data;
    unsigned int i = 0;
    do {
        sum += *p++;
        i++;
    } while (i < sizeof(*data));

    data->system.CHECKSUM = sum;

    if (sum == oldSum) {
        return 1;
    }
    return 0;
}

THUMB bool profile::Profile::isValidData()
{
    PROFILE_SYSTEM* system = &profiledata_.system;
    if (system->MAGIC != PROFILE_MAGIC) {
        return false;
    }
    if (system->VER == PROFILE_VERSION) {
        return true;
    }
    return false;
}

THUMB void profile::Profile::func_0203faa4(char* dst, unsigned int size, const char* src)
{
    dss::strcpy_s(dst, size, src);
}

THUMB void profile::Profile::func_0203fab4(VecFx32* dst, const VecFx32* src)
{
    *dst = *src;
}

THUMB void profile::Profile::func_0203fac4(VecFx32* dst, const VecFx32* src)
{
    *dst = *src;
}
