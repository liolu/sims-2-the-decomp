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
    s32 f1c;
    s32 f20;
    Fx32 a;
    Fx32 b;
    u16 h2c;
    u8 c2e;
    u8 c2f;
    u8 c30;
    u8 c31;
    u8 c32;
    u8 c33;
};

extern "C" void ControllerParams_Ctor(void *);
extern "C" void ControllerParams_SetType(void *, s32);

/* Constructor of the CWaypointController parameters: arrival radius 5.0 (+0x24), speed 0.3 (+0x28), character
 * animation (+0x2C), stuck detection enabled (+0x32). */
extern "C" Obj *CWaypointControllerParams_Ctor(Obj *params) {
    ControllerParams_Ctor(params);
    params->pos.x.v = 0;
    params->pos.y.v = 0;
    params->pos.z.v = 0;
    ControllerParams_SetType(params, 0x1b);
    params->pos = Vec3(Fx32(-0x1c000), Fx32(0), Fx32(0x8000));
    params->f1c = 0;
    params->a   = Fx32(0x5000);
    params->c2e = 0;
    params->h2c = 0x135;
    params->b   = Fx32(0x4cc);
    params->f20 = 0;
    params->c2f = 0;
    params->c30 = 0;
    params->c31 = 0;
    params->c32 = 1;
    params->c33 = 0;
    return params;
}
