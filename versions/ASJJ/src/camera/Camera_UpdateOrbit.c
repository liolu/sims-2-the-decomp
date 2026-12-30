/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

extern u16 *gPad;
extern s16 gSinTable[];
void Vec3_Length(void *, void *);
void Camera_LookAt(u8 *, void *);

static inline s32 Mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

static inline s32 Idx(s32 a) {
    return (u16) ((((s64) a * 0x28be60db9391LL) + 0x80000000000LL) >> 44);
}

/* State 3, in-game camera around the character: L and R rotate (+0x2B0), X and Y change the distance (+0x26C,
 * limited by +0x278 and +0x27C). */
void Camera_UpdateOrbit(CCamera *camera) {
    u8 frameBuf[0x130];
    s32 *followPos;
    s32 x;
    s32 y;
    s32 z;
    s32 sx;
    s32 sy;
    s32 sz;
    s32 ry;
    s32 v;
    s32 changed;
    s32 radius;
    s32 orbitYaw;
    s32 k;
    s32 a1;
    s32 a2;
    s32 c;
    s32 s;
    s32 offsetX;
    s32 offsetZ;
    s32 newX;
    s32 newY;
    s32 newZ;
    s32 zero;
    u16 pressedKeys;

    followPos = (s32 *) camera->followPos;
    if (followPos == 0) {
        return;
    }
    x                           = camera->posX;
    zero                        = 0;
    *(s32 *) (frameBuf + 0x8c)  = x;
    *(s32 *) (frameBuf + 0xf4)  = x;
    y                           = camera->posY;
    *(s32 *) (frameBuf + 0x90)  = y;
    *(s32 *) (frameBuf + 0xf8)  = y;
    z                           = camera->posZ;
    *(s32 *) (frameBuf + 0x94)  = z;
    *(s32 *) (frameBuf + 0xfc)  = z;
    sx                          = followPos[0];
    *(s32 *) (frameBuf + 0x98)  = sx;
    *(s32 *) (frameBuf + 0x100) = sx;
    sy                          = followPos[1];
    *(s32 *) (frameBuf + 0x9c)  = sy;
    *(s32 *) (frameBuf + 0x104) = sy;
    sz                          = followPos[2];
    *(s32 *) (frameBuf + 0x110) = sy;
    *(s32 *) (frameBuf + 0xa0)  = sz;
    *(s32 *) (frameBuf + 0x108) = sz;
    *(s32 *) (frameBuf + 0xa4)  = x;
    *(s32 *) (frameBuf + 0xa8)  = z;
    *(s32 *) (frameBuf + 0x4)   = zero;
    *(s32 *) (frameBuf + 0x30)  = zero;
    *(s32 *) (frameBuf + 0xac)  = sx;
    *(s32 *) (frameBuf + 0x10c) = sx;
    *(s32 *) (frameBuf + 0xb0)  = sy;
    *(s32 *) (frameBuf + 0xb4)  = sz;
    *(s32 *) (frameBuf + 0x114) = sz;
    *(s32 *) (frameBuf + 0x8)   = zero;
    *(s32 *) (frameBuf + 0x34)  = zero;
    *(s32 *) (frameBuf + 0x110) = 0;
    *(s32 *) (frameBuf + 0xb8)  = sz;
    *(s32 *) (frameBuf + 0xbc)  = zero;
    *(s32 *) (frameBuf + 0xc0)  = sx;
    *(s32 *) (frameBuf + 0x118) = x - sx;
    *(s32 *) (frameBuf + 0x11c) = *(s32 *) (frameBuf + 0x4) - *(s32 *) (frameBuf + 0x110);
    *(s32 *) (frameBuf + 0x120) = z - sz;
    Vec3_Length(frameBuf + 0x0, frameBuf + 0x118);
    pressedKeys = gPad[1];
    if (pressedKeys & 0x200) {
        v                          = camera->rotateStep;
        *(s32 *) (frameBuf + 0x38) = v;
        camera->orbitAngle         = camera->orbitAngle - v;
    } else if (pressedKeys & 0x100) {
        v                          = camera->rotateStep;
        *(s32 *) (frameBuf + 0x3c) = v;
        camera->orbitAngle         = camera->orbitAngle + v;
    }
    pressedKeys = gPad[1];
    if (pressedKeys & 0x400) {
        v                          = camera->zoomStep;
        *(s32 *) (frameBuf + 0x40) = v;
        camera->distance           = camera->distance - v;
    } else if (pressedKeys & 0x800) {
        v                          = camera->zoomStep;
        *(s32 *) (frameBuf + 0x44) = v;
        camera->distance           = camera->distance + v;
    }
    v                          = camera->distanceMin;
    *(s32 *) (frameBuf + 0xe8) = v;
    *(s32 *) (frameBuf + 0x48) = v;
    if (camera->distance < v) {
        *(s32 *) (frameBuf + 0x4c) = v;
        camera->distance           = v;
    }
    v                          = camera->distanceMax;
    *(s32 *) (frameBuf + 0xec) = v;
    *(s32 *) (frameBuf + 0x50) = v;
    if (camera->distance > v) {
        *(s32 *) (frameBuf + 0x54) = v;
        camera->distance           = v;
    }
    changed                    = 0;
    radius                     = camera->distance;
    *(s32 *) (frameBuf + 0xf0) = radius;
    *(s32 *) (frameBuf + 0x70) = radius;
    k                          = 0x47;
    *(s32 *) (frameBuf + 0x18) = k;
    *(s32 *) (frameBuf + 0x68) = k;
    orbitYaw                   = camera->orbitAngle;
    a1                         = Mul(orbitYaw, *(s32 *) (frameBuf + 0x18));
    *(s32 *) (frameBuf + 0x14) = a1;
    *(s32 *) (frameBuf + 0x6c) = a1;
    c                          = gSinTable[(u32) ((Idx(a1) >> 4) * 2 + 1)];
    *(s32 *) (frameBuf + 0x28) = k;
    *(s32 *) (frameBuf + 0x78) = k;
    offsetX                    = Mul(c, radius);
    newX                       = *(s32 *) (frameBuf + 0x100) + offsetX;
    a2                         = Mul(orbitYaw, *(s32 *) (frameBuf + 0x28));
    s                          = gSinTable[(Idx(a2) >> 4) * 2];
    *(s32 *) (frameBuf + 0x24) = a2;
    *(s32 *) (frameBuf + 0x7c) = a2;
    offsetZ                    = Mul(s, radius);
    *(s32 *) (frameBuf + 0x10) = offsetX;
    *(s32 *) (frameBuf + 0x74) = offsetX;
    newZ                       = *(s32 *) (frameBuf + 0x108) + offsetZ;
    ry                         = *(s32 *) (frameBuf + 0x104);
    *(s32 *) (frameBuf + 0x80) = radius;
    *(s32 *) (frameBuf + 0x88) = ry;
    *(s32 *) (frameBuf + 0xc)  = newX;
    *(s32 *) (frameBuf + 0x58) = newX;
    *(s32 *) (frameBuf + 0xf4) = newX;
    *(s32 *) (frameBuf + 0x20) = offsetZ;
    *(s32 *) (frameBuf + 0x84) = offsetZ;
    *(s32 *) (frameBuf + 0x1c) = newZ;
    *(s32 *) (frameBuf + 0x5c) = newZ;
    *(s32 *) (frameBuf + 0xfc) = newZ;
    newY                       = camera->orbitHeight + ry;
    *(s32 *) (frameBuf + 0x2c) = newY;
    *(s32 *) (frameBuf + 0x60) = newY;
    *(s32 *) (frameBuf + 0xf8) = newY;
    v                          = camera->posX;
    *(s32 *) (frameBuf + 0xc4) = v;
    if (newX != v) {
        goto T;
    }
    v                          = camera->posY;
    *(s32 *) (frameBuf + 0xc8) = v;
    if (newY != v) {
        goto T;
    }
    v                          = camera->posZ;
    *(s32 *) (frameBuf + 0xcc) = v;
    if (newZ == v) {
        goto N;
    }
T:
    changed = 1;
N:
    if (changed != 0) {
        v                          = *(s32 *) (frameBuf + 0xf4);
        *(s32 *) (frameBuf + 0xd0) = v;
        camera->posX               = v;
        v                          = *(s32 *) (frameBuf + 0xf8);
        *(s32 *) (frameBuf + 0xd4) = v;
        camera->posY               = v;
        v                          = *(s32 *) (frameBuf + 0xfc);
        *(s32 *) (frameBuf + 0xd8) = v;
        camera->posZ               = v;
        camera->dirty              = 1;
    }
    followPos                   = (s32 *) camera->followPos;
    v                           = followPos[0];
    *(s32 *) (frameBuf + 0xdc)  = v;
    *(s32 *) (frameBuf + 0x124) = v;
    y                           = followPos[1];
    *(s32 *) (frameBuf + 0xe0)  = y;
    *(s32 *) (frameBuf + 0x128) = y;
    v                           = followPos[2];
    *(s32 *) (frameBuf + 0xe4)  = v;
    *(s32 *) (frameBuf + 0x12c) = v;
    v                           = camera->lookHeight;
    *(s32 *) (frameBuf + 0x64)  = v;
    *(s32 *) (frameBuf + 0x128) = y + v;
    Camera_LookAt(((u8 *) camera), frameBuf + 0x124);
}
