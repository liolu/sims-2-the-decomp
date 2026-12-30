/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* GX_SetBankForTex from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/gx/gx_vramcnt.c (license: none), reused
 * by tools/donor_match.py */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef int s32;
typedef volatile u16 vu16;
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

/* Library function: assigns VRAM banks to textures. */
void GX_SetBankForTex(s32 tex) {
    gGxVramState.lcdc = ~tex & (gGxVramState.lcdc | gGxVramState.tex);
    gGxVramState.tex  = tex;

    if (tex == 0) {
        (*(vu16 *) REG_DISP3DCNT) &= (u16) ~(1 | 0x1000 | 0x2000);
    } else {
        (*(vu16 *) REG_DISP3DCNT) = (u16) (((*(vu16 *) REG_DISP3DCNT) & ~(0x1000 | 0x2000)) | 1);

        switch (tex) {
            case 0x05:
                (*(vu8 *) REG_VRAMCNT_A) = 0x83;
                (*(vu8 *) REG_VRAMCNT_C) = 0x8b;
                break;
            case 0x09:
                (*(vu8 *) REG_VRAMCNT_A) = 0x83;
                (*(vu8 *) REG_VRAMCNT_D) = 0x8b;
                break;
            case 0x0a:
                (*(vu8 *) REG_VRAMCNT_B) = 0x83;
                (*(vu8 *) REG_VRAMCNT_D) = 0x8b;
                break;
            case 0x0b:
                (*(vu8 *) REG_VRAMCNT_A) = 0x83;
                (*(vu8 *) REG_VRAMCNT_B) = 0x8b;
                (*(vu8 *) REG_VRAMCNT_D) = 0x93;
                break;
            case 0x0d:
                (*(vu8 *) REG_VRAMCNT_A) = 0x83;
                (*(vu8 *) REG_VRAMCNT_C) = 0x8b;
                (*(vu8 *) REG_VRAMCNT_D) = 0x93;
                break;
            case 0x08:
                (*(vu8 *) REG_VRAMCNT_D) = 0x83;
                break;
            case 0x0c:
                (*(vu8 *) REG_VRAMCNT_D) = 0x8b;
            case 0x04:
                (*(vu8 *) REG_VRAMCNT_C) = 0x83;
                break;
            case 0x0e:
                (*(vu8 *) REG_VRAMCNT_D) = 0x93;
            case 0x06:
                (*(vu8 *) REG_VRAMCNT_C) = 0x8b;
            case 0x02:
                (*(vu8 *) REG_VRAMCNT_B) = 0x83;
                break;
            case 0x0f:
                (*(vu8 *) REG_VRAMCNT_D) = 0x9b;
            case 0x07:
                (*(vu8 *) REG_VRAMCNT_C) = 0x93;
            case 0x03:
                (*(vu8 *) REG_VRAMCNT_B) = 0x8b;
            case 0x01:
                (*(vu8 *) REG_VRAMCNT_A) = 0x83;
                break;
            default:
                break;
        }
    }
    GX_VRAMCNT_SetLCDC_(gGxVramState.lcdc);
}
