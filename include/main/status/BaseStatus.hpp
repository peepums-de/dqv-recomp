#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/dss/DssUtils.hpp"

namespace status{
    // DQV: the 16-bit values first, then the bytes (DQIV mixed them); setters for each
    struct BaseStatus {
        int exp_;                               // 0x00
        unsigned short strength_;               // 0x04
        unsigned short protection_;             // 0x06
        unsigned short hp_;                     // 0x08
        unsigned short hpMax_;                  // 0x0A
        unsigned short mp_;                     // 0x0C
        unsigned short mpMax_;                  // 0x0E
        unsigned char agility_;                 // 0x10
        unsigned char wisdom_;                  // 0x11
        unsigned char luck_;                    // 0x12
        unsigned char level_;                   // 0x13  DQV: in the saved record (g_MemberStore); HaveStatus copies it with the rest
        BaseStatus();
        ~BaseStatus();
        void clear();                           // DQV
        void setStrength(unsigned int str);     // DQV: the setters clamp (0-255, HP 0-9999, MP 0-999)
        static unsigned int getClampValue(unsigned int value, unsigned int min, unsigned int max);
        static unsigned int getMin(unsigned int a, unsigned int b);
        static unsigned int getMax(unsigned int a, unsigned int b);
        void addStrength(char str);
        void setAgility(unsigned int agi);
        void addAgility(char agi);
        void setProtection(unsigned int prot);
        void addProtection(char prot);
        void setWisdom(unsigned int wisd);
        void addWisdom(char wisd);
        void setLuck(unsigned int luck);
        void setHp(unsigned short hp);
        static unsigned short getClampValue2(unsigned short value, unsigned short min, unsigned short max);
        static unsigned short getMin2(unsigned short a, unsigned short b);
        static unsigned short getMax2(unsigned short a, unsigned short b);
        void setHpMax(unsigned short hp);
        void addHpMax(char hp);
        void setMp(unsigned short mp);
        void setMpMax(unsigned short mp);
        void addMpMax(char mp);
    };
}

