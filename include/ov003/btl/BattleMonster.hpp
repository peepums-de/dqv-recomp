#pragma once
#include <globaldefs.h>
#include "main/object/GameMonster.hpp"
#include "main/object/PaletteAnimationObject.hpp"
#include "main/data/DataObject.hpp"
#include "main/btl/MonsterData.hpp"
#include "ov000/btl/BattleMonsterArray.hpp"


namespace btl {
    struct BattleMonster {
        GameMonster monsterDraw_;               // 0x000 (DQV: DSSACharacter is 0xF10 long)
        int monsterGroup_;                      // 0xF18
        int monsterIndex_;                      // 0xF1C
        int screenPosition_;                    // 0xF20
        int screenWidth_;                       // 0xF24
        int actionindex_;                       // 0xF28
        int animindex_;                         // 0xF2C
        dss::Vector2<int> screen;               // 0xF30
        int animationFlag_;                     // 0xF38
        DataObject paletteData_;                // 0xF3C
        PaletteAnimationObject paletteAnim_;    // 0xF4C (DQV: 0xF70 long in all)
        int unk_dqv_f6c;                        // 0xF6C bit 0: set up, 1: BattleEffectUnit::setEffectPosition lifts the effect

        BattleMonster();
        void setup(int monsterGroup, int monsterIndex);
        void cleanup();
        bool isEnable() { return unk_dqv_f6c & 1; }
        dss::Fix32 getWidth();
        int getWidthInt();
        void setPosition(const dss::Fix32Vector3& pos);
        void draw();
        void startAnimation(int actionIndex, int animIndex);
        void setCameraAnimation(int index);
        void startAnimation(int animIndex);
        void startAnimationWithLoop(int animIndex, int flag);
        bool startGattai();
        void disappearGattaiSlime();
        bool isAppearKingSlime2();
        void setPaletteAnim(int animNo);
        void setTransOfEnd();
        bool isAnimationLastFrame();            // DQV: the animation is at its last frame
        void setFirstAnimationIndex(int flag);
        void startMonsterAnimation(int monsterIndex, int actionIndex);    // DQV: the animation of another monster (Mosyas)
        void loadPaletteAnim(int small);   // DQV: loads the palette animation data/pam/m%03ds.pam (small) or m%03dl.pam
        static int getAnimData(unsigned short monsterIndex, unsigned short actionIndex, unsigned short animIndex);   // DQV: the MonsterAnimData record, -1: none (DQIV: MonsterAnim::getAnimData)
        static int getAnimData(unsigned short monsterIndex, unsigned short actionIndex);    // DQV: any animation

        dss::Fix32Vector3 getNullPosition(int index, int type) { return monsterDraw_.getNullPosition(index, type); }
    };

    // DQV: in overlay 18 (0x02175F74-0x02176484); the monsters' places are BattleMonsterArray's
    struct BattleMonsterDraw2 {
        BattleMonster monsters_[12];            // 0x0000
        int unk_b940;                           // 0xB940
        int enable_;                            // 0xB944
        BattleMonsterArray array_;              // 0xB948

        BattleMonsterDraw2();
        ~BattleMonsterDraw2();
        static BattleMonsterDraw2* getSingleton();
        BattleMonster& getMonster(int index) { return monsters_[index]; }
        void setup();                           // DQV: the encounter's groups into array_ (BattleRoot::setupMonster)
        void cleanup();
        int setup(int monsterGroup, int monsterIndex, int flag);   // DQV: in overlay 18 (0x02176200), a third argument
        void cleanup(int ctrl);                 // DQV: overlay 18 (0x021762A8)
        void removeFromArray(int ctrl);    // DQV: overlay 18
        void changeArrayCtrl(int ctrl, int newCtrl);   // DQV: overlay 18
        void setArrayPosition(int ctrl, int flag);      // DQV: overlay 18
        void addToArray(int ctrl, int monsterGroup, int monsterIndex);   // DQV: a monster that joins: its place in array_
        void draw();
        bool isCallFriend(int monsterIndex);
        bool isAppearKingSlime2();
        void startAnimationWithLoop(int ctrl, int index, int loop);
    };
}

