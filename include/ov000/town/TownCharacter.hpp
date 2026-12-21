#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"
#include "main/cmn/MoveBase.hpp"
#include "main/dss/Render.hpp"
#include "main/data/DataObject.hpp"
#include "main/object/DisplayCharacter.hpp"
#include "main/object/GameMonster.hpp"
#include "main/object/ModelObject.hpp"
#include "main/cmn/TalkSoundManager.hpp"


// DQV: DQIV's index and position2d are gone
struct TOWN_CHARACTER {
    int enable;                                 // 0x00
    int charaIndex;                             // 0x04
    int dir;                                    // 0x08
    int ctrlNo;                                 // 0x0C
    dss::Fix32Vector3 position;                 // 0x10
    dss::Flag flag;                             // 0x1C  (its constructor clears it)
};

struct TOWN_SCRIPT_DATA {
    dss::Fix32Vector3 node[4];                  // 0x00
    int num[4];                                 // 0x30
    int frame;                                  // 0x40
    int counter;                                // 0x44
    int isEnd;                                  // 0x48
};

enum SCRIPT_MOVE_TYPE {
    MOVE_TYPE_NONE = 0,
    MOVE_TYPE_AREA = 1,
    MOVE_TYPE_ROOT = 2,
    MOVE_TYPE_PURSUE = 3,
    MOVE_TYPE_TO_PARTY = 4,
    MOVE_TYPE_SIMPLE_MOVE = 5,
    MOVE_TYPE_JUMP = 6,
    MOVE_TYPE_PASSIVE = 7,
    MOVE_TYPE_RANDOM = 8,
    MOVE_TYPE_REVESE = 9,
    MOVE_TYPE_BIG_ROCK = 10,
    MOVE_TYPE_WAIT = 11,
    MOVE_TYPE_FOLLOW_MAP_UID = 12               // DQV
};

struct SCRIPT_MOVE_DATA {
    dss::Fix32Vector3 vector[4];                // 0x00
    dss::Fix32 speed;                           // 0x30
    int frame;                                  // 0x34
    int counter;                                // 0x38
};

struct TownCharacterBase
{
    enum {
        CHANGE_NONE = 0,
        CHANGE_LINEARLY = 1,
        CHANGE_FADE_IN1 = 2,
        CHANGE_FADE_IN2 = 3,
        CHANGE_FADE_OUT1 = 4,
        CHANGE_FADE_OUT2 = 5
    };
    enum {
        TOWN_CHARACTER_NORMAL = 0,
        TOWN_CHARACTER_SLEEP = 1,
        TOWN_CHARACTER_MONSTER = 2,
        TOWN_CHARACTER_MODEL = 3,
        TOWN_CHARACTER_FURNITURE = 4
    };
    enum {
        RGB_CHANGE1 = 0,
        RGB_CHANGE2 = 1
    };

    // DQV's layout (0x15C long; DQIV's is 0x164)
    int charaData_;                             // 0x004  DQV: record of data/leveldata/dq5ds_chara_data.dat
    int collFlag_;                              // 0x008
    TOWN_CHARACTER data_;                       // 0x00C
    TOWN_SCRIPT_DATA script_;                   // 0x02C
    int type_;                                  // 0x078
    SCRIPT_MOVE_TYPE moveType_;                 // 0x07C
    SCRIPT_MOVE_DATA moveData_;                 // 0x080
    Render* render_;                            // 0x0BC
    dss::Camera* camera_;                       // 0x0C0
    cmn::MoveBase simpleMove_;                  // 0x0C4
    dss::Fix32Vector3 unk_dqv_114;              // 0x114  DQV
    dss::Fix32Vector3 addRGB;                   // 0x120
    dss::Fix32Vector3 setRGB;                   // 0x12C
    int waitCounter_;                           // 0x138
    cmn::TalkSoundManager::MESSAGESOUND voice_; // 0x13C  (DQIV's testFrame is gone)
    short swingIdx_;                            // 0x140
    short blinkCounter_;                        // 0x142
    short alphaCounter_;                        // 0x144
    short alphaFrame_;                          // 0x146
    short changeAlphaType_;                     // 0x148
    short rgbFrame_;                            // 0x14A
    short animCounter_;                         // 0x14C
    short moveIdx_;                             // 0x14E
    short rgbFrameMax_;                         // 0x150
    unsigned char alphaAdd_;                    // 0x152
    unsigned char remoteAlpha_;                 // 0x153
    signed char mapNo_;                         // 0x154
    signed char stageColl_;                     // 0x155
    signed char rgbChangeType_;                 // 0x156
    signed char m_talk_enable;                  // 0x157
    signed char unk_dqv_158;                    // 0x158  DQV
    signed char fadeAlpha_;                     // 0x159  DQV: the alpha a fade starts from (0x1F after setup)
    unsigned char unk_dqv_15a[2];               // 0x15A  DQV

