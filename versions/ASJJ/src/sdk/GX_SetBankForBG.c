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

/* Library function: assigns VRAM banks to the backgrounds of the main screen. */
void GX_SetBankForBG(s32 bg) {
    gGxVramState.lcdc = ~bg & (gGxVramState.lcdc | gGxVramState.bg);
    gGxVramState.bg   = bg;

    switch (bg) {
        case 0x08:
            (*(vu8 *) REG_VRAMCNT_D) = 0x81;
            break;
        case 0x0c:
            (*(vu8 *) REG_VRAMCNT_D) = 0x89;
        case 0x04:
            (*(vu8 *) REG_VRAMCNT_C) = 0x81;
            break;
        case 0x0e:
            (*(vu8 *) REG_VRAMCNT_D) = 0x91;
        case 0x06:
            (*(vu8 *) REG_VRAMCNT_C) = 0x89;
        case 0x02:
            (*(vu8 *) REG_VRAMCNT_B) = 0x81;
            break;
        case 0x0f:
            (*(vu8 *) REG_VRAMCNT_D) = 0x99;
        case 0x07:
            (*(vu8 *) REG_VRAMCNT_C) = 0x91;
        case 0x03:
            (*(vu8 *) REG_VRAMCNT_B) = 0x89;
        case 0x01:
            (*(vu8 *) REG_VRAMCNT_A) = 0x81;
            break;
        case 0x0b:
            (*(vu8 *) REG_VRAMCNT_A) = 0x81;
            (*(vu8 *) REG_VRAMCNT_B) = 0x89;
            (*(vu8 *) REG_VRAMCNT_D) = 0x91;
            break;
        case 0x0d:
            (*(vu8 *) REG_VRAMCNT_D) = 0x91;
        case 0x05:
            (*(vu8 *) REG_VRAMCNT_A) = 0x81;
            (*(vu8 *) REG_VRAMCNT_C) = 0x89;
            break;
        case 0x09:
            (*(vu8 *) REG_VRAMCNT_A) = 0x81;
            (*(vu8 *) REG_VRAMCNT_D) = 0x89;
            break;
        case 0x0a:
            (*(vu8 *) REG_VRAMCNT_B) = 0x81;
            (*(vu8 *) REG_VRAMCNT_D) = 0x89;
            break;
        case 0x70:
            (*(vu8 *) REG_VRAMCNT_G) = 0x99;
        case 0x30:
            (*(vu8 *) REG_VRAMCNT_F) = 0x91;
        case 0x10:
            (*(vu8 *) REG_VRAMCNT_E) = 0x81;
            break;
        case 0x50:
            (*(vu8 *) REG_VRAMCNT_G) = 0x91;
            (*(vu8 *) REG_VRAMCNT_E) = 0x81;
            break;
        case 0x60:
            (*(vu8 *) REG_VRAMCNT_G) = 0x89;
        case 0x20:
            (*(vu8 *) REG_VRAMCNT_F) = 0x81;
            break;
        case 0x40:
            (*(vu8 *) REG_VRAMCNT_G) = 0x81;
            break;
        default:
            break;
    }
    GX_VRAMCNT_SetLCDC_(gGxVramState.lcdc);
}
