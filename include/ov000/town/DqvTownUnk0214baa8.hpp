#pragma once
#include <globaldefs.h>
#include "main/data/DataObject.hpp"
#include "main/dss/PolygonObject.hpp"
#include "main/dss/Sprite2D.hpp"
#include "main/dss/TextureObject.hpp"
#include "main/object/DSSAObject.hpp"
#include "ov028/SugorokuCommand.hpp"
#include "ov028/SugorokuCommand_02186fb8.hpp"
#include "ov028/SugorokuCommand_02189bb0.hpp"

// Dragon Quest V: the sugoroku (T 'n' T board) in town (ov001 0x0214AD44-0x0214DA98,
// src/ov001/town/DqvTownUnk0214baa8.cpp): the board's pieces drawn in 3D, its die,
// its picture on the lower screen and the board's commands (ov028), run by the
// board itself.

// an arrow to a square ahead (arrow.tex, six frames)
struct DqvSugorokuArrow {
    int frame_;                                 // 0x000  counts up while drawn
    dss::Vector3<unsigned short> rot_;          // 0x004  (Position::setRotationIdx)
    int speed_;                                 // 0x00C  frames a picture shows
    PolygonObject polygon_;                     // 0x010
    DataObject data_;                           // 0x094
    TextureObject* texture_;                    // 0x0A4
    PolygonVertex vertex_;                      // 0x0A8
    BillboardTexCoord texCoord_[6];             // 0x0C0

    DqvSugorokuArrow();
    ~DqvSugorokuArrow();
    void load(const PolygonVertex& vertex);
    void draw(const dss::Fix32Vector3& pos);
    void cleanup();
    void setDirection(unsigned short dir);
};

// the die: twelve animations of dice.pack (the rolls, then the numbers)
struct DqvSugorokuDice {
    DataObject data_;                           // 0x000
    TextureObject* texture_;                    // 0x010
    DSSAScreenObject anim_[12];                 // 0x014
    int playing_;                               // 0x764
    int number_;                                // 0x768

    DqvSugorokuDice();
    ~DqvSugorokuDice();
    void load();
    void start(int number);
    void execute();
    void drawNumber(int number);
    void cleanup();
    int isIdle()
    {
        if (playing_ == 0) {
            return 1;
        }
        return 0;
    }
};

// the board's panels: one polygon with 70 pictures of sgpall.tex
struct DqvSugorokuPanels {
    PolygonObject polygon_;                     // 0x000
    DataObject data_;                           // 0x084
    TextureObject* texture_;                    // 0x094
    PolygonVertex vertex_;                      // 0x098
    BillboardTexCoord texCoord_[70];            // 0x0B0

    DqvSugorokuPanels();
    ~DqvSugorokuPanels();
    void load(const PolygonVertex& vertex);
    void drawPanel(int panel, const dss::Fix32Vector3& pos);
    void cleanup();
};

// a message of the board's picture (the lower screen)
struct DqvSugorokuMessage {
    int message_;                               // 0x00
    short line_;                                // 0x04
    short unk_06;                               // 0x06

    DqvSugorokuMessage() { unk_06 = 0; }
};