    static int areaCheck_;                      //
    static int allEventLock_;                   //
    static int monsterTalk_;                    //
    static void unkfunc_resetStatics();         //
    void unkfunc_dqv_0213931c(dss::Fix32Vector3& pos, dss::Fix32Vector3& from, dss::Fix32Vector3& dir);  // DQV: slide a pushed object
    void unkfunc_dqv_02139fd8(int uid, dss::Fix32Vector3& offset, int face);  // DQV: follow a map object
    void unkfunc_dqv_0213a028();                // DQV: ... each frame
    void unkfunc_dqv_0213a0cc(int flag, int talk);  // DQV: flag 0x4000, m_talk_enable
    void unkfunc_dqv_0213a0f4();                // DQV
    void unkfunc_dqv_0213a12c(int flag);        // DQV: flag 0x8000

    TownCharacterBase();
    ~TownCharacterBase();
    virtual void setup(TOWN_CHARACTER& data);
    virtual void cleanup() = 0;
    virtual void execute();
    virtual void draw() = 0;
    virtual void setDir(int dir);
    virtual int getDir();
    virtual void setRotation(dss::Vector3<short>& rot);
    virtual void setDrawDir(unsigned short dir);                       // DQV
    virtual void setShadow(int flag);
    virtual void setAnimation(int flag);
    virtual void setNearCharacter(int flag);
    virtual void setDisplay(int flag);
    virtual int isDisplay();
    virtual void setSleepCharacter(int flag);
    virtual void setWriggleCharacter(int flag);
    virtual void setAlpha(unsigned char alpha);
    virtual unsigned char getAlpha();                       // DQV
    virtual void changePose(int pose);
    virtual void restorePose();
    virtual void requestReload();
    virtual void unkVirtual_50(int a, int b);               // DQV
    virtual int unkVirtual_54();                       // DQV: returns 0
    virtual void setBoxTestOff(int flag);                   // DQV
    virtual void setScale(dss::Fix32 scale);                // DQV
    virtual void setPaletteRate(unsigned char r, unsigned char g, unsigned char b, dss::Fix32 rate);
    virtual void setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b);
    virtual void setChangePaletteRate(dss::Fix32Vector3& rgb, int frame);
    virtual void setChangePaletteRate(unsigned char r, unsigned char g, unsigned char b, int frame);
    virtual bool isEndPalletRate();
    virtual void setPalletRate(dss::Fix32 rate);
    virtual void setPosition(dss::Fix32Vector3& pos);
    virtual void execPursueMove();
    virtual void execAreaMove();
    virtual void execRootMove();
    virtual void setMotion(int motion, int loop);
    virtual bool isMotion();
    virtual void setColor(int r, int g, int b);             // DQV
    virtual void execMovePassive();
    virtual void setMoveBigRock();
    virtual void execMoveBigRock();
    virtual void setMapUid(int uid);

    dss::Fix32Vector3& getPosition() { return data_.position; }  // DQV reads it through a reference
    void setScriptData(TOWN_SCRIPT_DATA& script);
    int isScriptEnd();
    void execWait();
    void execMove();
    void execRiseup();
    void execVanish();
    void execTremble();
    void setCollFlag(int flag);
    int getCollFlag();
    void changeRGB();
    void changeAlpha();
    void checkMoveColl(dss::Fix32Vector3& pos, dss::Fix32Vector3& next, dss::Fix32& a, dss::Fix32& b);
    void setMoveToParty();
    void setNextMoveToParty();
    void setSimpleMove();
    void setSimpleRot(short rot, int frame, int type);
    void setJumpMove(dss::Fix32Vector3 endPos, int frame);
    void jumpMove();
    void setLockRot(int flag);
    void setPosing(int pose);
    void setMovePassive();
    void setMoveReverse();
    void execMoveReverse();
    void setMoveRandom();
    void execMoveRandom();
    bool checkPlayerColl(dss::Fix32Vector3& pos);
    void setSwingRoundIdx();
    void setFadeType(int type, int frame);
    bool isEndFade();
    void setPersonalEventLock(int flag);
    void setMonsterSpeak(int flag);
    bool checkMonsterSpeak();
    void resetTalk();
    bool getSpeak();
    void setSpeak(int flag);
    bool getTalked();
    void setTalked(int flag);
    void setCounterTalk(int flag);
    bool getCounterTalk();
    bool isRotEnd();
    void setSwingRound(int flag);
    void setEnableLockWait(int count);
    void execMoveWait();
    bool isMoveWaitEnd();
    void setMotionLock(int flag);
    bool isMotionLock();
    void setRotFrame(int frame, short idx, int flag, int typeA);
    bool isRotFrameEnd();
    void setSurechigaiMapNo(int no);
    int getSurechigaiMapNo();
    void setVoice(int voice);
    bool checkVoice();
    cmn::TalkSoundManager::MESSAGESOUND getVoice();
};

