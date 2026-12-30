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

/* Library function: assigns VRAM banks to the sprites of the main screen. */
void GX_SetBankForOBJ(s32 obj) {
    gGxVramState.lcdc = ~obj & (gGxVramState.lcdc | gGxVramState.obj);
    gGxVramState.obj  = obj;

    switch (obj) {
        case 0x03:
            (*(vu8 *) REG_VRAMCNT_B) = 0x8a;
        case 0x01:
            (*(vu8 *) REG_VRAMCNT_A) = 0x82;
        case 0x00:
            break;
        case 0x02:
            (*(vu8 *) REG_VRAMCNT_B) = 0x82;
            break;
        case 0x70:
            (*(vu8 *) REG_VRAMCNT_G) = 0x9a;
        case 0x30:
            (*(vu8 *) REG_VRAMCNT_F) = 0x92;
        case 0x10:
            (*(vu8 *) REG_VRAMCNT_E) = 0x82;
            break;
        case 0x50:
            (*(vu8 *) REG_VRAMCNT_G) = 0x92;
            (*(vu8 *) REG_VRAMCNT_E) = 0x82;
            break;
        case 0x60:
            (*(vu8 *) REG_VRAMCNT_G) = 0x8a;
        case 0x20:
            (*(vu8 *) REG_VRAMCNT_F) = 0x82;
            break;
        case 0x40:
            (*(vu8 *) REG_VRAMCNT_G) = 0x82;
            break;
        default:
            break;
    }
    GX_VRAMCNT_SetLCDC_(gGxVramState.lcdc);
}