// DQV: not named yet (ov001 0x0214BAA8, a singleton): the sugoroku board
struct DqvTownUnk0214baa8 {
    unsigned int flags_;                        // 0x0000  1 the board, 2 its data loaded, 4 the die shown, 8/0x10 the arrows, 0x20 the picture
    unsigned short arrowDir_[2];                // 0x0004 (the board's arrows to the squares ahead)
    dss::Fix32Vector3 arrowPos_[2];             // 0x0008
    DqvSugorokuArrow arrow_[2];                 // 0x0020
    DqvSugorokuDice dice_;                      // 0x0320
    int die_;                                   // 0x0A8C (the number the board's die shows, 0 none)
    DqvSugorokuPanels panels_;                  // 0x0A90
    MenuSprite picture_;                        // 0x1400
    int unk_1450;                               // 0x1450 (the board, 0-14)
    int square_;                                // 0x1454 (the first SugorokuData record of the square's group)
    int command_;                               // 0x1458  the command running (-1 none)
    int nextCommand_;                           // 0x145C  the next (0 none)
    int unk_1460;                               // 0x1460 (1: the walk's timed board has started)
    int unk_1464;                               // 0x1464  1: a shop opened as window 0x21 (ov019 MaterielMenu_WINDOW_MANAGER)
    DqvSugorokuCommand* commands_[160];         // 0x1468  by the board script's command number
    DqvSugorokuMessage messages_[10];           // 0x16E8
    int unk_1738;                               // 0x1738
    int unk_173c;                               // 0x173C (1: the player turns round on the board)
    __cmd_dqv_02189c8c cmd_02189c8c_;   // 0x1740
    __cmd_dqv_02189bb0 cmd_02189bb0_;   // 0x1748
    __cmd_dqv_02189da8 cmd_02189da8_;   // 0x174C
    __cmd_dqv_02189f74 cmd_02189f74_;   // 0x1750
    __cmd_dqv_0218a08c cmd_0218a08c_;   // 0x1758
    __cmd_dqv_0218b044 cmd_0218b044_;   // 0x175C
    __cmd_dqv_0218a114 cmd_0218a114_;   // 0x176C
    __cmd_dqv_0218aa64 cmd_0218aa64_;   // 0x178C
    __cmd_dqv_0218a948 cmd_0218a948_;   // 0x1790
    __cmd_dqv_0218aa14 cmd_0218aa14_;   // 0x1794
    __cmd_dqv_0218aaa0 cmd_0218aaa0_;   // 0x1798
    __cmd_dqv_0218ae6c cmd_0218ae6c_;   // 0x179C
    __cmd_dqv_0218ae9c cmd_0218ae9c_;   // 0x17A0
    __cmd_dqv_0218aef4 cmd_0218aef4_;   // 0x17A4
    __cmd_dqv_0218af48 cmd_0218af48_;   // 0x17A8
    __cmd_dqv_0218af80 cmd_0218af80_;   // 0x17AC
    __cmd_dqv_0218afac cmd_0218afac_;   // 0x17B0
    __cmd_dqv_0218b458 cmd_0218b458_;   // 0x17B8
    __cmd_dqv_0218b1d0 cmd_0218b1d0_;   // 0x17BC
    __cmd_dqv_0218b104 cmd_0218b104_;   // 0x17C4
    __cmd_dqv_0218b16c cmd_0218b16c_;   // 0x17D0
    __cmd_dqv_0218b248 cmd_0218b248_;   // 0x17D4
    __cmd_dqv_02188d88 cmd_02188d88_;   // 0x17EC
    __cmd_dqv_02188d80 cmd_02188d80_;   // 0x17F0
    __cmd_dqv_0218a90c cmd_0218a90c_;   // 0x17F4
    __cmd_dqv_02186fe0 cmd_02186fe0_;   // 0x17FC
    __cmd_dqv_02186ff0 cmd_02186ff0_;   // 0x1800
    __cmd_dqv_02187000 cmd_02187000_;   // 0x1804
    __cmd_dqv_02187010 cmd_02187010_;   // 0x1808
    __cmd_dqv_02187020 cmd_02187020_;   // 0x180C
    __cmd_dqv_02187030 cmd_02187030_;   // 0x1810
    __cmd_dqv_02187040 cmd_02187040_;   // 0x1814
    __cmd_dqv_02187050 cmd_02187050_;   // 0x1818
    __cmd_dqv_02187064 cmd_02187064_;   // 0x181C
    __cmd_dqv_02187078 cmd_02187078_;   // 0x1820
    __cmd_dqv_02187098 cmd_02187098_;   // 0x1828
    __cmd_dqv_021870b8 cmd_021870b8_;   // 0x1830
    __cmd_dqv_021870d8 cmd_021870d8_;   // 0x1838
    __cmd_dqv_021870f8 cmd_021870f8_;   // 0x1840
    __cmd_dqv_02187118 cmd_02187118_;   // 0x1848
    __cmd_dqv_02187138 cmd_02187138_;   // 0x1850
    __cmd_dqv_02187158 cmd_02187158_;   // 0x1858
    __cmd_dqv_0218717c cmd_0218717c_;   // 0x1860
    __cmd_dqv_021871a0 cmd_021871a0_;   // 0x1868
    __cmd_dqv_021871b0 cmd_021871b0_;   // 0x186C
    __cmd_dqv_021871c0 cmd_021871c0_;   // 0x1870
    __cmd_dqv_021871d0 cmd_021871d0_;   // 0x1874
    __cmd_dqv_021871e0 cmd_021871e0_;   // 0x1878
    __cmd_dqv_021871f8 cmd_021871f8_;   // 0x187C
    __cmd_dqv_02187210 cmd_02187210_;   // 0x1880
    __cmd_dqv_02187228 cmd_02187228_;   // 0x1884
    __cmd_dqv_02187240 cmd_02187240_;   // 0x1888
    __cmd_dqv_02187258 cmd_02187258_;   // 0x188C
    __cmd_dqv_02187270 cmd_02187270_;   // 0x1890
    __cmd_dqv_02187288 cmd_02187288_;   // 0x1894
    __cmd_dqv_021872a0 cmd_021872a0_;   // 0x1898
    __cmd_dqv_021872b8 cmd_021872b8_;   // 0x189C
    __cmd_dqv_021872d0 cmd_021872d0_;   // 0x18A0
    __cmd_dqv_021872e8 cmd_021872e8_;   // 0x18A4
    __cmd_dqv_02187300 cmd_02187300_;   // 0x18A8
    __cmd_dqv_02187318 cmd_02187318_;   // 0x18AC
    __cmd_dqv_02187330 cmd_02187330_;   // 0x18B0
    __cmd_dqv_02187348 cmd_02187348_;   // 0x18B4
    __cmd_dqv_02187360 cmd_02187360_;   // 0x18B8
    __cmd_dqv_02187370 cmd_02187370_;   // 0x18BC
    __cmd_dqv_02187380 cmd_02187380_;   // 0x18C0
    __cmd_dqv_021873fc cmd_021873fc_;   // 0x18C8
    __cmd_dqv_02187498 cmd_02187498_;   // 0x18CC
    __cmd_dqv_02187850 cmd_02187850_;   // 0x18E0
    __cmd_dqv_021878a0 cmd_021878a0_;   // 0x18E4
    __cmd_dqv_021878ac cmd_021878ac_;   // 0x18E8
    __cmd_dqv_021878c4 cmd_021878c4_;   // 0x18EC
    __cmd_dqv_021878cc cmd_021878cc_;   // 0x18F0
    __cmd_dqv_021879a0 cmd_021879a0_;   // 0x1914
    __cmd_dqv_02187a74 cmd_02187a74_;   // 0x1938
    __cmd_dqv_02187b48 cmd_02187b48_;   // 0x195C
    __cmd_dqv_02187b50 cmd_02187b50_;   // 0x1964
    __cmd_dqv_02187b58 cmd_02187b58_;   // 0x196C
    __cmd_dqv_02187cb0 cmd_02187cb0_;   // 0x1994
    __cmd_dqv_02187e08 cmd_02187e08_;   // 0x19BC
    __cmd_dqv_02187f60 cmd_02187f60_;   // 0x19E4
    __cmd_dqv_02187ff0 cmd_02187ff0_;   // 0x19F0
    __cmd_dqv_02188080 cmd_02188080_;   // 0x19FC
    __cmd_dqv_02188110 cmd_02188110_;   // 0x1A08
    __cmd_dqv_021881a0 cmd_021881a0_;   // 0x1A14
    __cmd_dqv_021881a8 cmd_021881a8_;   // 0x1A18
    __cmd_dqv_02188254 cmd_02188254_;   // 0x1A28
    __cmd_dqv_021882c4 cmd_021882c4_;   // 0x1A38
    __cmd_dqv_021882e4 cmd_021882e4_;   // 0x1A3C
    __cmd_dqv_0218b464 cmd_0218b464_;   // 0x1A40
    __cmd_dqv_02188d8c cmd_02188d8c_;   // 0x1A48
    __cmd_dqv_02188da0 cmd_02188da0_;   // 0x1A4C
    __cmd_dqv_02188db4 cmd_02188db4_;   // 0x1A50
    __cmd_dqv_02188dc8 cmd_02188dc8_;   // 0x1A54
    __cmd_dqv_02188ddc cmd_02188ddc_;   // 0x1A58
    __cmd_dqv_02188df0 cmd_02188df0_;   // 0x1A5C
    __cmd_dqv_02188e04 cmd_02188e04_;   // 0x1A60
    __cmd_dqv_02188e18 cmd_02188e18_;   // 0x1A64
    __cmd_dqv_02188e2c cmd_02188e2c_;   // 0x1A68
    __cmd_dqv_02188e40 cmd_02188e40_;   // 0x1A6C
    __cmd_dqv_02188e54 cmd_02188e54_;   // 0x1A70
    __cmd_dqv_02188e68 cmd_02188e68_;   // 0x1A74
    __cmd_dqv_02188e7c cmd_02188e7c_;   // 0x1A78
    __cmd_dqv_02188e90 cmd_02188e90_;   // 0x1A7C
    __cmd_dqv_02188ea4 cmd_02188ea4_;   // 0x1A80
    __cmd_dqv_02188eb0 cmd_02188eb0_;   // 0x1A84
    __cmd_dqv_02188ee0 cmd_02188ee0_;   // 0x1A90
    __cmd_dqv_02188f10 cmd_02188f10_;   // 0x1A9C
    __cmd_dqv_02188f70 cmd_02188f70_;   // 0x1AA8
    __cmd_dqv_02188f80 cmd_02188f80_;   // 0x1AAC
    __cmd_dqv_02188f90 cmd_02188f90_;   // 0x1AB0
    __cmd_dqv_02188fa8 cmd_02188fa8_;   // 0x1AB4
    __cmd_dqv_02188fc4 cmd_02188fc4_;   // 0x1AB8
    __cmd_dqv_021892a8 cmd_021892a8_;   // 0x1ACC
    __cmd_dqv_0218946c cmd_0218946c_;   // 0x1AE0
    __cmd_dqv_02188f40 cmd_02188f40_;   // 0x1AE4
    __cmd_dqv_02189484 cmd_02189484_;   // 0x1AF0
    __cmd_dqv_02189490 cmd_02189490_;   // 0x1AF4
    __cmd_dqv_021894a8 cmd_021894a8_;   // 0x1AF8
    __cmd_dqv_021894c0 cmd_021894c0_;   // 0x1AFC
    __cmd_dqv_021894e0 cmd_021894e0_;   // 0x1B00
    __cmd_dqv_02189500 cmd_02189500_;   // 0x1B04
    __cmd_dqv_0218950c cmd_0218950c_;   // 0x1B08
    __cmd_dqv_0218951c cmd_0218951c_;   // 0x1B0C
    __cmd_dqv_0218952c cmd_0218952c_;   // 0x1B10
    __cmd_dqv_0218953c cmd_0218953c_;   // 0x1B14
    __cmd_dqv_0218954c cmd_0218954c_;   // 0x1B18
    __cmd_dqv_0218955c cmd_0218955c_;   // 0x1B1C

