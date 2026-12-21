#pragma once
#include <globaldefs.h>
#include "main/profile/Profile.hpp"

// one save slot as shown by the load/save menus (DQV's: 0x54 long)
struct profile::CatalogView {
    int useFlag_;                               // 0x00
    int id_;                                    // 0x04
    char name_[32];                             // 0x08
    char restart_[20];                          // 0x28
    int savetype_;                              // 0x3C
    int chapter_;                               // 0x40
    int level_;                                 // 0x44
    int town_;                                  // 0x48
    int time_;                                  // 0x4C
    int unk_50;                                 // 0x50  DQV: the record's byte at 0x12
};

// backup memory access (header at 0, current bank at 0x200, banks of 0x3c00 bytes from 0x400)
struct profile::SaveLoad {
    static int asyncBank_;
    static int asyncResult_;
    static Profile* asyncBuff_;
    static int lastSleep_;
    static int catalogRecent_;
    static CatalogView catalogView_[3];         // DQV: 3 (getCatalogView still fills a 4th, over MapChurchData's statics)

    static int checkbank(int bank);
    static CatalogView* getCatalogView();
    static int getCatalogRecent();
    static int loadbank(int bank);
    static bool savebank(int bank, SAVETYPE type);
    static void savebankAsync(int bank, SAVETYPE type);
    static int savebankAsyncWait();
    static int savebankAsyncResult();
    static bool killbank(int bank);
    static int verifybank(int bank);
    static bool memorysave(unsigned int seek, void* buff, unsigned int size);
    static void memorysaveAsync(unsigned int seek, void* buff, unsigned int size);
    static int memorysaveAsyncWait();
    static int memorysaveAsyncResult();
    static bool memoryload(unsigned int seek, void* buff, unsigned int size);
    static void setCatalogMacro(CatalogView* view);
    static int getPlaceNameNo(int chapter, char* name);
    static int getPlaceNameByChapter(int chap);
    static int isThisMap(const char* map, const char* name);
    static int isCardOK();
    static int checkBackup();
    static int setSaveBank(int bank);
    static int getSaveBank();
};
