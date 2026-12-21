// Dragon Quest V: not in DQIV (main 0x020443C0-0x02044BA0). The sets of
// DqvPartManager's parts the world map's and the town's triggers start: each
// switches its group's parts off (0x02044560, 0x02044AF8), then its own on.
#include "main/global/DqvGlobal.hpp"
#include "main/part/DqvPartManager.hpp"

THUMB void unkfunc_dqv_020443c0()
{
    unkfunc_dqv_02044560();
    DqvPartManager::getSingleton()->setExecEnable(2, 1);
}

THUMB void unkfunc_dqv_020443d4()
{
    unkfunc_dqv_02044560();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(2, 1);
    manager->setExecEnable(7, 1);
}

THUMB void unkfunc_dqv_020443f4()
{
    unkfunc_dqv_02044560();
    DqvPartManager::getSingleton()->setExecEnable(3, 1);
}

THUMB void unkfunc_dqv_02044408()
{
    unkfunc_dqv_02044560();
    DqvPartManager::getSingleton()->setExecEnable(5, 1);
}

THUMB void unkfunc_dqv_0204441c()
{
    unkfunc_dqv_02044560();
    DqvPartManager::getSingleton()->setExecEnable(4, 1);
}

THUMB void unkfunc_dqv_02044430()
{
    unkfunc_dqv_02044560();
    DqvPartManager::getSingleton();
}

THUMB void unkfunc_dqv_0204443c()
{
    unkfunc_dqv_02044560();
    DqvPartManager::getSingleton()->setExecEnable(9, 1);
}

THUMB void unkfunc_dqv_02044450()
{
    unkfunc_dqv_02044560();
    DqvPartManager::getSingleton()->setExecEnable(4, 1);
}

THUMB void unkfunc_dqv_02044464()
{
    unkfunc_dqv_02044560();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(6, 1);
    manager->setExecEnable(7, 1);
}

THUMB void unkfunc_dqv_02044484()
{
    unkfunc_dqv_02044560();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(6, 1);
    manager->setExecEnable(7, 1);
    manager->setExecEnable(9, 1);
}

THUMB void unkfunc_dqv_020444b0()
{
    unkfunc_dqv_02044560();
    DqvPartManager::getSingleton();
}

THUMB void unkfunc_dqv_020444bc()
{
    unkfunc_dqv_02044560();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(6, 1);
    manager->setExecEnable(7, 1);
}

THUMB void unkfunc_dqv_020444dc()
{
    unkfunc_dqv_02044560();
    DqvPartManager::getSingleton();
}

THUMB void unkfunc_dqv_020444e8()
{
    unkfunc_dqv_02044560();
    DqvPartManager::getSingleton();
}

THUMB void unkfunc_dqv_020444f4()
{
    unkfunc_dqv_02044560();
    DqvPartManager::getSingleton()->setExecEnable(5, 1);
}

THUMB void unkfunc_dqv_02044508()
{
    unkfunc_dqv_02044560();
    DqvPartManager::getSingleton();
}

THUMB void unkfunc_dqv_02044514()
{
    unkfunc_dqv_02044560();
    DqvPartManager::getSingleton();
}

THUMB void unkfunc_dqv_02044520()
{
    unkfunc_dqv_02044560();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(6, 1);
    manager->setExecEnable(7, 1);
    manager->setExecEnable(9, 1);
}

THUMB void unkfunc_dqv_0204454c()
{
    unkfunc_dqv_02044560();
    DqvPartManager::getSingleton()->setExecEnable(9, 1);
}

THUMB void unkfunc_dqv_02044560()
{
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(2, 0);
    manager->setExecEnable(3, 0);
    manager->setExecEnable(4, 0);
    manager->setExecEnable(5, 0);
    manager->setExecEnable(6, 0);
    manager->setExecEnable(7, 0);
    manager->setExecEnable(9, 0);
}

THUMB void unkfunc_dqv_020445b0()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(3, 1);
    manager->setExecEnable(17, 1);
}

THUMB void unkfunc_dqv_020445d0()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(3, 1);
    manager->setExecEnable(17, 1);
    manager->setExecEnable(14, 1);
}

THUMB void unkfunc_dqv_020445fc()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(3, 1);
    manager->setExecEnable(14, 1);
}

THUMB void unkfunc_dqv_0204461c()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(17, 1);
    manager->setExecEnable(14, 1);
}

THUMB void unkfunc_dqv_0204463c()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(4, 1);
    manager->setExecEnable(17, 1);
    manager->setExecEnable(11, 1);
    manager->setExecEnable(19, 1);
}

THUMB void unkfunc_dqv_02044670()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(17, 1);
    manager->setExecEnable(11, 1);
}

THUMB void unkfunc_dqv_02044690()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(17, 1);
    manager->setExecEnable(11, 1);
}

THUMB void unkfunc_dqv_020446b0()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(7, 1);
    manager->setExecEnable(17, 1);
}

THUMB void unkfunc_dqv_020446d0()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(5, 1);
    manager->setExecEnable(17, 1);
}

THUMB void unkfunc_dqv_020446f0()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(6, 1);
    manager->setExecEnable(17, 1);
}

THUMB void unkfunc_dqv_02044710()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(17, 1);
    manager->setExecEnable(21, 1);
}

