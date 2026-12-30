/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* GX_SetBankForBgExtPltt from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/gx/gx_vramcnt.c (license: none),
 * reused by tools/donor_match.py */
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

/* Library function: assigns VRAM banks to the background extended palettes of the main screen. */
void GX_SetBankForBGExtPltt(s32 bgExtPltt) {
    gGxVramState.lcdc      = ~bgExtPltt & (gGxVramState.lcdc | gGxVramState.bgExtPltt);
    gGxVramState.bgExtPltt = bgExtPltt;

    switch (bgExtPltt) {
        case 0x10:
            (*(u32 *) ((REG_DISPCNT) | 0x0)) |= 0x40000000;
            (*(vu8 *) REG_VRAMCNT_E) = 0x84;
            break;
        case 0x40:
            (*(u32 *) ((REG_DISPCNT) | 0x0)) |= 0x40000000;
            (*(vu8 *) REG_VRAMCNT_G) = 0x8c;
            break;
        case 0x60:
            (*(vu8 *) REG_VRAMCNT_G) = 0x8c;
        case 0x20:
            (*(vu8 *) REG_VRAMCNT_F) = 0x84;
            (*(u32 *) ((REG_DISPCNT) | 0x0)) |= 0x40000000;
            break;
        case 0x00:
            (*(u32 *) ((REG_DISPCNT) | 0x0)) &= ~0x40000000;
            break;
        default:
            break;
    }
    GX_VRAMCNT_SetLCDC_(gGxVramState.lcdc);
}
