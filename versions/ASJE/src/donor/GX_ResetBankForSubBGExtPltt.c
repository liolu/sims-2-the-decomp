/* compiler: 2.0/sp1p5 -O4,p -lang c99 -ipa file -inline on,noauto */
#include "nds_regs.h"
/* GX_ResetBankForSubBgExtPltt from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/gx/gx_vramcnt.c (license:
 * none), reused by tools/donor_match.py */
typedef unsigned int u32;
typedef unsigned short u16;
typedef int s32;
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
s32 resetBankForX_(u16 *bank);

/* Removes the VRAM bank of the background extended palettes of the sub screen: clears bit 0x40000000 of 0x04001000
 * and gives the bank back to the processor. */
s32 GX_ResetBankForSubBGExtPltt(void) {
    (*(u32 *) ((REG_DISPCNT_SUB) | 0x0)) &= ~0x40000000;
    return resetBankForX_(&gGxVramState.subBgExtPltt);
}
