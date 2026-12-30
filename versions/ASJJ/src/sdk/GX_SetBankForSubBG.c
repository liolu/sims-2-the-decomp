/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef int s32;
typedef volatile u8 vu8;
typedef struct {
    u16 lcdc;
    u16 bg;
    u16 obj;
    u16 arm7;
    u16 tex;
    u16 texPltt;
    u16 clearImage;
    u16 bgExtPltt;
    u16 objExtPltt;
    u16 subBg;
    u16 subObj;
    u16 subBgExtPltt;
    u16 subObjExtPltt;
} UnkGxVramState;
extern UnkGxVramState gGxVramState;
extern UnkGxVramState gGxVramState;
void GX_VRAMCNT_SetLCDC_(u32 lcdc);

/* Library function: assigns VRAM banks to the backgrounds of the sub screen. */
void GX_SetBankForSubBG(s32 subBg) {
    gGxVramState.lcdc  = ~subBg & (gGxVramState.lcdc | gGxVramState.subBg);
    gGxVramState.subBg = subBg;

    switch (subBg) {
        case 0x004:
            (*(vu8 *) REG_VRAMCNT_C) = 0x84;
            break;
        case 0x180:
            (*(vu8 *) REG_VRAMCNT_I) = 0x81;
        case 0x080:
            (*(vu8 *) REG_VRAMCNT_H) = 0x81;
            break;
        case 0x000:
        default:
            break;
    }
    GX_VRAMCNT_SetLCDC_(gGxVramState.lcdc);
}
