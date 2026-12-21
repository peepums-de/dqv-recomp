#pragma once
#include <globaldefs.h>


struct GlobalDQ4Task {
    virtual void vf00();                        // called when the task starts
    virtual void vf04();                        // called when the task ends
    virtual void vf08();                        // called every frame
    virtual void vf0c();                        // called every frame
    virtual void vf10();                        // called every frame
};


// DQV: the task-end function is a static of GlobalDQ4.cpp (s_taskEndFunc), the
// hook keeps the part change and frame functions
struct GlobalDQ4TaskHook {
    // vtable                                   // 0x00
    void (*partChangeFunc_)();                  // 0x04  DQV: after a part change with GlobalDQ4::unk_74 set
    void (*frameFunc_)();                       // 0x08  called every frame

    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
};


struct GlobalDQ4 {
    GlobalDQ4Task* task_[24];                     // 0x00
    GlobalDQ4Task* currentTask_;                  // 0x60
    int part_id_;                               // 0x64  current task
    int prevPartId_;                            // 0x68
    int nextPartId_;                            // 0x6C
    int unk_70;                                 // 0x70
    int unk_74;                                 // 0x74  DQV: call the part change hook once
    int unk_78;                                 // 0x78  (DQIV's unk_74)
    int frameCount_;                            // 0x7C  DQV: frames waited for the next part

    GlobalDQ4();
    ~GlobalDQ4();
    void run(int partId);                      // run (never returns)
    void setTask(int partId, GlobalDQ4Task* task);   // register task
    void setNextPartId(int partId);                      // set next task
    int getNextPartId();                                 // next task
    int getPartId();                                 // current task (13 = battle auto feed)
    int isPartId(int partId);                       // part_id_ == partId
    static void setFrameFunc(void (*func)());  // the frame hook
    static void setPartChangeFunc(void (*func)());  // DQV: the part change hook
    static void setTaskEndFunc(void (*func)());  // the task end hook
    static void startTask(GlobalDQ4Task* task);
    static void endTask(GlobalDQ4Task* task);
    static void execTask(GlobalDQ4Task* task);
};

extern GlobalDQ4 g_GlobalDQ4;
