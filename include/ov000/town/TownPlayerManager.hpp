#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/global/StageLink.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "main/cmn/MoveBase.hpp"
#include "main/object/DisplayCharacter.hpp"
#include "ov000/town/TownPlayerAction.hpp"
#include "ov000/town/TownPartyDraw.hpp"
#include "ov000/town/TownPartyAction.hpp"
#include "ov000/town/TownDoorAction.hpp"

enum CAMERA_ROT_TYPE {
    ROT_NONE = 0,
    ROT_TO_R = 1,
    ROT_TO_L = 2,
    ROT_TO_NORTH = 3,
    ROT_TO_NORTH_END = 4,
    ROT_TO_NORTH_FREE = 5
};

enum TEXTURE_ANIM {
    ANIM_NONE = 0,
    MANYA_DANCE1 = 1,
    MANYA_DANCE2 = 2,
    ANIM_END = 3
};

enum EXIT_LOCK_TYPE {
    EXIT_LOCK_DOOR = 1,
    EXIT_LOCK_KAIDAN = 2,
    EXIT_LOCK_TABI = 4,
    EXIT_LOCK_RURA = 8
};

enum RESET_EXIT_LOCK_TYPE {
    RESET_EXIT_LOCK_DOOR = 1,
    RESET_EXIT_LOCK_KAIDAN = 2,
    RESET_EXIT_LOCK_TABI = 4,
    RESET_EXIT_LOCK_RURA = 8,
    RESET_EXIT_ALL = -1
};

struct TownFurnitureManager;

// DQV: 0x3F14 long (DQIV 0x179C), its singleton at ov001 0x02153BF0; the
// script move is cmn::PlayerManager's, the player's actions are members of
// player_ (DQIV: singletons). Code at ov001 0x0213CE30-0x0213EDB8.
/* vtable 0x021517DC */
struct TownPlayerManager : cmn::PlayerManager {
    virtual void setPosition(dss::Fix32Vector3& pos);
    virtual dss::Fix32Vector3& getPosition();
    virtual short getDirection();
    virtual void setDirection(short dirIdx);
    virtual void resetParty();
    virtual void unkVirtual_14() { partyDraw_.resetDrawPartyCount(); }
    virtual void unkVirtual_18() { partyDraw_.resetAlpha(); }
    virtual void unkVirtual_1c() { party_.setMoveFirst(1); }
    virtual int unkVirtual_20() { return party_.isMoveFirst(); }
    virtual void unkVirtual_24() { partyDraw_.setDrawPartyOne(); }
    virtual void unkVirtual_28() { partyDraw_.setDrawPartyNone(); }
    virtual int getPartyCount() { return partyDraw_.countReal_; }
    // (emitted at the end of TownPlayerManager.cpp in the reverse of this order)
    virtual int unkVirtual_34(int index) { return partyDraw_.partyDispAlpha_[index]; }
    virtual void unkVirtual_38(int index, char add) { partyDraw_.addAlpha(index, add); }
    virtual int unkVirtual_30(int index) { return party_.isEqalNextPos(index); }
    virtual void unkVirtual_3c();               // DQV: empty
    virtual int unkVirtual_40();                // DQV: the map object searched is one the script listed

    TownPartyDraw partyDraw_;                   // 0x00A4
    TownPlayerAction player_;                   // 0x26BC
    TownPartyAction party_;                     // 0x3B30
    int flagIdoLink_;                           // 0x3E70
    int exitLock_;                              // 0x3E74
    int unk_3e78;                               // 0x3E78  DQV: 1 once the first frame ran (the player's actions run)
    int remoteFlag_;                            // 0x3E7C
    int rotLock_;                               // 0x3E80
    int scriptType_;                            // 0x3E84
    int searchMapUid_;                          // 0x3E88
    char frmDir_;                               // 0x3E8C
    char charDir_;                              // 0x3E8D
    short frmDirIdx_;                           // 0x3E8E
    int idoMess_;                               // 0x3E90
    int tabiLink_;                              // 0x3E94
    CAMERA_ROT_TYPE cameraRot_;                 // 0x3E98
    CAMERA_ROT_TYPE prev_cameraRot_;            // 0x3E9C
    int allShadowReset_;                        // 0x3EA0
    int shadowSet_;                             // 0x3EA4
    int mapChangeSE_;                           // 0x3EA8  (DQIV: txAction_ before it)
    int txCounter_;                             // 0x3EAC
    int scriptRotFlag_;                         // 0x3EB0
    int scriptColl_;                            // 0x3EB4
    int riseupIndex_;                           // 0x3EB8
    int unk_3ebc;                               // 0x3EBC  DQV
    int unk_3ec0;                               // 0x3EC0  DQV
    int walkCounter_;                           // 0x3EC4  (the debug page's WK)
    int defaultClip_;                           // 0x3EC8
    int effectPosFlag_;                         // 0x3ECC
    dss::Fix32Vector3 effectPos_;               // 0x3ED0
    dss::Fix32Vector3 exitPos_;                 // 0x3EDC  DQV: where the player came in (setup)
    short exitDirIdx_;                          // 0x3EE8  DQV: facing the way in
    int mapLinkStarted_;                        // 0x3EEC  DQV: 1 once a map change started
    int unk_3ef0;                               // 0x3EF0  DQV
    int unk_3ef4;                               // 0x3EF4  DQV
    int unk_3ef8;                               // 0x3EF8  DQV: the raft's forced ride (TownIkadaAction2 clears it)
    int unk_3efc;                               // 0x3EFC  DQV: the map uids unkVirtual_40 accepts, from
    int unk_3f00;                               // 0x3F00  DQV: ... to
    int scriptMapUid_;                          // 0x3F04  DQV: script type 8 follows this map object
    dss::Fix32Vector3 scriptMapUidOffset_;      // 0x3F08  DQV: at this offset

