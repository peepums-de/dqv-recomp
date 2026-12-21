#pragma once
#include "globaldefs.h"
#include "main/param/Param.hpp"
#include "GameInfo.hpp"

namespace cmn
{
    // DQV: the party's talk (src/main/cmn/PartyTalk.cpp). A line is picked from
    // the period's table (dq5ds_partytalk_younen/seinen/sounen/ending.dat), its
    // map's records found through the matching *_index.dat
    struct PartyTalkRecord {                    // a record of dq5ds_partytalk_*.dat
        int preMessage;                         // 0x00  only after this message (0: any)
        int message;                            // 0x04  the first message
        int unk_08;
        int arg1;                               // 0x0C  the conditions' arguments
        int arg2;                               // 0x10
        int flag;                               // 0x14  the flag kind uses (and a member for some kinds)
        int sound;                              // 0x18  digits: the speaker's sounds and the message counts
        unsigned short onFlag;                  // 0x1C  only while this event flag is set
        unsigned short offFlag;                 // 0x1E  only while this event flag is clear
        unsigned char unk_20[2];
        signed char zone;                       // 0x22  only in this time zone (0: any)
        signed char level;                      // 0x23  the priority (0 first)
        signed char cond1;                      // 0x24  conditions (unkfunc_dqv_02017568)
        signed char cond2;                      // 0x25
        signed char member;                     // 0x26  only with this member walking (unkfunc_dqv_02017940)
        signed char kind;                       // 0x27  9, 0x16: a yes/no; 10-17: the sound's condition; also the flag's set/remove
        signed char flags;                      // 0x28  bit 0: not used
    };
    struct PartyTalkIndexRecord {               // a record of dq5ds_partytalk_*_index.dat
        int floor;                              // 0x00  the map
        int start;                              // 0x04  its first record
        unsigned short count;                   // 0x08
    };

    struct PartyTalk {
        // DQV (0x5C; DQIV's had the first message and a count): a line of
        // the party's, read in ov019 TownMenu_PARTY_TALK
        struct PARTY_TALK_MESSAGE
        {
            int sound[10];                      // 0x00  the talk sound of each message
            int message[10];                    // 0x28
            signed char counts[3];              // 0x50  the messages before the yes/no, after a yes, after a no
            short record;                       // 0x54  the line's record
            short unk_56;                       // 0x56  set as macro 0x7E (a kept monster)
            signed char count;                  // 0x58  all the messages
            signed char yesno;                  // 0x59  1: a yes/no, 2: the window shakes

            void clear()
            {
                for (int i = 0; i < 10; i++) {
                    sound[i] = 0x30;
                }
                for (int i = 0; i < 10; i++) {
                    message[i] = 0;
                }
                for (int i = 0; i < 3; i++) {
                    counts[i] = 0;
                }
                record = 0;
                unk_56 = 0;
                count = 0;
                yesno = 0;
            }
        };
        PARTY_TALK_MESSAGE partyTalkMessage_[50];       // 0x0000  the lines found
        int saveMessage_[20];                           // 0x11F8  the lines said already
        unsigned int size_;                             // 0x1248  records in the period's index table
        int preMessage_;                                // 0x124C  the last message shown
        signed char mesCount_;                          // 0x1250  lines found
        signed char partyTalkNo_;                       // 0x1251  the line picked
        signed char saveMessageCount_;                  // 0x1252
        signed char unk_1253;                           // 0x1253  lines saved since the last message
        signed char unk_1254[4];                        // 0x1254  monsters met (unkfunc_dqv_02016f64)
        int unk_1258;                                   // 0x1258  1: a map was left (setExitNo)
        int lastExit_;                                  // 0x125C
        int unk_1260;                                   // 0x1260  the furniture's map uid
        short floor_;                                   // 0x1264  the map (on the world map: by its field type)
        short prevItem_;                                // 0x1266
        short unk_1268;                                 // 0x1268  the item used from the town menu
        signed char unk_126a;                           // 0x126A  unk_1254's count
        int period_;                                    // 0x126C  data_020d4718's (1 child ... 5 ending)
        int saveMessageFlag_;                           // 0x1270
        int findPriorityMessage_;                       // 0x1274
        signed char carriageOutCount_;                  // 0x1278

        static cmn::PartyTalk s_partyTalk; //data_020a1644
        static cmn::PartyTalk* getSingleton();
        void unkfunc_dqv_02016ad8();            // DQV: after a save is loaded (all cleared)
        void setPartyTalkMessage();
        void resetPartyTalk();
        void unkfunc_dqv_02016ea8();            // DQV: the party may talk again (every 0xF0 frames walked)
        void setPreMessageNo(int mesNo);
        void setExitNo(int exitNo);
        void setPreItem(int itemId);
        void unkfunc_dqv_02016f4c(int item);    // DQV: keeps the item used from the town menu
        void unkfunc_dqv_02016f58(int uid);     // DQV: after setPreItem (the furniture's map uid)
        void unkfunc_dqv_02016f64(int monster); // DQV: a monster met (up to 4)
        void unkfunc_dqv_02016f84();            // DQV: finds the lines (or a kept monster's)
        PartyTalkRecord* unkfunc_dqv_020173d0(int index);           // the period's record
        PartyTalkIndexRecord* unkfunc_dqv_0201749c(int index);      // the period's index record
        int unkfunc_dqv_02017568(int kind, int arg);                // a record's condition
        int unkfunc_dqv_02017940(int member);                       // a record's member as a character
        int unkfunc_dqv_020179fc(int item);                         // the party or the bag has the item
        void unkfunc_dqv_02017a5c(int message, int index);          // adds a line
        void unkfunc_dqv_02017e2c(PartyTalkRecord* record, int count);  // the line's messages and sounds
        void unkfunc_dqv_020180ac(int kind, int flag);              // sets or removes a flag
        void unkfunc_dqv_02018114();                                // saves the line picked
        void unkfunc_dqv_0201818c(int* start, int* end);            // the map's records
        void unkfunc_dqv_020181d8(int* first, int* second);         // members 0xD, 0xE carry a joke name
    };
}
