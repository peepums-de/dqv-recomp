#pragma once
#include "globaldefs.h"
#include "main/data/DataObject.hpp"
#include "main/dss/DssUtils.hpp"
#include "main/dss/TextureObject.hpp"
#include "main/dss/Sprite2D.hpp"
#include "ov001/fld/WorldMap.hpp"

// DQV (ov005): the world map's ground and its symbols (towns, castles...).
// The ground is drawn as flat 16x16 tiles in an orthographic view
// (setFieldCamera), the tiles around position_ (drawBlock: from 4 tiles left
// of and above the view's corner to 20 right and 16 below); the symbols are
// sprites, culled to the DS screen (drawSymbol). position_ is the view's
// top-left corner in pixels (FieldSystem::setLookAtPos: the hero - (128, 96)).
namespace fld {
    struct FieldData {
        enum {
            SYMBOL_NUM_MAX = 128,
            SYMBOL_TEXTURE_NUM = 34,
            ANIM_PATTERN8 = 8,
            ANIM_PATTERN24 = 24,
            KAZAN_SMOKE_NUM = 3
        };

        int kazanFrame_[KAZAN_SMOKE_NUM];                                   // 0x0000 DQV: the volcano's smoke puffs (0-23)
        DataObject pattern8Data_;                                           // 0x000C pattern8 pack
        DataObject pattern24Data_;                                          // 0x001C pattern24 pack
        DataObject symbolData_;                                             // 0x002C symbol pack
        TextureObject* symbolTexture_[SYMBOL_TEXTURE_NUM];                  // 0x003C symbol textures (NULL: not loaded)
        Sprite2D m_symbol[SYMBOL_NUM_MAX];                                  // 0x00C4
        unsigned short symbolPalette_[SYMBOL_TEXTURE_NUM][16];              // 0x1CC4 symbol palettes
        DataObject dataObject_;                                             // 0x2104 map file
        DataObject blockTextureData_;                                       // 0x2114 block texture file
        TextureObject* pBlockTexture_;                                      // 0x2124
        TextureObject blockTexture_;                                        // 0x2128
        MenuSprite rulemoon_;                                               // 0x2198 DQV: symbol/rulemoon.tex (symbol 0x62, at night)
        MenuSprite kazan_;                                                  // 0x21E8 DQV: symbol/kazankm1.tex (symbol 0x68's smoke)
        MenuSprite ygn_;                                                    // 0x2238 DQV: symbol/ygn01.tex (symbol 0x3D)
        MenuSprite fune_;                                                   // 0x2288 DQV: symbol/fune.tex (symbol 0x67)
        MenuSprite tenkujo_;                                                // 0x22D8 DQV: chr/tenkujo.tex (the sky castle)
        CWorldMap m_cell_map;                                               // 0x2328
        CWorldSymbol m_world_symbol;                                        // 0x234C
        int pattern8TexBlock_;                                              // 0x2354 pattern8 texture block
        int pattern24TexBlock_;                                             // 0x2358 pattern24 texture block
        unsigned short blockPalette_[256];                                  // 0x235C block palette
        unsigned short blockPaletteOrg_[256];                               // 0x255C block palette (original colors)
        int pattern8Frame_;                                                 // 0x275C pattern8 frame
        int pattern24Frame_;                                                // 0x2760 pattern24 frame
        int pause_;                                                         // 0x2764
        dss::Fix32Vector3 position_;                                        // 0x2768 the view's top-left corner
        dss::Vector2<int> baseBlock_;                                       // 0x2774 the tile at position_
        dss::Vector2<dss::Fix32> ofsBlock_;                                 // 0x277C position_ within that tile
        int offset_;                                                        // 0x2784 widens the view on every side (FieldStage::setOffset)
        int frame_;                                                         // 0x2788
        int searchLeft_;                                                    // 0x278C search area left
        int searchTop_;                                                     // 0x2790 search area top
        int searchRight_;                                                   // 0x2794 search area right
        int searchBottom_;                                                  // 0x2798 search area bottom
        int kazanOfsX_;                                                     // 0x279C DQV: the smoke's place from the symbol
        int kazanOfsY_;                                                     // 0x27A0 DQV
        dss::Vector2<int> kanbanPos_[20];                                   // 0x27A4
        unsigned short kanbanId_[20];                                       // 0x2844
        int kanbanCount_;                                                   // 0x286C

        unsigned short getMapWidth() { return m_cell_map.m_size[2] * m_cell_map.m_size[0]; }
        unsigned short getMapHeight() { return m_cell_map.m_size[3] * m_cell_map.m_size[1]; }
        FieldData();
        ~FieldData();
        void setup(int map, int ch);
        void setupBlock(int map);
        void setupSymbol(int map);
        void unkfunc_dqv_0212e7ac();                                        // the textures to the VRAM again
        void cleanup(int map);
        void setPlayerCamera();
        void setFieldCamera();
        void drawBlock();
        void draw2DField(int x, int y, int u, int v, CNK_UV* uv);
        void drawRulemoon();
        void setRulemoon(dss::Fix32 x, dss::Fix32 y);
        void drawKazan(dss::Fix32 x, dss::Fix32 y);
        void drawYgn(dss::Fix32 x, dss::Fix32 y);
        void drawFune(dss::Fix32 x, dss::Fix32 y);
        void drawTenkujo();
        void drawSymbol();
        void nextAnimation8();
        void nextAnimation24();
        void draw();
        void setPosition(dss::Fix32Vector3& pos);
        bool isEnable(int bx, int by);
        int getAttr(int bx, int by);
        dss::Fix32Vector3 getSymbolPosition(int index);
        int unkfunc_dqv_0212f56c(dss::Fix32Vector3& pos, int marginX, int marginY);  // getSearchSymbolAttach with a wider area
        int unkfunc_dqv_0212f628(dss::Fix32Vector3& pos, int id);       // ... of one symbol kind
        bool unkfunc_dqv_0212f6d8(int uid, dss::Fix32Vector3& pos);     // that symbol is in the search area
        int getSearchSymbolAttach(dss::Fix32Vector3& pos, int* id);
        bool unkfunc_dqv_0212f828(int bx, int by);                      // a symbol of kind 0x21 stands on the tile
        void setPaletteRate(int map, dss::Fix32Vector3& rate);
        int getChangeNum();
        void wrapPosition(int* x, int* y);
        void setKanban();
        int searchKanban(int x, int y, dss::Vector2<dss::Fix32>* pos);
        void setDispSymbol(int id, int disp);
    };
}
