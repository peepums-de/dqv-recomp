// Dragon Quest V: from DQIV-DECOMP's src/main/dss/CsvData.cpp, changed to DQV's (Thumb; 900 rows, shrunk after reading)
#include "main/dss/CsvData.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/UnkMemory.hpp"

THUMB void CsvRow::unkfunc_020571c4()
{
    for (int i = 0; i < 8; i++) {
        column_[i] = -1;
    }
}

THUMB void CsvRow::unkfunc_020571e4(int index, int offset)
{
    column_[index] = offset;
}

THUMB short CsvRow::unkfunc_020571f0(int index)
{
    return column_[index];
}

THUMB CsvData::CsvData() : text_(0)
{
}

THUMB CsvData::~CsvData()
{
}

THUMB void CsvData::unkfunc_02057234(const char* filename, int a)
{
    data_.setup(filename, a, 1);
    text_ = (char*)data_.getAddr();
    size_ = data_.getSize();
}

THUMB void CsvData::unkfunc_0205726c(const char* filename, int a)
{
    unkfunc_02057234(filename, a);
    row_ = (CsvRow*)dssAlloc(&g_appHeap, 0x3840, -0x20);  // DQIV: 0x2800 (640 rows)
    for (int i = 0; i < 0x384; i++) {
        row_[i].unkfunc_020571c4();
    }
    int pos = 0;
    int row = 0;
    int column = 0;
    row_[row].unkfunc_020571e4(column, pos);
    char* text = text_;
    do {
        if (text[pos] == ',') {
            text[pos] = 0;
            pos++;
            column++;
            row_[row].unkfunc_020571e4(column, pos);
        } else if (text[pos] == '\r' && text[pos + 1] == '\n') {
            text[pos] = 0;
            text[pos + 1] = 0;
            pos += 2;
            row++;
            column = 0;
            row_[row].unkfunc_020571e4(column, pos);
        } else {
            pos++;
        }
    } while (pos < size_);
    // DQV: the rows shrunk to the ones used
    int size = row * sizeof(CsvRow);
    CsvRow* rows = (CsvRow*)dssAlloc(&g_appHeap, size, 0x20);
    dss::memcpy(rows, row_, size);
    dssFree(&g_appHeap, row_);
    row_ = rows;
    rowCount_ = row;
}

THUMB char* CsvData::unkfunc_02057368(int row, int column)
{
    if (rowCount_ <= row) {
        return 0;
    }
    if (row_[row].unkfunc_020571f0(column) == -1) {
        return 0;
    }
    return text_ + row_[row].unkfunc_020571f0(column);
}
