// Dragon Quest V: from DQIV-DECOMP's src/main/global/Application.cpp, changed to DQV's
#include "main/global/Application.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/dss/Random.hpp"
#include "main/dss/SleepControl.hpp"

DssApplication g_Application;

ARM void DssApplication::unkfunc_02057f8c(int arg)
{
    initSystem(arg);
    clearVram();
    unkfunc_0207ecf4();
    unkfunc_0207e7e0();
    initSleep();
    dssrand::unkfunc_02080cec();
    vf00();
}

ARM void DssApplication::unkfunc_02057fc4()
{
    g_GlobalDQ4.run(vf10());
}
