#pragma once
#include "globaldefs.h"
#include "main/dss/DssUtils.hpp"

// Dragon Quest V: not in DQIV. Main's base of the party that follows the
// leader (the town's TownPartyAction; the world map's party, ov005): the
// members' places are main's statics, not the object's (DQIV's
// TownPartyAction kept pointers into CommonPartyInfo). Its functions are
// main's 0x02035C24-0x02036410 (src/main/cmn/DqvPartyActionBase.cpp). Its
// virtuals are all inline, so its vtable is emitted where a derived class is
// built (TownPlayerManager's file keeps DQV's: 0x021517BC); the link keeps one
// copy of each inline (setMemberPosition: the .cpp's, Thumb).

namespace cmn {
    // DQV: one member's place (8 at 0x020D7954, 0x38 apart)
    struct DqvPartyMember {
        dss::Fix32Vector3 position_;            // 0x00
        dss::Fix32Vector3 nextPosition_;        // 0x0C  where it goes (isEqalNextPos)
        dss::Fix32 unk_18;                      // 0x18  the trail's length to the member ahead (0: at its place)
        dss::Fix32 unk_1c;                      // 0x1C  ... when the party stands
        short dirIdx_;                          // 0x20
        short nextDirIdx_;                      // 0x22
        short unk_24;                           // 0x24
        dss::Fix32 spaceFront_;                 // 0x28  its space ahead (unkfunc_dqv_020362a0's side 0)
        dss::Fix32 spaceBack_;                  // 0x2C  ... behind (1)
        dss::Fix32 spaceSide2_;                 // 0x30  ... at its sides (2, 3: FieldParty's carriage sides)
        dss::Fix32 spaceSide3_;                 // 0x34
    };

    struct DqvPartyActionBase {
        virtual int unkVirtual_00() = 0;         // DQV: the members shown
        virtual void unkVirtual_04() = 0;
        virtual void setMemberPosition(int index, dss::Fix32Vector3& pos) { s_member[index].position_ = pos; }
        virtual dss::Fix32Vector3& getMemberPosition(int index) { return s_member[index].position_; }
        virtual void setMemberDirIdx(int index, short dirIdx) { s_member[index].dirIdx_ = dirIdx; }
        virtual short getMemberDirIdx(int index) { return s_member[index].dirIdx_; }

        dss::Fix32Vector3 unk_04;               // 0x04
        dss::Fix32Vector3 unk_10;               // 0x10
        int unk_1c;                             // 0x1C
        int unk_20;                             // 0x20
        int unk_24;                             // 0x24  1: the trail's directions become frmDirIdx_ at the next step
        short frmDirIdx_;                       // 0x28  the formation's direction (TownPlayerManager::setFormation)
        short counter_;                         // 0x2A  (DQIV: TownPartyAction's)

        // the leader's trail, a ring of 180 steps the members follow
        // (DQIV: 128 in CommonPartyInfo, m_pos_array/m_dir_array)
        // DQV: the carriage's sides (DQIV: the world map's FieldParty members), main's
        // statics from 0x020D77B0 on (the file's .bss, its code reaches them from there)
        static short s_bashaLIdx;               // 0x020D77B0
        static short s_bashaRIdx;               // 0x020D77B2
        static short s_prevDirIdx;              // 0x020D77B4
        static int s_countRFix;                 // 0x020D77B8
        static int s_countLFix;                 // 0x020D77C4
        static int s_countPartyArray;           // 0x020D77CC
        static dss::Fix32Vector3 s_bashaLPos;   // 0x020D77D4
        static dss::Fix32Vector3 s_bashaRPos;   // 0x020D77E0
        static int s_historyCount;              // 0x020D77BC
        static int s_moveType;                  // 0x020D77C0  0 following, 2 moving to the leader, 3 a formation move, 4 a formation set (DQIV: TownPartyAction::moveType_)
        static dss::Fix32 s_stepLength;         // 0x020D77C8
        static int s_historyIndex;              // 0x020D77D0  the newest step
        static short s_historyDirIdx[180];      // 0x020D77EC
        static DqvPartyMember s_member[8];      // 0x020D7954
        static dss::Fix32 s_historyLength[180]; // 0x020D7B14
        static dss::Fix32Vector3 s_historyPos[180];  // 0x020D7DE4

        void unkfunc_dqv_02035c24();            // clears the trail and the members
        static void clearHistory();             // 0x02035CD0
        void unkfunc_dqv_02035d18(dss::Fix32Vector3& pos, short dirIdx);   // all at one place
        void unkfunc_dqv_02035df0(dss::Fix32Vector3& pos, short& dirIdx);  // the leader's step into the trail
        void unkfunc_dqv_02035f24();            // the members along the trail
        void unkfunc_dqv_0203605c();            // ... moving to the leader
        void unkfunc_dqv_02036308();
        void unkfunc_dqv_0203637c(dss::Fix32Vector3& pos, int frame);   // DQV: ov001's sliding block puzzle, as the player is pushed
        void unkfunc_dqv_020361d0(int index, dss::Fix32 a, dss::Fix32 b, dss::Fix32 c, dss::Fix32 d);
        dss::Fix32 unkfunc_dqv_020362a0(int index, int side);   // s_member[index]'s space at side (0 for another side)
        void updateMemberLength(int index);     // 0x02036224: unk_18/unk_1c from the spaces
    };
}
