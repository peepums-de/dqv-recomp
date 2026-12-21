#pragma once
#include "string.h"
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "GameInfo.hpp"
#include "main/status/HaveItemSack.hpp"

struct Global;

namespace status {
    struct GameFlag;
}

class profile {
public:
    struct CatalogView;
    struct SaveLoad;
    // DQV's save (0x3B50 bytes, DQIV's 0x3300): the sections below one after
    // the other. The names are DQIV's where the data is the same.
    struct PROFILE_SYSTEM {
        unsigned int MAGIC;                     // 0x00
        unsigned int VER;                       // 0x04
        unsigned int CHECKSUM;                  // 0x08
        unsigned int UNIQUEID;                  // 0x0C
        unsigned char BOOKNO;                   // 0x10
        unsigned char SAVETYPE;                 // 0x11
        unsigned char unk_12;                   // 0x12  flag 0x226 of data_020D432C
        unsigned char pad_13;
    };
    enum SAVETYPE {
        SAVETYPE_NONE = 0,
        SAVETYPE_CHURCH = 1,
        SAVETYPE_INTERVAL = 2,
        SAVETYPE_RESUME = 3,
        SAVETYPE_NEW = 4,
        SAVETYPE_INVALID = 255
    };
    // the party: money, the bag, the places
    struct PROFILE_PARTY {
        unsigned int GOLD;                      // 0x000
        unsigned int unk_004;                   // 0x004
        unsigned int unk_008;                   // 0x008
        unsigned int unk_00c;
        unsigned int unk_010;                   // 0x010
        unsigned int unk_014;                   // 0x014
        unsigned int unk_018[2];
        unsigned short SACKITEM[263];           // 0x020
        unsigned char SACKCOUNT[263];           // 0x22E
        unsigned char pad_335;
        unsigned short unk_336[10];             // 0x336  each place's character
        unsigned short pad_34a;
        int unk_34c[10];                        // 0x34C  each place's member
        int unk_374[4];                         // 0x374
        int unk_384[7];                         // 0x384
        int unk_3a0[2];                         // 0x3A0  a place (-1: none)
        unsigned short unk_3a8[2];              // 0x3A8  its icon
        unsigned short unk_3ac[26];             // 0x3AC
        char SACKNAME[0x1c];                    // 0x3E0
        unsigned int unk_3fc;                   // 0x3FC
        unsigned char unk_400[0x1c];
    };
    // a party member (DQIV: PROFILE_PLAYER)
    struct PROFILE_PLAYER {
        unsigned int EXP;                       // 0x00
        unsigned short HP;                      // 0x04
        unsigned short HPMAX;                   // 0x06
        unsigned short MP;                      // 0x08
        unsigned short MPMAX;                   // 0x0A
        unsigned short INDEX;                   // 0x0C  the member (0: none)
        unsigned short ITEM[12];                // 0x0E  0x8000: equipped
        unsigned char unk_26;                   // 0x26
        unsigned char unk_27;                   // 0x27
        char NAME[0x12];                        // 0x28
        unsigned char unk_3a;                   // 0x3A
        unsigned char unk_3b;                   // 0x3B
        unsigned char STRENGTH;                 // 0x3C
        unsigned char PROTECTION;               // 0x3D
        unsigned char AGILITY;                  // 0x3E
        unsigned char WISDOM;                   // 0x3F
        unsigned char LUCK;                     // 0x40
        unsigned char LEVEL;                    // 0x41
        unsigned char unk_42;                   // 0x42  0x80: MemberStore's unk_20
        unsigned char pad_43;
    };
    // where the party is
    struct PROFILE_PLACE {
        short PARTY_D;                          // 0x00
        unsigned short pad_02;
        int PARTY_X;                            // 0x04
        int PARTY_Y;                            // 0x08
        int PARTY_Z;                            // 0x0C
        int SHIP_X;                             // 0x10
        int SHIP_Y;                             // 0x14
        int SHIP_Z;                             // 0x18
        short SHIP_D;                           // 0x1C
        short SHIP_MAP;                         // 0x1E
        int unk_20[3];                          // 0x20
        int unk_2c;                             // 0x2C
        int RIDEON;                             // 0x30
        int unk_34;                             // 0x34
        unsigned char unk_38[0x18];
        char RESTART[0x10];                     // 0x50
        char CHURCH[0x10];                      // 0x60
        unsigned char FIELDTYPE;                // 0x70
        unsigned char pad_71[3];
        VecFx32 unk_74;                         // 0x74
        VecFx32 unk_80;                         // 0x80
        VecFx32 unk_8c;                         // 0x8C
        VecFx32 unk_98;                         // 0x98
        VecFx32 unk_a4;                         // 0xA4
        int unk_b0;                             // 0xB0
        int unk_b4;                             // 0xB4
        unsigned char unk_b8[9];                // 0xB8
        unsigned char pad_c1[3];
        int unk_c4;                             // 0xC4
        int unk_c8;                             // 0xC8
        int unk_cc;                             // 0xCC
        int unk_d0;                             // 0xD0
        int unk_d4;                             // 0xD4
        int unk_d8;                             // 0xD8
        int unk_dc[4];                          // 0xDC
        unsigned char unk_ec[0x10];
    };
    // the options, the flags, the time
    struct PROFILE_STATE {
        char SACKSORT;                          // 0x000
        char BGM_VOLUME;                        // 0x001
        char SE_VOLUME;                         // 0x002
        char BATTLE_SPEED;                      // 0x003
        unsigned char GLOBALFLAG[0x80];         // 0x004  data_020D432C
        unsigned char AREAFLAG[0x80];           // 0x084  data_020D42AC
        int unk_104;                            // 0x104
        unsigned char CHAPTER;                  // 0x108
        unsigned char pad_109;
        short unk_10a[9];                       // 0x10A
        unsigned int PLAYTIME;                  // 0x11C
        unsigned short WORLDTIME;               // 0x120
        unsigned char TIMEZONE;                 // 0x122
        unsigned char unk_123;                  // 0x123
        // DQV: DqvStageFlags's (unkfunc_dqv_02031af8/02031bb0)
        unsigned char SYMBOLFLAG[16];           // 0x124
        unsigned short MAPVEIL[16];             // 0x134
        unsigned char FURNFLAG[128];            // 0x154
        unsigned char DOOROPENFLAG[32];         // 0x1D4
        unsigned char BREAKFLAG[32];            // 0x1F4  only in a save of type 3
        int unk_214[10];                        // 0x214  DqvStageFlags unk_0f0's x
        int unk_23c[10];                        // 0x23C  y
        int unk_264[10];                        // 0x264  z
        unsigned char unk_28c[0x29c - 0x28c];   // 0x28C
        unsigned char unk_29c[8];               // 0x29C
        unsigned char unk_2a4[0x2d4 - 0x2a4];
        unsigned char unk_2d4[0x40];            // 0x2D4
        int unk_314[10];                        // 0x314
        unsigned char unk_33c[10];              // 0x33C
        unsigned short unk_346;                 // 0x346
        unsigned short unk_348;                 // 0x348
        unsigned short unk_34a;                 // 0x34A
        unsigned short unk_34c;                 // 0x34C
        unsigned short unk_34e;                 // 0x34E
        unsigned short unk_350;                 // 0x350
        unsigned short ENCOUNT;                 // 0x352
        unsigned char unk_354[0x58];            // 0x354
        unsigned char unk_3ac[0xc];
    };
    // a monster's battle record
    struct PROFILE_MONSTER {
        unsigned short KILL;                    // 0x00
        unsigned short ITEMCOUNT;               // 0x02
        unsigned char LEVEL;                    // 0x04
        unsigned char ENCOUNT;                  // 0x05
    };
    // a surechigai envoy
    struct PROFILE_ENVOY {
        unsigned int UNIQUE;                    // 0x00  0: none
        unsigned int unk_04;                    // 0x04
        unsigned int unk_08;                    // 0x08
        unsigned char unk_0c;                   // 0x0C
        unsigned char unk_0d;                   // 0x0D
        unsigned char NAME[0x1c];               // 0x0E
        unsigned char HERONAME[0x1a];           // 0x2A
        unsigned char unk_44[0x88];             // 0x44  (DQIV: TOWNNAME, COMMENT)
    };
    struct PROFILE_RECORD {
        PROFILE_SYSTEM system;                  // 0x0000
        PROFILE_PARTY party;                    // 0x0014
        PROFILE_PLAYER player[97];              // 0x0430
        PROFILE_PLACE place;                    // 0x1DF4
        PROFILE_STATE state;                    // 0x1EF0
        PROFILE_MONSTER monster[202];           // 0x22A8
        PROFILE_ENVOY envoy[25];                // 0x2764
    };
    struct Profile {
        PROFILE_SYSTEM* pSYSTEM;                // 0x00
        PROFILE_PARTY* pPARTY;                  // 0x04
        PROFILE_PLAYER* pPLAYER;                // 0x08
        PROFILE_PLACE* pPLACE;                  // 0x0C
        PROFILE_STATE* pSTATE;                  // 0x10
        PROFILE_MONSTER* pMONSTER;              // 0x14
        PROFILE_ENVOY* pENVOY;                  // 0x18
        PROFILE_RECORD profiledata_;            // 0x1C
        unsigned char profiledummy_[0xb0];      // 0x3B6C

