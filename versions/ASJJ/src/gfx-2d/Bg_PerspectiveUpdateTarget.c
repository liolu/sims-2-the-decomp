/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern s16 gSinTable[];

static inline s32 Idx(s32 v) {
    return (s32) (((u32) ((((s64) v * 0x28be60db9391LL) + 0x80000000000LL) >> 32) << 4) >> 16);
}
static inline s32 Mul(s32 a, s32 b) {
    return (s32) ((((s64) a * b) + 0x800) >> 12);
}

/* Recomputes the target point (+8, +0xC) of a perspective background from the eye, the distance (+0x14) and the
 * angles. */
void Bg_PerspectiveUpdateTarget(s32 *view) {
    volatile s32 f[22];
    s32 a1, s1, m1, a2, s2, a3, c2, m2, m3, x, c3, y, a4, z;
    a1      = view[8];
    s1      = gSinTable[(u32) ((Idx(a1) >> 4) * 2 + 1)];
    f[13]   = a1;
    f[1]    = s1;
    f[14]   = s1;
    m1      = Mul(view[5], s1);
    f[0]    = m1;
    f[9]    = m1;
    view[4] = m1;
    a2      = view[8];
    f[15]   = a2;
    s2      = gSinTable[(Idx(a2) >> 4) * 2];
    f[2]    = s2;
    f[10]   = s2;
    a3      = view[9];
    f[16]   = a3;
    c2      = gSinTable[(Idx(a3) >> 4) * 2];
    f[5]    = c2;
    f[17]   = c2;
    m2      = Mul(view[5], s2);
    m3      = Mul(m2, c2);
    f[4]    = m3;
    f[18]   = m3;
    x       = view[0] + m3;
    f[3]    = x;
    f[11]   = x;
    view[2] = x;
    a4      = view[9];
    f[19]   = a4;
    c3      = gSinTable[(u32) ((Idx(a4) >> 4) * 2 + 1)];
    f[8]    = c3;
    f[20]   = c3;
    y       = Mul(m2, c3);
    f[7]    = y;
    f[21]   = y;
    z       = view[1];
    z       = z + y;
    f[6]    = z;
    f[12]   = z;
    view[3] = z;
}
