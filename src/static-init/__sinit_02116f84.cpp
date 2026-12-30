/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* 20.12 fixed point */
struct Fx32 {
    s32 v;
    Fx32() {}
    Fx32(s32 x) :
        v(x) {}
};

struct Vec2 {
    s32 x, y;
};

struct Vec3 {
    s32 x, y, z;
};

struct Mtx44 {
    s32 m[4][4];
};

static inline void SetMtx(Mtx44 *p, Fx32 a00, Fx32 a01, Fx32 a02, Fx32 a03, Fx32 a10, Fx32 a11, Fx32 a12, Fx32 a13, Fx32 a20,
                          Fx32 a21, Fx32 a22, Fx32 a23, Fx32 a30, Fx32 a31, Fx32 a32, Fx32 a33) {
    p->m[0][0] = a00.v;
    p->m[0][1] = a01.v;
    p->m[0][2] = a02.v;
    p->m[0][3] = a03.v;
    p->m[1][0] = a10.v;
    p->m[1][1] = a11.v;
    p->m[1][2] = a12.v;
    p->m[1][3] = a13.v;
    p->m[2][0] = a20.v;
    p->m[2][1] = a21.v;
    p->m[2][2] = a22.v;
    p->m[2][3] = a23.v;
    p->m[3][0] = a30.v;
    p->m[3][1] = a31.v;
    p->m[3][2] = a32.v;
    p->m[3][3] = a33.v;
}

extern "C" {
extern s32 gAngleZero;
extern s32 gFxOne;
extern s32 gAngle360Deg;
extern s32 gAngle30Deg;
extern s32 gAngle90Deg;
extern s32 gAngle45Deg;
extern s32 gAngle180Deg;
extern s32 gFxHalf;
extern s32 gFxZero;
extern s32 gFxTenth;
extern s32 gFxPi;
extern s32 gAngle5Deg;
extern Vec2 gVec2Zero;
extern Vec3 gVec3ZeroA;
extern Vec3 gVec3Zero;
extern Vec3 gVec3One;
extern Mtx44 gMtxIdentity;

#pragma define_section INIT ".init" \
                            ".init"

/* Static initialiser: sets the global math constants: identity matrix, zero and one vectors, pi and common angles. */
__declspec(INIT) void __sinit_02116f84(void) {
    SetMtx(&gMtxIdentity, 0x1000, 0, 0, 0, 0, 0x1000, 0, 0, 0, 0, 0x1000, 0, 0, 0, 0, 0x1000);
    gFxPi        = 0x3243;
    gVec2Zero.x  = 0;
    gVec2Zero.y  = 0;
    gVec3ZeroA.x = 0;
    gVec3ZeroA.y = 0;
    gVec3ZeroA.z = 0;
    gVec3Zero.x  = 0;
    gVec3Zero.y  = 0;
    gVec3Zero.z  = 0;
    gVec3One.x   = 0x1000;
    gVec3One.y   = 0x1000;
    gVec3One.z   = 0x1000;
    gFxTenth     = 0x199;
    gFxZero      = 0;
    gFxHalf      = 0x800;
    gFxOne       = 0x1000;
    gAngleZero   = 0;
    gAngle180Deg = 0x3243;
    gAngle5Deg   = 0x165;
    gAngle30Deg  = 0x860;
    gAngle45Deg  = 0xC90;
    gAngle90Deg  = 0x1921;
    gAngle360Deg = 0x6486;
}
}
