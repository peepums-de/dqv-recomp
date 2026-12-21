// Dragon Quest V: a scene's triggers and parts (main 0x020552C8-0x020555C4, ARM;
// DQV's own): DqvTriggerList starts the first trigger whose check is true
// once the running one has ended; DqvPartManager runs up to 64 DemoParts in
// execute and draw order and keeps the ticks each took.
#include "main/global/DemoPart.hpp"
#include "main/part/DqvPartManager.hpp"
#include "main/dss/DssCore.hpp"

ARM DqvTriggerList::DqvTriggerList()
{
    for (int i = 0; i < 64; i++) {
        trigger_[i] = NULL;
    }
}

ARM DqvTriggerList::~DqvTriggerList()
{
}

ARM void DqvTriggerList::clear()
{
    for (int i = 0; i < 64; i++) {
        trigger_[i] = NULL;
    }
}

ARM void DqvTriggerList::set(DqvTrigger* trigger, int index)
{
    trigger_[index] = trigger;
}

ARM void DqvTriggerList::execute()
{
    if (!trigger_[current_]->isEnd()) {
        return;
    }
    for (int i = 0; i < 64; i++) {
        if (trigger_[i] && trigger_[i]->check()) {
            trigger_[i]->start();
            current_ = i;
            return;
        }
    }
}

ARM DqvTrigger::DqvTrigger()
{
}

ARM DqvTrigger::~DqvTrigger()
{
}

ARM DqvPartManager::DqvPartManager()
{
}

ARM DqvPartManager::~DqvPartManager()
{
}

ARM DqvPartManager* DqvPartManager::getSingleton()
{
    static DqvPartManager s_instance;
    return &s_instance;
}

ARM void DqvPartManager::setPart(DemoPart* part, int execIndex, int drawIndex, int flag)
{
    execPart_[execIndex] = part;
    drawPart_[drawIndex] = part;
    flag_[execIndex] = flag;
}

ARM void DqvPartManager::setExecEnable(int execIndex, int flag)
{
    execEnable_[execIndex] = flag;
}

ARM void DqvPartManager::setDrawEnable(int drawIndex, int flag)
{
    drawEnable_[drawIndex] = flag;
}

ARM void DqvPartManager::clear()
{
    for (int i = 0; i < 64; i++) {
        execPart_[i] = NULL;
        drawPart_[i] = NULL;
        flag_[i] = 0;
        execEnable_[i] = 1;
        drawEnable_[i] = 1;
        execTick_[i] = 0;
        drawTick_[i] = 0;
    }
}

ARM void DqvPartManager::initialize()
{
    for (int i = 0; i < 64; i++) {
        if (execPart_[i]) {
            execPart_[i]->initialize();
        }
    }
}

ARM void DqvPartManager::terminate()
{
    for (int i = 63; i >= 0; i--) {
        if (execPart_[i]) {
            execPart_[i]->terminate();
        }
    }
}

ARM void DqvPartManager::execute()
{
    for (int i = 0; i < 64; i++) {
        if (execPart_[i] && (!flag_[i] || execEnable_[i])) {
            int start = getTick();
            execPart_[i]->execute();
            execTick_[i] = getTick() - start;
        }
    }
}

ARM void DqvPartManager::draw()
{
    for (int i = 0; i < 64; i++) {
        if (drawPart_[i] && (!flag_[i] || drawEnable_[i])) {
            int start = getTick();
            drawPart_[i]->draw();
            drawTick_[i] = getTick() - start;
        }
    }
}

ARM DemoPart::DemoPart()
{
}

ARM DemoPart::~DemoPart()
{
}
