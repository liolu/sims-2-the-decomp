/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

typedef struct BgCnt {
    u16 prio : 2;
    u16 charBase : 3;
    u16 b5 : 1;
    u16 mosaic : 1;
    u16 color : 1;
    u16 scrBase : 5;
    u16 b13 : 1;
    u16 size : 2;
} BgCnt;

typedef struct Bg {
    BgCnt cnt;
    u8 pad[0x74 - 2];
} Bg;

typedef struct Scr {
    u8 pad[8];
    Bg bg[4];
} Scr;

extern s32 gScreen;
extern Scr gBgLayers[];

void MIi_CpuClear16(u16 v, void *dst, u32 size);
void Mem_DmaFill(s32 bg, s32 tile, void *dst, u32 size, s32 n);

/* Fills tile tile of layer layer with color fillColor, then the whole map of the layer with that tile. */
void Bg_FillLayerWithColor(s32 layer, s32 tile, s32 fillColor) {
    Bg *bg;
    u32 size;
    u8 *tileAddr;
    u16 v;
    volatile u16 fill;
    u32 mapSize;

    bg       = &gBgLayers[gScreen].bg[layer];
    size     = (bg->cnt.color + 1) * 32;
    tileAddr = (u8 *) (HW_BG_VRAM + gScreen * 0x200000) + bg->cnt.charBase * 0x4000 + size * tile;
    if (bg->cnt.color == 0) {
        v = fillColor & 0xf;
        v = (v << 12) + (v << 8) + (v << 4) + v;
    } else {
        v = fillColor & 0xff;
        v = v + (v << 8);
    }
    fill = v;
    MIi_CpuClear16(fill, tileAddr, size);
    if (bg->cnt.color == 0) {
        tile = (u16) (tile | ((fillColor >> 4) << 12));
    }
    switch (bg->cnt.size) {
        case 0:
            mapSize = 0x800;
            break;
        case 1:
        case 2:
            mapSize = 0x1000;
            break;
        case 3:
            mapSize = 0x2000;
            break;
        default:
            mapSize = 0;
            break;
    }
    Mem_DmaFill(3, tile, (u8 *) (HW_BG_VRAM + gScreen * 0x200000) + bg->cnt.scrBase * 0x800, mapSize, 0x10);
}
