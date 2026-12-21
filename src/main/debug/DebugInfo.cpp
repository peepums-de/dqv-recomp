// Dragon Quest V: from DQIV-DECOMP's src/main/debug/DebugInfo.cpp, changed to DQV's:
// no walk counter switch (the walk count is on the position page, with the map number
// and exit), a log of 24 lines, a museum page, the companion counts, the frame count
// under the play time
#pragma ipa file
#include "main/debug/DebugInfo.hpp"
#include "main/dss/Display.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/WorldLocation.hpp"
#include "main/data/DataObject.hpp"
#include "main/dss/Camera.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/VramManager.hpp"
#include "main/global/DqvGlobal.hpp"
#include "main/global/GlobalDQ4.hpp"
#include "main/global/StageLink.hpp"
#include "main/status/GameStatus.hpp"
#include "main/status/StageStatus.hpp"
#include "ov000/town/TownPlayerManager.hpp"

#include "main/global/DqvSaveTargets.hpp"   // data_020f0ed8
#include "main/status/MemberStore.hpp"

static int s_frame;
DebugInfo g_DebugInfo;

THUMB DebugInfo::DebugInfo()
{
    clearLog();
}

THUMB void DebugInfo::initialize()
{
    lastX_ = 0xfe02;
    lastY_ = 0xfe02;
    lastZ_ = 0xfe02;
    lastDir_ = 0xfe02;
    clearMessageIDs();
}

THUMB void DebugInfo::draw()
{
    if (showArrayWarning_) {
        drawArrayWarnings(1, 2);
        return;
    }
    if (showLog_) {
        drawLog(1, 2);
        return;
    }
    if (showPosition_) {
        drawPosition(1, 20);
    }
    if (showMessageID_) {
        drawMessageIDs(25, 1);
    }
    if (showFlag_) {
        if (showFlag_) {
            drawFlags(0, 0);
        }
    } else {
        if (showWorldTime_) {
            drawWorldTime(1, 1);
        }
        if (showPlayTime_) {
            drawPlayTime(12, 1);
        }
        if (showHeap_) {
            drawHeap(1, 6);
        }
        if (showMuseum_) {
            drawMuseum(1, 12);
        }
        if (showFriends_) {
            drawFriends(8, 6);
        }
    }
}

THUMB void DebugInfo::drawArrayWarnings(int x, int y)
{
    int count = getArrayErrorCount();
    debugPrint(x + 8, y, "ARRAY WARNING!");
    for (int i = 0; i < 16; i++) {
        if (i < count) {
            ArrayErrorEntry* warning = getArrayError(i);
            debugConsolePrintf(x, y + i + 1, "ARRAY OVER %3d/%3d %08x", warning->index_, warning->size_, warning->caller_);
        } else {
            debugPrint(x, y + i + 1, "----");
        }
    }
    drawDebugWindow(x, y, 30, 17);
    s_frame++;
}

THUMB void DebugInfo::drawPosition(int x, int y)
{
    dss::Fix32Vector3 pos;
    short dir;
    g_cmnPartyInfo.getPartyInfo(&pos, &dir);
    if (g_GlobalDQ4.getPartId() == 4) {
        if (lastX_ != pos.vx.value) {
            lastX_ = pos.vx.value;
            dss::sprintf_s(xText_, 0x20, "X:%10f", pos.vx.getfloat());
        }
        if (lastY_ != pos.vy.value) {
            lastY_ = pos.vy.value;
            dss::sprintf_s(yText_, 0x20, "Y:%10f", pos.vy.getfloat());
        }
        if (lastZ_ != pos.vz.value) {
            lastZ_ = pos.vz.value;
            dss::sprintf_s(zText_, 0x20, "Z:%10f", pos.vz.getfloat());
        }
        if (lastDir_ != dir) {
            lastDir_ = dir;
            dss::sprintf_s(dirText_, 0x20, "D:%6d %04x", dir, (unsigned short)dir);
        }
    } else {
        if (lastX_ != pos.vx.value) {
            lastX_ = pos.vx.value;
            dss::sprintf_s(xText_, 0x20, "X:%-7.2f", pos.vx.getfloat());
        }
        if (lastY_ != pos.vy.value) {
            lastY_ = pos.vy.value;
            dss::sprintf_s(yText_, 0x20, "Y:%-7.2f", pos.vy.getfloat());
        }
        if (lastZ_ != pos.vz.value) {
            lastZ_ = pos.vz.value;
            dss::sprintf_s(zText_, 0x20, "Z:%-7.2f", pos.vz.getfloat());
        }
        if (lastDir_ != dir) {
            lastDir_ = dir;
            dss::sprintf_s(dirText_, 0x20, "D:%6d %04x", dir, (unsigned short)dir);
        }
    }
    debugPrint(x, y, xText_);
    debugPrint(x + 14, y, yText_);
    debugPrint(x, y + 1, zText_);
    debugPrint(x + 14, y + 1, dirText_);
    char* name = g_Stage.getMapName();
    if (name != NULL) {
        if (g_GlobalDQ4.getPartId() == 4) {
            debugConsolePrintf(x, y + 2, "%3d", data_0209d6cc.mapNoOf(name));
            debugPrint(x + 4, y + 2, name);
        }
        if (g_GlobalDQ4.getPartId() == 6) {
            debugConsolePrintf(x, y + 2, "---");
            debugPrint(x + 4, y + 2, name);
        }
    }
    debugConsolePrintf(x + 20, y + 2, "LK=%d", StageLink::getTownExitIndex());
    int walk = -1;
    if (g_GlobalDQ4.getPartId() == 4) {
        walk = TownPlayerManager::getSingleton()->walkCounter_ / 16;
    }
    if (g_GlobalDQ4.getPartId() == 6) {
        walk = unkfunc_dqv_ov005_02130e54()->walkCounter_ / 16;
    }
    debugConsolePrintf(x + 13, y + 2, "WK=%d", walk);
    drawDebugWindow(x, y, 29, 3);
}

