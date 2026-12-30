/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* func_02065544 from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/gx/g3x.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned int u32;
typedef int s32;
typedef volatile u32 vu32;

/* Library function: gets the result of the 3D engine box test. */
s32 G3X_GetBoxTestResult(s32 *in) {
    if ((*(vu32 *) REG_GXSTAT) & 1) {
        return -1;
    }
    *in = (*(vu32 *) REG_GXSTAT) & 2;
    return 0;
}
