/* compiler: 1.2/sp2p3 -O4,p -lang c99 -inline on,noauto */
#include "nds_regs.h"
/* func_0206308c from https://github.com/GoldieLeGenie/DQIV-DECOMP libs/NitroSDK/src/fx/fx_vec.c (license: none), reused by
 * tools/donor_match.py */
typedef unsigned long long u64;
typedef unsigned int u32;
typedef unsigned short u16;
typedef long long s64;
typedef int s32;
typedef volatile u32 vu32;
typedef volatile u16 vu16;
typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec;
extern s32 VEC_Mag(const Vec *v);

/* Library vector function: returns the length of a vector using the hardware square root. */
s32 VEC_Mag(const Vec *v) {
    s64 t = (s64) v->x * v->x;
    t += (s64) v->y * v->y;
    t += (s64) v->z * v->z;
    t <<= 2;

    (*(vu16 *) REG_SQRTCNT)   = 1;
    (*(u64 *) REG_SQRT_PARAM) = t;

    while ((*(vu16 *) REG_SQRTCNT) & 0x8000) {
    }
    return ((s32) (*(vu32 *) REG_SQRT_RESULT) + 1) >> 1;
}