THUMB void DebugInfo::clearMessageIDs()
{
    for (int i = 0; i < 16; i++) {
        messageID_[i] = -1;
    }
}

THUMB void DebugInfo::addMessageID(int messageID)
{
    for (int i = 0; i < 16; i++) {
        if (messageID_[i] == -1) {
            messageID_[i] = messageID;
            return;
        }
    }
}

THUMB void DebugInfo::drawMessageIDs(int x, int y)
{
    debugPrint(x, y, "MessID");
    for (int i = 0; i < 16; i++) {
        if (messageID_[i] != -1) {
            debugConsolePrintf(x, y + i + 1, "%6d", messageID_[i]);
        } else {
            debugPrint(x, y + i + 1, "------");
        }
    }
    drawDebugWindow(x, y, 6, 17);
}

THUMB void DebugInfo::drawMessageIDs2(int x, int y)
{
    debugPrint(x, y, "MessID");
    for (int i = 0; i < 6; i++) {
        if (messageID_[i] != -1) {
            debugConsolePrintf(x, y + i + 1, "%6d", messageID_[i]);
        } else {
            debugPrint(x, y + i + 1, "------");
        }
    }
    drawDebugWindow(x, y, 6, 7);
}

THUMB void DebugInfo::drawFlags(int x, int y)
{
    drawFlagTable(x, y, 'G', &data_020d432c, areaFlagIndex_, 5, &areaFlag_);
    drawFlagTable(x, y + 7, 'A', &data_020d42ac, localFlagIndex_, 5, &localFlag_);
    drawFlagTable(x, y + 14, 'L', &data_020d43ac, globalFlagIndex_, 5, &globalFlag_);
    drawDebugBox(0, 0, 24, 6);
    drawDebugBox(0, 7, 24, 6);
    drawDebugBox(0, 14, 24, 6);
}

THUMB void DebugInfo::drawFlagTable(int x, int y, char name, status::GameFlag* flag, int index, int lines, status::GameFlag* prev)
{
    static char line[] = "+--- - - - - - - - - - -";
    static char header[] = "-flg 0 1 2 3 4 5 6 7 8 9";
    int blink;
    if (getDisplayFrame() & 2) {
        blink = 1;
    } else {
        blink = 0;
    }
    header[0] = name;
    debugPrint(x, y, header);
    for (int i = 0; i < lines; i++) {
        int row = index + i * 10;
        line[1] = '0' + row / 100;
        int n = row % 100;
        line[2] = '0' + n / 10;
        n = n % 10;
        line[3] = '0' + n;
        char* p;
        int k;
        k = row;
        p = &line[5];
        for (int j = 0; j < 10; j++) {
            bool cur = flag->check(k);
            bool old = prev->check(k);
            *p = '0' + cur;
            if (cur != old && blink) {
                *p = ' ';
            }
            p += 2;
            k++;
        }
        debugPrint(x, y + 1 + i, line);
    }
}

