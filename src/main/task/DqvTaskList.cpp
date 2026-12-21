// Dragon Quest V: runs tasks one after the other (DQV only)
#include "main/task/DqvTask.hpp"

ARM DqvTaskList::DqvTaskList()
{
    flag_.clear();
}

ARM DqvTaskList::~DqvTaskList()
{
}

ARM void DqvTaskList::begin()
{
    clear();
    flag_.flag_ |= 1;
    initialize();
}

ARM void DqvTaskList::finish()
{
    terminate();
    flag_.flag_ &= ~1;
}

ARM bool DqvTaskList::execute()
{
    if (!flag_.check(1)) {
        begin();
    }
    if (!flag_.check(2)) {
        if (tasks_[index_] != 0) {
            if (!tasks_[index_]->run()) {
                index_++;
                if (tasks_[index_] == 0) {
                    onLastTask(index_);
                }
                if (tasks_[index_] == 0) {
                    flag_.flag_ |= 2;
                }
            }
        } else {
            flag_.flag_ |= 2;
        }
    }
    if (!flag_.check(2)) {
        return true;
    }
    finish();
    return false;
}

ARM void DqvTaskList::clear()
{
    flag_.clear();
    index_ = 0;
    for (int i = 0; i < 32; i++) {
        tasks_[i] = 0;
    }
}

ARM void DqvTaskList::set(int index, DqvTask* task)
{
    tasks_[index] = task;
}

ARM void DqvTaskList::onLastTask(int index)
{
}
