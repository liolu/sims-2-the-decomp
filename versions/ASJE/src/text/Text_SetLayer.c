/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 priority : 2;
    u16 charBase : 3;
    u16 unk5 : 2;
    u16 colorMode : 1;
    u16 screenBase : 5;
    u16 ext : 1;
    u16 size : 2;
} BgCnt;

typedef struct {
    u32 scr0;
    u32 scr1;
    u32 chr;
    u32 xc;
    u32 x10;
    u8 pad[0x44 - 0x14];
} BgState;

extern s32 gScreen;
extern BgState gTextLayers[];

/* Chooses the layer to write text into from its BGxCNT register bgControl: map, tiles and number of colours. */
void Text_SetLayer(BgCnt bgControl) {
    u32 base                  = (gScreen << 21) + 0x6000000;
    u32 scr                   = base + (bgControl.screenBase << 11);
    gTextLayers[gScreen].scr0 = scr;
    gTextLayers[gScreen].scr1 = scr;
    gTextLayers[gScreen].chr  = base + (bgControl.charBase << 14);
    gTextLayers[gScreen].xc   = (bgControl.colorMode + 1) << 5;
    gTextLayers[gScreen].x10  = bgControl.colorMode;
}
