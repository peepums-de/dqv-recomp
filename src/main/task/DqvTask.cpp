// Dragon Quest V: tasks run frame by frame (DQV only)
#include "main/task/DqvTask.hpp"

// DQV: a switcher nothing uses (only its static constructor refers to it)
DqvTaskSwitcher data_0211d01c;

ARM DqvTask::DqvTask()
{
    flag_.clear();
}

ARM DqvTask::~DqvTask()
{
}

ARM bool DqvTask::run()
{
    if (!flag_.check(1)) {
        flag_.clear();
        flag_.flag_ |= 1;
        start();
    }
    update();
    if (!isEnd()) {
        return true;
    }
    end();
    flag_.clear();
    return false;
}

ARM void DqvTask::start()
{
}

ARM void DqvTask::end()
{
}

ARM void DqvTask::update()
{
}

ARM int DqvTask::isEnd()
{
    return true;
}

ARM DqvTaskSwitcher::DqvTaskSwitcher()
{
    current_ = 0;
    id_ = 0;
    prevId_ = -1;
    nextId_ = -1;
    savedId_ = -1;
}

ARM DqvTaskSwitcher::~DqvTaskSwitcher()
{
}

ARM void DqvTaskSwitcher::reset()
{
    current_ = 0;
    id_ = 0;
    prevId_ = -1;
    nextId_ = -1;
    savedId_ = -1;
}

ARM void DqvTaskSwitcher::update()
{
    if (current_ != 0) {
        current_->update();
    }
    if (savedId_ != -1) {
        if (id_ == -1) {
            prevId_ = id_;
            id_ = nextId_;
            nextId_ = -1;
            current_ = tasks_[id_];
            current_->start();
        }
    } else if (nextId_ != -1) {
        if (current_ != 0) {
            current_->end();
        }
        prevId_ = id_;
        id_ = nextId_;
        nextId_ = -1;
        current_ = tasks_[id_];
        current_->start();
    }
}

ARM void DqvTaskSwitcher::set(int id, DqvTask* task)
{
    tasks_[id] = task;
}

ARM void DqvTaskSwitcher::setNext(int id)
{
    nextId_ = id;
}

ARM int DqvTaskSwitcher::getId()
{
    return id_;
}

ARM bool DqvTaskSwitcher::isId(int id)
{
    return id_ == id;
}

ARM int DqvTaskSwitcher::getPrevId()
{
    return prevId_;
}

ARM void DqvTaskSwitcher::suspend(int id)
{
    savedId_ = id_;
    id_ = -1;
    setNext(id);
}

ARM void DqvTaskSwitcher::resume()
{
    id_ = savedId_;
    savedId_ = -1;
    current_ = tasks_[id_];
}
