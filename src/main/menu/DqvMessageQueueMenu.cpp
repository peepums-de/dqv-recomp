// Dragon Quest V: not in DQIV (main 0x02044330-0x020443C0).
#include "main/menu/DqvMessageQueueMenu.hpp"
#include "main/debug/DebugInfo.hpp"

extern "C" int func_0206ca24(int msgId, char* line0, char* line1, char* line2, char* line3,
                             char* line4, char* line5, char* line6, char* line7);   // NameSuffix.cpp

THUMB void DqvMessageQueueMenu::menuSetup()
{
    g_DebugInfo.clearMessageIDs();
}

THUMB void DqvMessageQueueMenu::menuExecute()
{
}

THUMB void DqvMessageQueueMenu::menuDraw()
{
}

THUMB void DqvMessageQueueMenu::menuUpdate()
{
    nextMessage();
}

THUMB void DqvMessageQueueMenu::nextMessage()
{
    if (msgId_ != 0) {
        return;
    }
    for (int i = 0; i < 8; i++) {
        if (queue_[i] != 0) {
            msgId_ = queue_[i];
            queue_[i] = 0;
            lineCount_ = func_0206ca24(msgId_, line_[0], line_[1], line_[2], line_[3], 0, 0, 0, 0);
            unk_448 = 0;
            unk_44c = 0;
            return;
        }
    }
    stat_ = MENUBASE_STAT_OK;
}