    DqvTownUnk0214baa8();
    bool isFlag100() { return flags_ & 0x100; }
    bool isBoard() { return flags_ & 1; }
    int isDieShown()
    {
        if (flags_ & 4) {
            return 1;
        }
        return 0;
    }
    void setDie(int number) { die_ = number; }
    void setArrowDir(int arrow, short dir) { arrowDir_[arrow] = dir; }
    int isDiceIdle();                 // 1 once the board is idle
    void rollDice(int number);      // rolls the board's die to the number
    void initialize();                // DqvTownPart02131344's
    void terminate();
    void execute();
    void draw();
    int unkfunc_dqv_0214c584();                 // 0 lets TownFallAction land
    int unkfunc_dqv_0214c5a4();                 // 1: TownFallAction counts data_020de37c's 0x20 down
    void setMessages();
    void setup();                               // the board's squares, panels and arrows
    int isBoardMap();
    void loadBoard();
    void setCommand(int id, DqvSugorokuCommand* command);
    void loadPicture(int type);                 // the lower screen's picture (0 the inn's, 1 the shop's)
    void unloadPicture();
    void unloadBoard();
    void showArrow(int arrow, int on);
    void showDie(int on);
    void drawTimer();
    void showTimer(int on);
    void setBoardNo();                          // unk_1450 by the map
    int getBoardMessage(int map);
    void getBoardExit(int* map, int* message);
    void registerCommands();
};
DqvTownUnk0214baa8* unkfunc_dqv_0214baa8();
