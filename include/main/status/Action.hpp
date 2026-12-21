#pragma once
#include <globaldefs.h>


namespace status{
    struct Action {
        Action();
        ~Action();
        unsigned short battleAction_;
        unsigned short usuallyAction_;
        unsigned char actionLevel_;
        unsigned char actionFlag_;
        void clear();
        int isEnable();
        void add(int battleAction, int usuallyAction);
        int getAction();
        int getUsuallyAction();
        int isRemember();
        void remember();                        // DQV: marks it remembering (flag 8)
        int isRemembering();
        void clearRemembering();

    };
}