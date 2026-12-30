/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec;

/* Returns in out the Fx32 length of a Vec3 using the hardware square root. */
void Vec3_Length(s32 *out, const Vec *vec) {
    s64 t = (s64) vec->x * vec->x;
    t += (s64) vec->y * vec->y;
    t += (s64) vec->z * vec->z;
    t <<= 2;

    *(volatile u16 *) REG_SQRTCNT = 1;
    *(u64 *) REG_SQRT_PARAM       = t;

    while (*(volatile u16 *) REG_SQRTCNT & 0x8000) {
    }
    *out = ((s32) * (volatile u32 *) REG_SQRT_RESULT + 1) >> 1;
}
