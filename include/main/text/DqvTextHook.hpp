#pragma once
#include "main/text/TextAPI.hpp"

// DQV: the text extractor's hook (src/main/text/DqvTextHook.cpp): the member store's
// names and voices for macro 0x50000000, the bag's name, and the message numbers of
// macros 16-87
struct DqvTextExtractorHook : TextExtractorHook {
    virtual int extract(char* dst, int size, int type, unsigned int no);
};
extern DqvTextExtractorHook data_020ef2e0;
