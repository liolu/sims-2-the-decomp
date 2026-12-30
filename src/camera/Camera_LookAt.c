/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"

s32 FX_Sqrt(s32);
s32 FX_Atan2(s32, s32);

static inline s32 Mul(s32 a, s32 b) {
    return (s32) (((s64) a * b + 0x800) >> 12);
}

/* Points the camera at point p: computes pitch and yaw by arc tangent and keeps the point at +0x7C. */
void Camera_LookAt(CCamera *camera, s32 *p) {
    u8 frameBuf[0xc0];
    s32 v;
    s32 x;
    s32 y;
    s32 z;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 xx;
    s32 zz;
    s32 sum;
    s32 flatDist;
    s32 yaw;
    s32 ry;
    s32 rz;
    s32 pitch;
    s32 c;
    s32 b;

    v                          = p[0];
    *(s32 *) (frameBuf + 0x8)  = v;
    camera->target.x           = v;
    v                          = p[1];
    *(s32 *) (frameBuf + 0xc)  = v;
    camera->target.y           = v;
    v                          = p[2];
    *(s32 *) (frameBuf + 0x10) = v;
    camera->target.z           = v;
    z                          = p[2];
    *(s32 *) (frameBuf + 0x20) = z;
    y                          = p[1];
    *(s32 *) (frameBuf + 0x24) = y;
    x                          = p[0];
    *(s32 *) (frameBuf + 0x28) = x;
    dx                         = camera->posX - x;
    *(s32 *) (frameBuf + 0x9c) = dx;
    dy                         = camera->posY - y;
    *(s32 *) (frameBuf + 0xa0) = dy;
    dz                         = camera->posZ - z;
    xx                         = Mul(dx, dx);
    zz                         = Mul(dz, dz);
    sum                        = xx + zz;
    *(s32 *) (frameBuf + 0xa4) = dz;
    *(s32 *) (frameBuf + 0x94) = dz;
    *(s32 *) (frameBuf + 0x30) = dz;
    *(s32 *) (frameBuf + 0x1c) = zz;
    *(s32 *) (frameBuf + 0x34) = zz;
    *(s32 *) (frameBuf + 0x2c) = dx;
    *(s32 *) (frameBuf + 0x18) = sum;
    *(s32 *) (frameBuf + 0x38) = sum;
    flatDist                   = FX_Sqrt(sum);
    *(s32 *) (frameBuf + 0x14) = flatDist;
    *(s32 *) (frameBuf + 0x40) = flatDist;
    v                          = *(s32 *) (frameBuf + 0xa0);
    *(s32 *) (frameBuf + 0x3c) = v;
    pitch                      = -FX_Atan2(v, flatDist);
    c                          = 0;
    *(s32 *) (frameBuf + 0x0)  = pitch;
    *(s32 *) (frameBuf + 0x4c) = pitch;
    *(s32 *) (frameBuf + 0xa8) = pitch;
    ry                         = camera->rot.y;
    b                          = c;
    *(s32 *) (frameBuf + 0x50) = ry;
    *(s32 *) (frameBuf + 0xac) = ry;
    rz                         = camera->rot.z;
    *(s32 *) (frameBuf + 0x54) = rz;
    *(s32 *) (frameBuf + 0xb0) = rz;
    v                          = camera->rot.x;
    *(s32 *) (frameBuf + 0x64) = v;
    if (pitch == v) {
        v                          = camera->rot.y;
        *(s32 *) (frameBuf + 0x68) = v;
        if (ry == v) {
            b = 1;
        }
    }
    if (b != 0) {
        v                          = camera->rot.z;
        *(s32 *) (frameBuf + 0x6c) = v;
        if (*(s32 *) (frameBuf + 0xb0) == v) {
            c = 1;
        }
    }
    if (c == 0) {
        v                          = *(s32 *) (frameBuf + 0xa8);
        *(s32 *) (frameBuf + 0x70) = v;
        camera->rot.x              = v;
        v                          = *(s32 *) (frameBuf + 0xac);
        *(s32 *) (frameBuf + 0x74) = v;
        camera->rot.y              = v;
        v                          = *(s32 *) (frameBuf + 0xb0);
        *(s32 *) (frameBuf + 0x78) = v;
        camera->rot.z              = v;
        camera->dirty              = 1;
    }
    dz                         = *(s32 *) (frameBuf + 0x94);
    dx                         = *(s32 *) (frameBuf + 0x9c);
    *(s32 *) (frameBuf + 0x48) = dz;
    *(s32 *) (frameBuf + 0x44) = dx;
    yaw                        = FX_Atan2(dx, dz);
    *(s32 *) (frameBuf + 0x4)  = yaw;
    pitch                      = camera->rot.x;
    c                          = 0;
    *(s32 *) (frameBuf + 0x98) = pitch;
    *(s32 *) (frameBuf + 0x58) = pitch;
    *(s32 *) (frameBuf + 0xb4) = pitch;
    *(s32 *) (frameBuf + 0x5c) = yaw;
    *(s32 *) (frameBuf + 0xb8) = yaw;
    rz                         = camera->rot.z;
    b                          = c;
    *(s32 *) (frameBuf + 0x60) = rz;
    *(s32 *) (frameBuf + 0xbc) = rz;
    *(s32 *) (frameBuf + 0x7c) = pitch;
    if (*(s32 *) (frameBuf + 0xb4) == pitch) {
        v                          = camera->rot.y;
        *(s32 *) (frameBuf + 0x80) = v;
        if (yaw == v) {
            b = 1;
        }
    }
    if (b != 0) {
        v                          = camera->rot.z;
        *(s32 *) (frameBuf + 0x84) = v;
        if (*(s32 *) (frameBuf + 0xbc) == v) {
            c = 1;
        }
    }
    if (c != 0) {
        return;
    }
    v                          = *(s32 *) (frameBuf + 0xb4);
    *(s32 *) (frameBuf + 0x88) = v;
    camera->rot.x              = v;
    v                          = *(s32 *) (frameBuf + 0xb8);
    *(s32 *) (frameBuf + 0x8c) = v;
    camera->rot.y              = v;
    v                          = *(s32 *) (frameBuf + 0xbc);
    *(s32 *) (frameBuf + 0x90) = v;
    camera->rot.z              = v;
    camera->dirty              = 1;
}
