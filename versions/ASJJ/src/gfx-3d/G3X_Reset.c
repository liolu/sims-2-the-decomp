/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* func_02065194 from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/gx/g3x.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned int u32;
typedef unsigned short u16;
typedef volatile u32 vu32;
typedef volatile u16 vu16;
extern void G3X_ResetMtxStack(void);

/* Waits for the 3D engine, resets the matrix stacks and the default polygon, texture and palette registers. */
void G3X_Reset(void) {
    while ((*(vu32 *) REG_GXSTAT) & 0x8000000) {
    }
    (*(vu32 *) REG_GXSTAT) |= 0x8000;
    (*(vu16 *) REG_DISP3DCNT) |= 0x2000;
    (*(vu16 *) REG_DISP3DCNT) |= 0x1000;
    G3X_ResetMtxStack();
    (*(vu32 *) REG_POLYGON_ATTR)   = 0x1f0080;
    (*(vu32 *) REG_TEXIMAGE_PARAM) = 0;
    (*(vu32 *) REG_PLTT_BASE)      = 0;
}
void G3X_ResetMtxStack(void);
