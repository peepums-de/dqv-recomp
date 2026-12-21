// Dragon Quest V: which encounter tile a map or a place on the world map
// has (main 0x02036BBC-0x02036D94, Thumb; DQV's own): a map's from the
// EncountLayoutData records (by its kind and number, falling back to the
// kind before), the world map's from the grids of data_020d3d40.
#include "main/encount/Encount.hpp"
#include "main/data/LevelData.hpp"
#include "main/global/DqvGlobal.hpp"

// the world map's grid widths (ov005's fieldGridSize records, DqvFieldBattleTables.cpp;
// main reads them as ints of their own: config/eur/aliases.txt)
extern const int fieldGridWidth18;
extern const int fieldGridWidth1c;
extern const int fieldGridWidth20;
extern const int fieldGridWidth24;
extern const int fieldGridWidth28;
extern const int fieldGridWidth10;
extern const int fieldGridWidth14;

int unkfunc_dqv_02036c98(int kind, int mapNo);
int unkfunc_dqv_02036cec(int x, int y);
int unkfunc_dqv_02036d04(int x, int y);
int unkfunc_dqv_02036d1c(int x, int y);
int unkfunc_dqv_02036d34(int x, int y);
int unkfunc_dqv_02036d4c(int x, int y);
int unkfunc_dqv_02036d64(int x, int y);
int unkfunc_dqv_02036d7c(int x, int y);

THUMB encount::Encount::DqvUnk02036bbc::DqvUnk02036bbc()
{
}

THUMB encount::Encount::DqvUnk02036bbc::~DqvUnk02036bbc()
{
}

THUMB void encount::Encount::DqvUnk02036bbc::unkfunc_dqv_02036bc4(int a, int mapNo)
{
    unk_00 = a;
    tileId_ = unkfunc_dqv_02036c98(a, mapNo);
    if (tileId_ == 0) {
        if (unk_00 == 3) {
            unk_00 = 2;
            tileId_ = unkfunc_dqv_02036c98(2, mapNo);
        }
        if (tileId_ == 0) {
            if (unk_00 == 2) {
                unk_00 = 1;
            }
            tileId_ = unkfunc_dqv_02036c98(unk_00, mapNo);
        }
    }
}

THUMB void encount::Encount::DqvUnk02036bbc::unkfunc_dqv_02036c08(int a, int mode, LandType land, int x, int y)
{
    if (mode == 0) {
        if (a == 1) {
            tileId_ = unkfunc_dqv_02036cec(x, y);
        }
        if (a == 2) {
            tileId_ = unkfunc_dqv_02036d04(x, y);
            if (land == 0) {
                tileId_ = unkfunc_dqv_02036d34(x, y);
            }
        }
        if (a == 3) {
            tileId_ = unkfunc_dqv_02036d1c(x, y);
            if (land == 0) {
                tileId_ = unkfunc_dqv_02036d4c(x, y);
            }
        }
    }
    if (mode == 1) {
        tileId_ = unkfunc_dqv_02036d64(x, y);
    }
    if (mode == 2) {
        tileId_ = unkfunc_dqv_02036d64(x, y);
    }
    if (mode == 3) {
        tileId_ = unkfunc_dqv_02036d7c(x, y);
    }
}

// DQV: a map's tile from its EncountLayoutData record (0: none)
THUMB int unkfunc_dqv_02036c98(int kind, int mapNo)
{
    for (unsigned int i = 0; i < EncountLayoutData::s_table.count_; i++) {
        EncountLayoutRecord* record = EncountLayoutData::get(i);
        if (kind == record->kind_ && mapNo == record->mapNo_) {
            return record->tileId_;
        }
    }
    return 0;
}

THUMB int unkfunc_dqv_02036cec(int x, int y)
{
    return data_020d3d40.unk_18[x + y * fieldGridWidth18];
}

THUMB int unkfunc_dqv_02036d04(int x, int y)
{
    return data_020d3d40.unk_1c[x + y * fieldGridWidth1c];
}

THUMB int unkfunc_dqv_02036d1c(int x, int y)
{
    return data_020d3d40.unk_20[x + y * fieldGridWidth20];
}

THUMB int unkfunc_dqv_02036d34(int x, int y)
{
    return data_020d3d40.unk_10[x + y * fieldGridWidth10];
}

THUMB int unkfunc_dqv_02036d4c(int x, int y)
{
    return data_020d3d40.unk_14[x + y * fieldGridWidth14];
}

THUMB int unkfunc_dqv_02036d64(int x, int y)
{
    return data_020d3d40.unk_24[x + y * fieldGridWidth24];
}

THUMB int unkfunc_dqv_02036d7c(int x, int y)
{
    return data_020d3d40.unk_28[x + y * fieldGridWidth28];
}
