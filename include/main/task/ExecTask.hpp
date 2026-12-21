#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

struct ExecTask {
    // vtable                           // 0x00
    dss::Flag flag_;                    // 0x04

    ExecTask();
    ~ExecTask();
    bool execute();
    virtual void setup();
    virtual void exec();
    void terminate();
    virtual void cleanup();
    virtual bool isEnd();
};

// DQV only (names ours): a task whose setup and cleanup each subclass gives,
// waiting for the battle message (and with waitAll_, for the auto feed to end)
struct ExecTask2 {
    // vtable                           // 0x00
    dss::Flag flag_;                    // 0x04
    int waitAll_;                       // 0x08

    ExecTask2();
    ~ExecTask2();
    bool execute();
    virtual void setup() = 0;
    virtual void exec();
    virtual void cleanup() = 0;
    virtual bool isEnd();
};

struct ExecTaskManager {
    // vtable                           // 0x00
    dss::Flag flag_;                    // 0x04
    ExecTask* pExecTask_[16];           // 0x08
    int currentId_;                     // 0x48

    ExecTaskManager() { flag_.clear(); }
    ~ExecTaskManager() {}
    virtual void initialize();
    void terminate();
    bool execute();
    void unkfunc_02035bb8();
    void resister(int id, ExecTask* task);
};

// DQV only: runs ExecTask2s one after another; a subclass registers them
struct ExecTaskManager2 {
    // vtable                           // 0x00
    dss::Flag flag_;                    // 0x04
    int currentId_;                     // 0x08
    ExecTask2* pExecTask_[16];          // 0x0c

    ExecTaskManager2() { flag_.clear(); }
    virtual void setupTasks() = 0;
    virtual void cleanupTasks() = 0;
    void initialize();
    void terminate();
    bool execute();
    void reset();
    void resister(int id, ExecTask2* task);
};

