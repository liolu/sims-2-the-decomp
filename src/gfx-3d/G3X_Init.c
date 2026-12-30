/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* func_02065088 from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/gx/g3x.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned int u32;
typedef unsigned short u16;
typedef volatile u32 vu32;
typedef volatile u16 vu16;
extern void G3X_ClearFifo(void);
extern void G3X_InitMtxStack(void);
extern void G3X_InitTable(void);

/* Initialises the 3D engine: FIFO, display control, matrix stacks, clear color and depth, fog and tables. */
void G3X_Init(void) {
    G3X_ClearFifo();
    (*(vu32 *) REG_END_VTXS) = 0;
    while ((*(vu32 *) REG_GXSTAT) & 0x8000000) {
    }
    (*(vu16 *) REG_DISP3DCNT) = 0;
    (*(vu32 *) REG_GXSTAT)    = 0;
    (*(vu32 *) REG_BG0HOFS)   = 0;
    (*(vu16 *) REG_DISP3DCNT) |= 0x2000;
    (*(vu16 *) REG_DISP3DCNT) |= 0x1000;
    (*(vu16 *) REG_DISP3DCNT) &= ~0x3002;
    (*(vu16 *) REG_DISP3DCNT) = ((*(vu16 *) REG_DISP3DCNT) & ~0x3000) | 0x10;
    (*(vu16 *) REG_DISP3DCNT) &= (u16) ~0x3004;
    (*(vu32 *) REG_GXSTAT) |= 0x8000;
    (*(vu32 *) REG_GXSTAT) = ((*(vu32 *) REG_GXSTAT) & ~0xc0000000) | 0x80000000;
    G3X_InitMtxStack();
    (*(vu32 *) REG_CLEAR_COLOR) = 0;
    (*(vu16 *) REG_CLEAR_DEPTH) = 0x7fff;
    (*(vu16 *) 0x04000356)      = 0;
    (*(vu32 *) REG_FOG_COLOR)   = 0;
    (*(vu16 *) REG_FOG_OFFSET)  = 0;
    (*(vu16 *) ((REG_DISPCNT) | 0x8)) &= ~3;
    G3X_InitTable();
    (*(vu32 *) REG_POLYGON_ATTR)   = 0x1f0080;
    (*(vu32 *) REG_TEXIMAGE_PARAM) = 0;
    (*(vu32 *) REG_PLTT_BASE)      = 0;
}
void G3X_ClearFifo(void);
void G3X_InitMtxStack(void);
void G3X_InitTable(void);
