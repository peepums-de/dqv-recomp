#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "ov001/fld/FieldData.hpp"

struct FieldCollInfo;

namespace fld {
    struct FieldStage {
        FieldData fieldData;                                                        // 0x0000
        int map_;                                                                   // 0x2870
        int change_;                                                                // 0x2874
        int unk_2878;                                                               // 0x2878 DQV: 1 draws carrier 1 as if its flag were set

        FieldStage();
        ~FieldStage();
        static FieldStage* getSingleton();
        void setDispSymbol(int id, int disp) { fieldData.setDispSymbol(id, disp); }
        int searchKanban(int x, int y, dss::Vector2<dss::Fix32>* pos) { return fieldData.searchKanban(x, y, pos); }
        void initialize();
        void terminate();
        FieldData* getFieldData();
        void execute();
        void draw();
        void drawPlayer();
        void setOffset(int val);
        void setPosition(dss::Fix32Vector3& pos);
        int getBlockAttr(int bx, int by);
        int getBlockAttr2(int bx, int by);
        dss::Fix32Vector3 getSymbolPosition(int index);
        int getSearchSymbolAttach(dss::Fix32Vector3 pos, int* id);
        void ChangeTime(int apply);
        dss::Vector2<int> calcDrawPosition(dss::Fix32Vector3& pos);
        void setSymbolFlag(int uid);
        void eraseSymbol(int id);
        // DQV: the tiles around (bx, by), clockwise from above
        void unkfunc_dqv_02133478(int bx, int by, int* attr);              // getBlockAttr2 of each
        void unkfunc_dqv_021334e0(int bx, int by, FieldCollInfo* coll);     // unkfunc_dqv_02133548 of each
        int unkfunc_dqv_02133548(int bx, int by);                           // a wall (attribute 8) or off the map
        void unkfunc_dqv_02133574(int bx, int by, FieldCollInfo* coll);     // unkfunc_dqv_021335dc of each
        int unkfunc_dqv_021335dc(int bx, int by);
        void unkfunc_dqv_02133668(int bx, int by, FieldCollInfo* coll);     // getBlockAttr of each, with corners
    };
}
