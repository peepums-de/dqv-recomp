#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/dss/Camera.hpp"
#include "ov000/Commands/TownCommand.hpp"
#include "ov000/town/TownStageManager.hpp"

struct TownFurnitureControlBase
{
    static const int FLAG_GARBAGE_CORRECT = 1;

    int counter_;                           /* 0x04 */
    int frame_;                             /* 0x08 */
    int uid_;                               /* 0x0C */
    int enable_;                            /* 0x10 */
    dss::BitFlag<unsigned char> flag_;      /* 0x14 */

    TownFurnitureControlBase();
    ~TownFurnitureControlBase();
    virtual void execute();
    virtual int getType() = 0;
    virtual void setup(int uid, int frame);
    virtual void cleanup();
    virtual void setFurnitureMove(int uid, int frame, dss::Fix32Vector3& start, dss::Fix32Vector3& goal);
    virtual void setFurnitureFade(int uid, int frame, int fade, int priority);
    virtual void setFurnitureRot(int uid, int frame, dss::Fix32Vector3& start, dss::Fix32Vector3& goal);  // DQV
    virtual void setGroupMove(int mask, int frame, dss::Fix32Vector3& vec);  // DQV: TownFurnitureControlGroupMove's
    virtual void setGroupRot(int mask, int frame, dss::Fix32Vector3& vec);  // DQV: TownFurnitureControlGroupRot's
    virtual bool isEnd();                       // DQV: defined in TownFurnitureControlGroupRot.cpp (ARM)
    void setGarbageCorrect(bool flag);
    bool isGarbageCorrect();
};

struct TownFurnitureControlFade : TownFurnitureControlBase
{
    int fade_;                              /* 0x18 */
    int priority_;                          /* 0x1C */

    TownFurnitureControlFade();
    ~TownFurnitureControlFade();
    virtual void execute();
    virtual void cleanup();
    virtual void setFurnitureFade(int uid, int frame, int fade, int priority);
    virtual int getType() { return 2; }
};

struct TownFurnitureControlMove : TownFurnitureControlBase
{
    dss::Fix32Vector3 start_;               /* 0x18 */
    dss::Fix32Vector3 goal_;                /* 0x24 */

    TownFurnitureControlMove();
    ~TownFurnitureControlMove();
    virtual void setFurnitureMove(int uid, int frame, dss::Fix32Vector3& start, dss::Fix32Vector3& goal);
    virtual void execute();
    virtual void cleanup();
    virtual int getType() { return 0; }
};

struct TownFurnitureControlMove2 : TownFurnitureControlBase
{
    dss::Fix32Vector3 start_;               /* 0x18 */
    dss::Fix32Vector3 goal_;                /* 0x24 */

    TownFurnitureControlMove2();
    ~TownFurnitureControlMove2();
    virtual void execute();
    virtual void cleanup();
    virtual int getType() { return 0; }
};

// DQV: type 3, turns a map object (ov001 0x0212df58-0x0212e020)
struct TownFurnitureControlRot : TownFurnitureControlBase
{
    dss::Fix32Vector3 start_;               /* 0x18 */
    dss::Fix32Vector3 goal_;                /* 0x24 */

    TownFurnitureControlRot();
    ~TownFurnitureControlRot();
    virtual void execute();
    virtual void cleanup();
    virtual void setFurnitureRot(int uid, int frame, dss::Fix32Vector3& start, dss::Fix32Vector3& goal);
    virtual int getType() { return 3; }
};

// DQV: type 4, moves a group of map objects (ov001 0x0212c5ac-0x0212c630)
struct TownFurnitureControlGroupMove : TownFurnitureControlBase
{
    dss::Fix32Vector3 add_;                 /* 0x18  added each frame */

    TownFurnitureControlGroupMove();
    ~TownFurnitureControlGroupMove();
    virtual void execute();
    virtual void cleanup();
    virtual void setGroupMove(int mask, int frame, dss::Fix32Vector3& vec);
    virtual int getType() { return 4; }
};

// DQV: type 5, turns a group of map objects (ov001 0x0212c514-0x0212c5ac)
struct TownFurnitureControlGroupRot : TownFurnitureControlBase
{
    dss::Fix32Vector3 add_;                 /* 0x18  added each frame */

    TownFurnitureControlGroupRot();
    ~TownFurnitureControlGroupRot();
    virtual int getType() { return 5; }
    virtual void execute();
    virtual void cleanup();
    virtual void setGroupRot(int mask, int frame, dss::Fix32Vector3& vec);
};

struct TownFurnitureControlStorage
{
    TownFurnitureControlMove move_[8];      /* 0x000 */
    TownFurnitureControlFade fade_[16];     /* 0x180 */
    TownFurnitureControlMove2 move2_[8];    /* 0x380 */
    TownFurnitureControlRot rot_[8];        /* 0x500  DQV */
    TownFurnitureControlGroupMove groupMove_[8];      /* 0x680  DQV */
    TownFurnitureControlGroupRot groupRot_[8];      /* 0x7A0  DQV */
    int fadeCounter_;                       /* 0x8C0 */
    int moveCounter_;                       /* 0x8C4 */
    int moveCounter2_;                      /* 0x8C8 */
    int rotCounter_;                        /* 0x8CC  DQV */
    int groupMoveCounter_;                       /* 0x8D0  DQV */
    int groupRotCounter_;                       /* 0x8D4  DQV */

    TownFurnitureControlStorage();
    ~TownFurnitureControlStorage();
    void initialize();
    void terminate();
    TownFurnitureControlBase* getContainer(int type);
    void restoreContainer(int type);
};

struct TownFurnitureControlManager
{
    TownFurnitureControlStorage storage_;           /* 0x000 */
    TownFurnitureControlBase* furnControl_[24];     /* 0x8D8 */
    static int s_count;                             // DQV: controls running (execute does nothing at 0)

    TownFurnitureControlManager();
    ~TownFurnitureControlManager();
    static TownFurnitureControlManager* getSingleton();
    void initialize();
    void terminate();
    void execute();
    bool isEnd(int index);
    int setFurnitureMove(int uid, int frame, dss::Fix32Vector3& goal);
    int setFurnitureFade(int uid, int frame, int fade, int priority);
    int setFurnitureRot(int uid, int frame, dss::Fix32Vector3& goal);  // DQV
    int setGroupMove(int group, int frame, dss::Fix32Vector3& vec);  // DQV: moves the map objects of group 1-8 (flag 0x100 << (group - 1))
    int setGroupRot(int group, int frame, dss::Fix32Vector3& vec);   // DQV: turns them
    void cleanup(int index);
    void setGarbageCorrect(int index, bool flag);
    bool isGarbageCorrect(int index);
};