struct TownCharacterFuniture : TownCharacterBase
{
    int mapUid_;                                // 0x164
    dss::Fix32 collR_;                          // 0x168

    TownCharacterFuniture();                    // DQV: ARM, in TownCharacterStorage.cpp
    ~TownCharacterFuniture();
    virtual void setup(TOWN_CHARACTER& data);
    virtual void setDisplay(int flag);
    virtual int isDisplay();
    virtual void execute();
    virtual void setAnimation(int flag);
    virtual void setNearCharacter(int flag);
    virtual void cleanup();
    virtual void setPosition(dss::Fix32Vector3& pos);
    virtual void execMovePassive();
    virtual void setMapUid(int uid);
    virtual void draw();
};

struct TownCharacterDraw : TownCharacterBase
{
    DisplayCharacter character_;                // 0x15C
    DataObject dataObject_;                     // 0x3B0 (DQIV +0x254)

    TownCharacterDraw();
    ~TownCharacterDraw();
    virtual void setup(TOWN_CHARACTER& data);
    virtual void execute();
    virtual void cleanup();
    virtual void setDir(int dir);
    virtual int getDir();
    virtual void draw();
    virtual void setDisplay(int flag);
    virtual int isDisplay();
    virtual void setShadow(int flag);
    virtual void setAnimation(int flag);
    virtual void setNearCharacter(int flag);
    virtual void setWriggleCharacter(int flag);
    virtual void setPosition(dss::Fix32Vector3& pos);
    virtual void setSleepCharacter(int flag);
    virtual void setAlpha(unsigned char alpha);
    virtual void changePose(int pose);
    virtual void restorePose();
    virtual void setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b);
    virtual bool isEndPalletRate();
    virtual void requestReload();
    virtual void setDrawDir(unsigned short dir);
    virtual unsigned char getAlpha();
    virtual void unkVirtual_50(int a, int b);
    virtual int unkVirtual_54();
    virtual void setBoxTestOff(int flag);
    virtual void setColor(int r, int g, int b);
};

// DQV: character type 4 (a model character of kind 1, TownCharacterManager::setup):
// 0x348 long; TownModelDraw with a ModelObjectSimple (no animations)
struct TownObjectDraw : TownCharacterBase
{
    ModelObjectSimple model_;                   // 0x15C
    short dirIdx_;                              // 0x334
    dss::Vector3<short> modelIdx3d_;            // 0x336
    int display_;                               // 0x33C
    int defaultIndex_;                          // 0x340
    dss::Fix32 basePalletRate_;                 // 0x344

