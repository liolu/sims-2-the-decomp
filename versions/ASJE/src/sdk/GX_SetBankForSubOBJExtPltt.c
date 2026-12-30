/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* GX_SetBankForSubObjExtPltt from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/gx/gx_vramcnt.c (license:
 * none), reused by tools/donor_match.py */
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

/* Library function: assigns VRAM banks to the sprite extended palettes of the sub screen. */
void GX_SetBankForSubOBJExtPltt(s32 subObjExtPltt) {
    gGxVramState.lcdc          = ~subObjExtPltt & (gGxVramState.lcdc | gGxVramState.subObjExtPltt);
    gGxVramState.subObjExtPltt = subObjExtPltt;

    switch (subObjExtPltt) {
        case 0x100:
            (*(u32 *) ((REG_DISPCNT_SUB) | 0x0)) |= 0x80000000;
            (*(vu8 *) REG_VRAMCNT_I) = 0x83;
            break;
        case 0x000:
            (*(u32 *) ((REG_DISPCNT_SUB) | 0x0)) &= ~0x80000000;
            break;
    }
    GX_VRAMCNT_SetLCDC_(gGxVramState.lcdc);
}
