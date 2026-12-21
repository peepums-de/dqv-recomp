#pragma once
#include "globaldefs.h"

namespace cmn {
    // DQV: the number of areas in use is a member (DQIV: a static)
    struct ResourceStorage {
        unsigned int maxStorage_;   /* 0x004 */
        int refCounter_[256];       /* 0x008 */
        int index_[256];            /* 0x408 */
        int counter_;               /* 0x808 */

        ResourceStorage();
        ~ResourceStorage();
        virtual void initialize();
        virtual void terminate();
        virtual int loadResource(int id) = 0;
        virtual void releaseResource(int id) = 0;
        int getResource(int id);
        int getRefCounter(int id);
        void restoreResource(int id);
        int getEmptyArea();
        int getResourceArea(int id);
    };
}
