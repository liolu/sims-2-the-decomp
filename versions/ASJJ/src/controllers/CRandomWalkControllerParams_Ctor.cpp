/* compiler: 1.2/sp2p3 */
#include "m2c.h"

struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
    Fx32 &operator=(Fx32 b) {
        v = b.v;
        return *this;
    }
};

struct Vec3 {
    Fx32 x, y, z;
    Vec3() {}
    Vec3(const Fx32 &ax, const Fx32 &ay, const Fx32 &az) :
        x(ax),
        y(ay),
        z(az) {}
    Vec3 &operator=(const Vec3 &b) {
        x = b.x;
        y = b.y;
        z = b.z;
        return *this;
    }
};

struct Obj {
    u8 base[0x10];
    Vec3 pos;
    Fx32 a;
    Fx32 b;
    u8 c24;
    u8 c25;
    u8 c26;
};

extern "C" void ControllerParams_Ctor(void *);
extern "C" void ControllerParams_SetType(void *, s32);

/* Constructor of the CRandomWalkController parameters: stop distance 0 (+0x1C), speed 0.3 (+0x20), per-character
 * animations (+0x24) and pauses between trips (+0x25). */
extern "C" Obj *CRandomWalkControllerParams_Ctor(Obj *params) {
    ControllerParams_Ctor(params);
    params->pos.x.v = 0;
    params->pos.y.v = 0;
    params->pos.z.v = 0;
    ControllerParams_SetType(params, 10);
    params->pos = Vec3(Fx32(0x28000), Fx32(0), Fx32(0x28000));
    params->a   = Fx32(0);
    params->b   = Fx32(0x4cc);
    params->c26 = 0;
    params->c24 = 1;
    params->c25 = 1;
    return params;
}