    TownPlayerManager();
    ~TownPlayerManager();
    static TownPlayerManager* getSingleton();
    void initialize();
    void terminate();
    void execute();
    void unkfunc_dqv_0213d0e8();                // DQV: runs the player's actions
    void draw();
    void setup();
    void cleanup();
    void unkfunc_02133764();
    void normalExec();
    int mormalMapLink();
    int execMapLink();
    void inputPad(int padDir);
    void inputClear();
    void lockMapLink(EXIT_LOCK_TYPE type);
    void resetMapLink(RESET_EXIT_LOCK_TYPE type);
    void setPartyToFirst(dss::Fix32Vector3& pos);
    void setFormation(int frmDir, int charaDir, dss::Fix32 speed);
    void setStepLength(dss::Fix32 length) { party_.s_stepLength = length; }   // DQV (our name)
    void setRemote(int flag);
    bool isLock();
    void setLock(int lock);
    void setCameraRotToNorth();
    void setCameraRot();
    void setSimpleMove(dss::Fix32Vector3& prev, dss::Fix32Vector3& next, int frame);
    void setSpeedMove(dss::Fix32Vector3& prev, dss::Fix32Vector3& next, dss::Fix32 speed);
    void setJumpMove(dss::Fix32Vector3& endPos, int frame);
    bool isFinish();
    void setMapUidMove(int flag, int mapUid, dss::Fix32Vector3& offset);    // DQV: script type 8
    void setCameraRotType(CAMERA_ROT_TYPE type);
    bool isIdoLinkPos();
    int getDamageColor(int type);
    void setShadow();
    void checkMenuAction(int action);
    void scriptExecute();
    void setScriptRot(int frame, short idx, int flag);
    void setStartEraseParty();
    void rizeupSet(int icon);
    bool rizeupEnd();
    int getInpasMapObj();
    bool getPlayerCopyInfo(int playerNo, dss::Fix32Vector3& pos, short& idx, int& charNo);
    void setIkadaSpeedMove(dss::Fix32Vector3& prev, dss::Fix32Vector3& next, dss::Fix32 speed);
    void setIkadaFrameMove(dss::Fix32Vector3& prev, dss::Fix32Vector3& next, int frame);
    void unkfunc_dqv_0213e748();                // DQV: the raft moves by script
    void rizeupSetParty(int charaNo, int markNo);
    void setVanAndBasha();
    bool isSaveAndBattleOK();
    int unkfunc_dqv_0213e81c(int flag);         // DQV: search the map object in front
    int unkfunc_dqv_0213e93c();                 // DQV: a link to another map's spot (DQIV's idoLink)
    bool unkfunc_dqv_0213e9e8();                // DQV: someone to talk to in front
    bool unkfunc_dqv_0213ea50(int mapUid);      // DQV: the map object faces the player
    void unkfunc_dqv_0213eb8c();                // DQV
    void unkfunc_dqv_0213ebd8();                // DQV: the members' widths from CharacterWidthData

    void setPlayerSleep(int sleep) { partyDraw_.setSleep(sleep); }
    void setEffectPos(dss::Fix32Vector3& pos) { effectPos_ = pos; }
    void setLockRot(int lock) { rotLock_ = lock; }
};