    TownObjectDraw();
    ~TownObjectDraw();
    virtual void setup(TOWN_CHARACTER& data);
    virtual void cleanup();
    virtual void execute();
    virtual void draw();
    virtual void setDisplay(int flag);
    virtual int isDisplay();
    virtual void changePose(int pose);
    virtual void restorePose();
    virtual void requestReload();
    virtual void setScale(dss::Fix32 scale);
    virtual void setPosition(dss::Fix32Vector3& pos);
    virtual void setRotation(dss::Vector3<short>& rot);
    virtual void setAnimation(int flag);
    virtual void setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b);
    virtual void setPaletteRate(unsigned char r, unsigned char g, unsigned char b, dss::Fix32 rate);
    virtual void setDir(int dir);
    virtual void setPalletRate(dss::Fix32 rate);
    virtual int getDir();

    void loadModel();                           // data/chr/h<charaIndex>.nsbmd
    dss::Fix32Vector3 getPosition();
};

struct TownModelDraw : TownCharacterBase
{
    enum {
        X_MOVE = 0,
        Z_MOVE = 1
    };
    enum {
        ROOT0 = 0,
        ROOT1 = 1,
        ROOT2 = 2,
        ROOT3 = 3,
        ROOT4 = 4,
        ROOT5 = 5,
        ROOT_END1 = 6,
        ROOT_END2 = 7,
        FALL1 = 8,
        FALL2 = 9,
        END_FALL = 10
    };

    // DQV: 0x474 long; DQIV's loopSe_ and the big rock are gone
    ModelObject model_;                         // 0x15C
    short dirIdx_;                              // 0x460
    dss::Vector3<short> modelIdx3d_;            // 0x462
    int display_;                               // 0x468
    int defaultIndex_;                          // 0x46C
    dss::Fix32 basePalletRate_;                 // 0x470

    TownModelDraw();
    ~TownModelDraw();
    virtual void setup(TOWN_CHARACTER& data);
    virtual void cleanup();
    virtual void execute();
    virtual void draw();
    virtual void setDisplay(int flag);
    virtual int isDisplay();
    virtual void changePose(int pose);
    virtual void restorePose();
    virtual void requestReload();
    virtual void setScale(dss::Fix32 scale);    // DQV
    virtual void setAnimation(int flag);
    virtual void setPosition(dss::Fix32Vector3& pos);
    virtual void setRotation(dss::Vector3<short>& rot);
    virtual void setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b);
    virtual void setPaletteRate(unsigned char r, unsigned char g, unsigned char b, dss::Fix32 rate);
    virtual void setMotion(int motion, int loop);
    virtual bool isMotion();
    virtual void setDir(int dir);
    virtual void setPalletRate(dss::Fix32 rate);
    virtual int getDir();

    void loadModel();                           // DQV: data/chr/h<charaIndex>.nsbmd + animations
    dss::Fix32Vector3 getPosition();
};

struct TownMonsterDraw : TownCharacterBase
{
    // DQV's layout (0x1104 long): its own monster with a texture and palette loaded here
    DqvGameMonster monster_;                    // 0x15C
    TextureObject texture_;                     // 0x106C  the texture file's header
    DqvDataObject textureData_;                 // 0x10DC
    DqvDataObject animData_;                    // 0x10EC
    int display_;                               // 0x10FC
    int defaultIndex_;                          // 0x1100

    TownMonsterDraw();
    ~TownMonsterDraw();
    virtual void setup(TOWN_CHARACTER& data);
    virtual void cleanup();
    virtual void execute();
    virtual void draw();
    virtual void setDisplay(int flag);
    virtual int isDisplay();
    virtual void setNearCharacter(int flag);
    virtual void setAnimation(int flag);
    virtual void setPosition(dss::Fix32Vector3& pos);
    virtual void setPaletteRate(dss::Fix32 r, dss::Fix32 g, dss::Fix32 b);
    virtual void setMotion(int motion, int loop);
    virtual bool isMotion();
    virtual void setDir(int dir);
    virtual int getDir();
    virtual void changePose(int pose);
    virtual void restorePose();
    virtual void requestReload();
    virtual void setScale(dss::Fix32 scale);
    virtual void setAlpha(unsigned char alpha);

    static void setCamera(dss::Camera* camera);
};
