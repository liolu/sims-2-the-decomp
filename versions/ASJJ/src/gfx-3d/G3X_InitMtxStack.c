/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* func_02065228 from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/gx/g3x.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned int u32;
typedef int s32;
typedef volatile u32 vu32;
extern void G3X_InitMtxStack(void);
extern s32 G3X_GetMtxStackLevelPV(s32 *level);
extern s32 G3X_GetMtxStackLevelPJ(s32 *level);

/* Resets the matrix stacks and loads identity into the matrices. */
void G3X_InitMtxStack(void) {
    s32 pvLevel, pjLevel;

    (*(vu32 *) REG_GXSTAT) |= 0x8000;
    while (G3X_GetMtxStackLevelPV(&pvLevel)) {
    }
    while (G3X_GetMtxStackLevelPJ(&pjLevel)) {
    }
    (*(vu32 *) REG_MTX_MODE)     = 3;
    (*(vu32 *) REG_MTX_IDENTITY) = 0;
    (*(vu32 *) REG_MTX_MODE)     = 0;
    if (pjLevel != 0) {
        (*(vu32 *) REG_MTX_POP) = pjLevel;
    }
    (*(vu32 *) REG_MTX_IDENTITY) = 0;
    (*(vu32 *) REG_MTX_MODE)     = 2;
    (*(vu32 *) REG_MTX_POP)      = pvLevel;
    (*(vu32 *) REG_MTX_IDENTITY) = 0;
}
s32 G3X_GetMtxStackLevelPV(s32 *level);
s32 G3X_GetMtxStackLevelPJ(s32 *level);
