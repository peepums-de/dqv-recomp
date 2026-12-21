#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/param/Param.hpp"
#include "ov000/Commands/TownCommand.hpp"
#include "ov000/town/TownStageManager.hpp"



struct TownFurnitureObject
{
    enum {
        PHASE_NONE = 0,
        PHASE_FIRST_MESSAGE = 1,
        PHASE_WAIT_OPEN = 2,
        PHASE_OPEN = 3,
        PHASE_WAIT_CLOSE = 4,
        PHASE_NEXT_MESSAGE = 5,
        PHASE_EXTEND_CLOSE = 6,
        PHASE_CLOSE = 7
    };
    enum {
        ANIM_NONE = 0,
        ANIM_NORMAL = 1,
        ANIM_OPEN = 2,
        ANIM_STAY = 3,
        ANIM_CLOSE = 4
    };
    static const int OPEN_ANIM_ENABLE = 1;
    static const int CLOSE_ANIM_ENABLE = 2;
    static const int CHECK_ANIM_FLAG = 4;
    static const int CHECK_MESSAGE_FLAG = 8;
    static const int DEFAULT_SETTING = OPEN_ANIM_ENABLE | CLOSE_ANIM_ENABLE | CHECK_MESSAGE_FLAG;

    param::CommonParam* common_;            /* 0x04 */
    int uid_;                               /* 0x08 */
    int data_;                              /* 0x0C */
    dss::BitFlag<unsigned char> furniture_; /* 0x10 */
    int openWindow_;                        /* 0x14 */
    int phase_;                             /* 0x18 */
    int index_;                             /* 0x1C */

    TownFurnitureObject();
    ~TownFurnitureObject();
    void setup(int uid, int data, param::CommonParam* common, int flag);
    virtual void setupExtend(int data);
    virtual bool isRiseupEnd();
    virtual void cleanup();
    void execute();
    void setMessage();
    void openObject();
    void closeObject();
    virtual void setFirstMessage();
    virtual void setSecondMessage() = 0;
    virtual void startRiseup();
    virtual bool endRiseup();
    virtual bool soundStart();
    dss::Fix32Vector3 getFurnPosition();
    unsigned int checkMsg();
    void addMessage(int message, bool serial);
    bool isFinish();
};

struct TownFurnitureEncount : TownFurnitureObject
{
    unsigned short monster_;                /* 0x20 */

    TownFurnitureEncount();
    ~TownFurnitureEncount();
    virtual void setupExtend(int data);
    virtual void setSecondMessage();
    virtual void cleanup();
};

struct TownFurnitureMessage : TownFurnitureObject
{
    TownFurnitureMessage();
    ~TownFurnitureMessage();
    virtual void setFirstMessage();
    virtual void setSecondMessage();
};

struct TownFurnitureNothing : TownFurnitureObject
{
    TownFurnitureNothing();
    ~TownFurnitureNothing();
    virtual void setSecondMessage();
};

struct TownFurnitureGold : TownFurnitureObject
{
    TownFurnitureGold();
    ~TownFurnitureGold();
    virtual void setSecondMessage();
    virtual void startRiseup();
    virtual bool endRiseup();
    void addPartyGold();
    virtual bool isRiseupEnd();
};

struct TownFurnitureItem : TownFurnitureObject
{
    static const int SOUND_WAIT = 190;          // DQV (DQIV 180)

    int counter_;                           /* 0x20 */

    TownFurnitureItem();
    ~TownFurnitureItem();
    virtual void setSecondMessage();
    virtual void startRiseup();
    virtual bool endRiseup();
    int addPlayerItem();
    virtual bool isRiseupEnd();
    virtual bool soundStart();
};

// DQV: the map's objects are records of dq5ds_furniture_data.dat (FurnitureData),
// their settings of dq5ds_furniture_param.dat (FurnitureParamData). DQIV's nothingGround,
// nothingWater, searchItem and monsterEncount are not in DQV
struct TownFurnitureManager
{
    static const int twinkleEffect = 0x38b;     // DQV (DQIV 0x38c)

    struct TwinklePoint {
        dss::Fix32Vector3 position;         /* 0x00 */
        int enable;                         /* 0x0C */
    };

    TownFurnitureObject* object_;           /* 0x00 */
    TownFurnitureNothing nothingObject_;    /* 0x04 */
    int unk_24;                             /* 0x24 */
    TownFurnitureMessage msgObject_;        /* 0x28 */
    TownFurnitureItem itemObject_;          /* 0x48 */
    TownFurnitureGold goldObject_;          /* 0x6C */
    TownFurnitureEncount encountObject_;    /* 0x8C */
    int first_;                             /* 0xB0  the map's first record (g_Stage.unk_dqv_a8) */
    int remiIndex_;                         /* 0xB4 */
    int size_;                              /* 0xB8 */
    int floorItem_;                         /* 0xBC */
    int phase_;                             /* 0xC0 */
    int force_;                             /* 0xC4 */
    int prevCheck_;                         /* 0xC8  what the last search found: 1 message, 2 item, 3 gold, 4 monster */
    TwinklePoint twinkle[16];               /* 0xCC */

    TownFurnitureManager();
    ~TownFurnitureManager();
    static TownFurnitureManager* getSingleton();
    void initialize();
    void terminate();
    void execute();
    bool isProcess();
    int getFurnitureIndex(int uid);             // DQV: the record's number in FurnitureData
    void draw();
    void returnFurnitureEncount();
    void openDoor(int uid);
    void closeDoor(int uid);
    bool isOpenDoor(int uid);
    void setFurnFlag(int uid, int flag);
    bool checkObject(int uid, int rev, int search, int floor);
    bool checkRevMessage(int index);
    int checkCoffer(int uid);                   // DQV: 1 taken (TownPlayerManager then skips its search lists)
    int getCofferType(int uid);
    int searchFloorItem();
    void setTwinklePoint();
    void drawTwinklePoint();
    bool unkfunc_dqv_02147770();                // DQV: as isProcess
    void bootSlot(int uid);
    bool mirrorTalk();                          // DQV: the leader's messages, no uid
    int getLeaderIndex();                       // DQV: CharacterInitData's unk_52 of the first member standing
};

