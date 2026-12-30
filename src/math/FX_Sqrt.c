/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* FX_Sqrt from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/fx/fx_division.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned long long u64;
typedef unsigned short u16;
typedef int s32;
typedef volatile u16 vu16;
extern s32 FX_Sqrt(s32 value);
extern s32 FX_GetSqrtResult(void);

/* Library function (fixed point): square root of value; returns 0 if it is not positive. */
s32 FX_Sqrt(s32 value) {
    if (value > 0) {
        (*(vu16 *) REG_SQRTCNT)   = 1;
        (*(u64 *) REG_SQRT_PARAM) = (u64) value << 32;
        return FX_GetSqrtResult();
    }
    return 0;
}
s32 FX_GetSqrtResult(void);