        void presetMember();
        void collectGameFlag(unsigned char* flagBuf, status::GameFlag* gameFlag);
        void deliverGameFlag(status::GameFlag* gameFlag, unsigned char* flagBuf);
        int calcCheckSum();
        bool isValidData();
        void func_0203faa4(char* dst, unsigned int size, const char* src);
        void func_0203fab4(VecFx32* dst, const VecFx32* src);
        void func_0203fac4(VecFx32* dst, const VecFx32* src);
        int collectDATA(int bookNo, int saveType);
        void func_0203fb54();                   // the monsters (DQIV: collectDATA_MONSTER)
        void collectDATA_ENVOY();
        void func_0203fc40(int bookNo, int saveType);   // PROFILE_SYSTEM
        void func_0203fcb4();                   // PROFILE_STATE
        void func_0203feb0();                   // PROFILE_PARTY
        void collectDATA_PLAYER();
        void func_020401c8();                   // PROFILE_PLACE
        int deliverDATA(int);
        void func_0204055c();                   // the monsters (DQIV: deliverDATA_MONSTER)
        void deliverDATA_ENVOY();
        void deliverRESTART_MAP(dss::Fix32Vector3* pos, short dir);
        void func_020406b4();                   // PROFILE_SYSTEM
        void func_020406dc();                   // PROFILE_STATE
        void func_0204088c();                   // PROFILE_PARTY
        void deliverDATA_PLAYER();
        void func_02040b80();                   // PROFILE_PLACE
    };
};

