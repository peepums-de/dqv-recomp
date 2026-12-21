#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

// DQV: a task run frame by frame (0x0206e514-0x0206e890, src/main/task/DqvTask.cpp)
struct DqvTask {
    // vtable 0x0209C1CC                        // 0x00
    dss::Flag flag_;                            // 0x04  1: started

    DqvTask();
    ~DqvTask();
    bool run();                                 // true while it runs
    virtual void start();
    virtual void end();
    virtual void update();
    virtual int isEnd();
};

// switches between registered tasks; one can be put aside and resumed
struct DqvTaskSwitcher {
    DqvTask* tasks_[24];                        // 0x00
    DqvTask* current_;                          // 0x60
    int id_;                                    // 0x64
    int prevId_;                                // 0x68
    int nextId_;                                // 0x6C  -1: none
    int savedId_;                               // 0x70  -1: none

    DqvTaskSwitcher();
    ~DqvTaskSwitcher();
    void reset();
    void update();
    void set(int id, DqvTask* task);
    void setNext(int id);
    int getId();
    bool isId(int id);
    int getPrevId();
    void suspend(int id);                       // runs task id, the current one waits
    void resume();
};

// runs its tasks one after the other
struct DqvTaskList {
    // vtable 0x0209C1E4                        // 0x00
    dss::Flag flag_;                            // 0x04  1: started, 2: done
    int index_;                                 // 0x08
    DqvTask* tasks_[32];                        // 0x0C

    DqvTaskList();
    ~DqvTaskList();
    void begin();
    void finish();
    bool execute();                             // true while it runs
    void clear();
    void set(int index, DqvTask* task);
    virtual void initialize() = 0;
    virtual void terminate() = 0;
    virtual void onLastTask(int index);         // index: the empty slot reached
};