THUMB void DebugInfo::drawWorldTime(int x, int y)
{
    const char* zone = "";
    switch (cmn::WorldLocation::getCurrentTimeZone()) {
    case TIME_ZONE_NONE:
        break;
    case TIME_ZONE_MORNING:
        zone = "MORNING";
        break;
    case TIME_ZONE_DAYTIME:
        zone = "DAYTIME";
        break;
    case TIME_ZONE_EVENING:
        zone = "EVENING";
        break;
    case TIME_ZONE_NIGHT:
        zone = "  NIGHT";
        break;
    }
    debugConsolePrintf(x, y, "WORLDTIME");
    debugConsolePrintf(x, y + 1, "%4d/%4d", data_020d4478.getWorldTime(), cmn::WorldLocation::unkfunc_dqv_020189c0());
    debugConsolePrintf(x + 2, y + 2, zone);
    drawDebugWindow(x, y, 9, 3);
}

THUMB void DebugInfo::drawPlayTime(int x, int y)
{
    unsigned int time = status::g_Game.getPlayTime();
    unsigned int frames = g_GlobalDQ4.frameCount_;
    debugConsolePrintf(x, y, "PLAY TIME");
    unsigned int hour = time % 216000;
    unsigned int minute = hour % 3600;
    debugConsolePrintf(x, y + 1, "%03d:%02d:%02d.%02d", time / 216000, hour / 3600, minute / 60, minute % 60 * 100 / 60);
    hour = frames % 216000;
    minute = hour % 3600;
    debugConsolePrintf(x, y + 2, "%03d:%02d:%02d.%02d", frames / 216000, hour / 3600, minute / 60, minute % 60 * 100 / 60);
    drawDebugWindow(x, y, 11, 3);
}

THUMB void DebugInfo::drawMuseum(int x, int y)
{
    char fe = '-';
    char fu = '-';
    char be = '-';
    switch (data_020f0ed8.unkfunc_dqv_02042928()) {
    case 2:
        be = '*';
        break;
    case 1:
        fu = '*';
        break;
    case 0:
        fe = '*';
        break;
    }
    debugConsolePrintf(x, y, "MUSEUM");
    debugConsolePrintf(x, y + 1, "Lv.%d %3d", data_020f0ed8.unkfunc_dqv_02042640(), data_020f2dd8.unk_4c);
    debugConsolePrintf(x, y + 2, "Pe %d", data_020f2dd8.pe_);
    debugConsolePrintf(x, y + 3, "Be %d %c", data_020f2dd8.be_, be);
    debugConsolePrintf(x, y + 4, "Fu %d %c", data_020f2dd8.fu_, fu);
    debugConsolePrintf(x, y + 5, "Fe %d %c", data_020f2dd8.fe_, fe);
    drawDebugWindow(x, y, 8, 6);
}

THUMB void DebugInfo::drawHeap(int x, int y)
{
    debugConsolePrintf(x, y, "HEAP");
    debugConsolePrintf(x, y + 1, "%3dK", getAppHeapFreeSize(&g_appHeap) >> 10);
    debugConsolePrintf(x, y + 2, "VRAM");
    debugConsolePrintf(x, y + 3, "%3dk", g_VramTransfer.unk_08 >> 10);
    drawDebugWindow(x, y, 5, 4);
}

THUMB void DebugInfo::drawFriends(int x, int y)
{
    debugConsolePrintf(x, y, "ALL FRIEND");
    debugConsolePrintf(x, y + 1, "count:%d", countMemberStoreInUse());
    debugConsolePrintf(x, y + 2, "WITHOUT EVENT");
    debugConsolePrintf(x, y + 3, "count:%d", countMemberStoreInUseExceptStory());
    drawDebugWindow(x, y, 13, 4);
}

THUMB void DebugInfo::setShowArrayWarning(int show)
{
    showArrayWarning_ = show;
}

THUMB void DebugInfo::clearLog()
{
    showLog_ = 0;
    unk_24 = 1;
    logCount_ = 0;
    for (int i = 0; i < 24; i++) {
        log_[i][0] = 0;
    }
}

THUMB void DebugInfo::drawLog(int x, int y)
{
    drawDebugWindow(x, y, 30, 16);
    int index = logCount_ - 16;
    if (index < 0) {
        index += 24;
    }
    for (int i = 0; i < 16; i++) {
        debugConsolePrintf(x, y + i, log_[index]);
        index++;
        if (index == 24) {
            index = 0;
        }
    }
}
