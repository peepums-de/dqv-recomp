#pragma once

// DQV: not named yet (data_020ef2f0.unk_40, 0x020EF330): who the menus and commands act on
struct DqvUnk020ef330 {
    short unk_00[8];                            // 0x00  [0]: a value scripts set (0x0202EFF8, 0x0202F0C0); the
                                                //       actions a script takes over (DqvUnk020ef2f0::setActions)
    short unk_10;                               // 0x10  the one talking, the member renamed (-1 the hero)
    short unk_12;                               // 0x12  the member taken back from the keeper, or gone to wait at the bar
    short unk_14;                               // 0x14  a value for macro 0xA (script command 0x0202C6C8)
    signed char unk_16;                         // 0x16  compared by a script command (0x0202BC18)
    signed char unk_17;                         // 0x17  the last prize drawn (DqvHukubikiMenu)
    signed char unk_18;                         // 0x18  the town item menu's bag cursor: entry
    signed char unk_19;                         // 0x19  and page
    signed char unk_1a;                         // 0x1A  the same from a shop or counter
    signed char unk_1b;                         // 0x1B
    signed char unk_1c;                         // 0x1C  which name members 16 and 17 get (0-9; script command 0x0202FFFC)
    signed char unk_1d;                         // 0x1D  a newcomer for a full party (from 16; 18 and up: one of his own)
};

// DQV: not named yet (DQIV kept these in g_Global and the window manager)
struct DqvUnk020ef2f0 {
    int unk_00[3];                              // 0x00  the talk sounds of unk_20's messages
    int unk_0c;                                 // 0x0C  the talker's voice (0x30: none) (DQIV: g_cmnPartyInfo.ctrlID_)
    int unk_10;                                 // 0x10  Luida's: 2 while members wait at the bar
    int unk_14;                                 // 0x14  Luida's: the menu to come back to (4, 5)
    int unk_18;                                 // 0x18  1: a night at the inn under way (DQIV: g_Global.bookingFlag_)
    int unk_1c;                                 // 0x1C  tag mode: what the counter left for (1-4)
    int unk_20[3];                              // 0x20  a member's words said instead (after Rura or an item, 0 none)
    int unk_2c;                                 // 0x2C  1 when unkfunc_dqv_0203f170 said yes
    int unk_30;                                 // 0x30  (DQIV: the window manager's extraImuruEnd_)
    int unk_34;                                 // 0x34  1: the member left took all their items along
    int unk_38;
    int unk_3c;                                 // 0x3C  1 after a member was renamed
    DqvUnk020ef330 unk_40;                      // 0x40

    ~DqvUnk020ef2f0();                          // 0x0203F1C0 (ARM, empty)
    void clear();                               // 0x0203F0AC (ARM)
    void setActions(short* actions, int count); // 0x0203F140 (ARM): unk_40.unk_00
    int unkfunc_dqv_0203f170(int action);       // 0x0203F170 (ARM): 1 if the action (Rura 0x81, an item) goes to a script
    void unkfunc_dqv_0203f1a0();                // 0x0203F1A0 (ARM): a world map trigger's check
};
extern DqvUnk020ef2f0 data_020ef2f0;
