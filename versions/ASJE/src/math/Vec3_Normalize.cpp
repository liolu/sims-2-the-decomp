/* compiler: 1.2/sp2p3 */
#include "m2c.h"
#include "nds_regs.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    bool operator==(Fx32 b) const {
        return v == b.v;
    }
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    bool IsZero() const {
        return x == Fx32(0) && y == Fx32(0) && z == Fx32(0);
    }
};

/* Scales a Vec3 in place to length 1 with the hardware divider; a zero vector stays zero. */
extern "C" void Vec3_Normalize(Vec3 *vec) {
    s64 t;
    s32 root;
    s64 r;

    if (vec->IsZero()) {
        vec->x = vec->y = vec->z = Fx32(0);
        return;
    }
    t = (s64) vec->x.v * vec->x.v;
    t += (s64) vec->y.v * vec->y.v;
    t += (s64) vec->z.v * vec->z.v;
    *(volatile u16 *) REG_DIVCNT     = 2;
    *(volatile s64 *) REG_DIV_NUMER  = 0x0100000000000000LL;
    *(volatile s64 *) REG_DIV_DENOM  = t;
    *(volatile u16 *) REG_SQRTCNT    = 1;
    *(volatile u64 *) REG_SQRT_PARAM = (u64) (t << 2);
    while (*(volatile u16 *) REG_SQRTCNT & 0x8000) {
    }
    root = *(volatile s32 *) REG_SQRT_RESULT;
    while (*(volatile u16 *) REG_DIVCNT & 0x8000) {
    }
    r        = *(volatile s64 *) REG_DIV_RESULT;
    r        = r * root;
    vec->x.v = (s32) ((r * vec->x.v + 0x100000000000LL) >> 45);
    vec->y.v = (s32) ((r * vec->y.v + 0x100000000000LL) >> 45);
    vec->z.v = (s32) ((r * vec->z.v + 0x100000000000LL) >> 45);
}