THUMB void unkfunc_dqv_02044730()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(17, 1);
    manager->setExecEnable(8, 1);
    manager->setExecEnable(11, 1);
    manager->setExecEnable(12, 1);
    manager->setExecEnable(14, 1);
}

THUMB void unkfunc_dqv_02044770()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(17, 1);
    manager->setExecEnable(8, 1);
    manager->setExecEnable(10, 1);
    manager->setExecEnable(11, 1);
    manager->setExecEnable(14, 1);
}

THUMB void unkfunc_dqv_020447b0()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(17, 1);
    manager->setExecEnable(8, 1);
    manager->setExecEnable(10, 1);
    manager->setExecEnable(11, 1);
    manager->setExecEnable(13, 1);
    manager->setExecEnable(14, 1);
    manager->setExecEnable(16, 1);
}

THUMB void unkfunc_dqv_02044804()
{
    unkfunc_dqv_02044af8();
    DqvPartManager::getSingleton()->setExecEnable(17, 1);
}

THUMB void unkfunc_dqv_02044818()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(17, 1);
    manager->setExecEnable(16, 1);
}

THUMB void unkfunc_dqv_02044838()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(17, 1);
    manager->setExecEnable(8, 1);
    manager->setExecEnable(10, 1);
    manager->setExecEnable(11, 1);
    manager->setExecEnable(13, 1);
    manager->setExecEnable(16, 1);
}

THUMB void unkfunc_dqv_02044880()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(17, 1);
    manager->setExecEnable(16, 1);
}

THUMB void unkfunc_dqv_020448a0()
{
    unkfunc_dqv_02044af8();
    DqvPartManager::getSingleton()->setExecEnable(17, 1);
}

THUMB void unkfunc_dqv_020448b4()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(4, 1);
    manager->setExecEnable(17, 1);
    manager->setExecEnable(8, 1);
    manager->setExecEnable(10, 1);
    manager->setExecEnable(11, 1);
}

THUMB void unkfunc_dqv_020448f4()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(4, 1);
    manager->setExecEnable(17, 1);
    manager->setExecEnable(8, 1);
    manager->setExecEnable(10, 1);
    manager->setExecEnable(11, 1);
    manager->setExecEnable(16, 1);
}

THUMB void unkfunc_dqv_0204493c()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(17, 1);
    manager->setExecEnable(8, 1);
    manager->setExecEnable(10, 1);
    manager->setExecEnable(11, 1);
    manager->setExecEnable(13, 1);
    manager->setExecEnable(14, 1);
    manager->setExecEnable(16, 1);
    manager->setExecEnable(19, 1);
}

THUMB void unkfunc_dqv_02044998()
{
    unkfunc_dqv_02044af8();
    DqvPartManager::getSingleton()->setExecEnable(17, 1);
}

THUMB void unkfunc_dqv_020449ac()
{
    unkfunc_dqv_02044af8();
    DqvPartManager::getSingleton()->setExecEnable(17, 1);
}

THUMB void unkfunc_dqv_020449c0()
{
    unkfunc_dqv_02044af8();
    DqvPartManager::getSingleton()->setExecEnable(17, 1);
}

THUMB void unkfunc_dqv_020449d4()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(5, 1);
    manager->setExecEnable(17, 1);
}

THUMB void unkfunc_dqv_020449f4()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(6, 1);
    manager->setExecEnable(17, 1);
}

THUMB void unkfunc_dqv_02044a14()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(17, 1);
    manager->setExecEnable(8, 1);
}

THUMB void unkfunc_dqv_02044a34()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(17, 1);
    manager->setExecEnable(8, 1);
    manager->setExecEnable(10, 1);
    manager->setExecEnable(11, 1);
    manager->setExecEnable(12, 1);
    manager->setExecEnable(13, 1);
    manager->setExecEnable(14, 1);
    manager->setExecEnable(16, 1);
}

THUMB void unkfunc_dqv_02044a90()
{
    unkfunc_dqv_02044af8();
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(17, 1);
    manager->setExecEnable(8, 1);
    manager->setExecEnable(10, 1);
    manager->setExecEnable(11, 1);
    manager->setExecEnable(13, 1);
    manager->setExecEnable(14, 1);
    manager->setExecEnable(16, 1);
}

THUMB void unkfunc_dqv_02044ae4()
{
    unkfunc_dqv_02044af8();
    DqvPartManager::getSingleton()->setExecEnable(17, 1);
}

THUMB void unkfunc_dqv_02044af8()
{
    DqvPartManager* manager = DqvPartManager::getSingleton();
    manager->setExecEnable(3, 0);
    manager->setExecEnable(4, 0);
    manager->setExecEnable(5, 0);
    manager->setExecEnable(6, 0);
    manager->setExecEnable(7, 0);
    manager->setExecEnable(17, 0);
    manager->setExecEnable(8, 0);
    manager->setExecEnable(10, 0);
    manager->setExecEnable(11, 0);
    manager->setExecEnable(12, 0);
    manager->setExecEnable(13, 0);
    manager->setExecEnable(14, 0);
    manager->setExecEnable(16, 0);
    manager->setExecEnable(19, 0);
    manager->setExecEnable(20, 0);
    manager->setExecEnable(21, 0);
}
