/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void Vec3_Length(s32 *, s32 *);
extern void Vec3_Normalize(s32 *);
extern void Render3D_SetOption(void *, s32, s32);
extern void *gRenderer;

/* Sets material light lightIndex from the distance between point light light and target target: clamped direction
 * and color faded into RGB555. */
void Light_ApplyPointLight(s32 *light, s32 lightIndex, s32 *target) {
    s32 frame[0x13c / 4];
    s32 z0;
    s32 y0;
    s32 x0;
    s32 d0;
    s32 d1;
    s32 d2;
    s32 lim;
    s32 lo;
    s32 hi;
    s32 x;
    s32 m;
    s32 r;
    s32 *p;
    s32 len;
    s32 len2;
    s32 innerRadius;
    s32 outerRadius;
    s64 c0;
    s64 c1;
    s64 c2;
    s32 r0;
    s32 r1;
    s32 r2;
    s32 d;
    s32 t;
    s32 s;
    u8 *q;
    s32 v;
    u16 rgbColor;

    z0               = light[2];
    frame[0xa0 / 4]  = z0;
    d2               = target[2] - z0;
    y0               = light[1];
    frame[0xa4 / 4]  = y0;
    d1               = target[1] - y0;
    x0               = light[0];
    frame[0xa8 / 4]  = x0;
    d0               = target[0] - x0;
    frame[0x120 / 4] = d0;
    frame[0x124 / 4] = d1;
    frame[0x128 / 4] = d2;
    Vec3_Length(&frame[1], &frame[0x120 / 4]);
    lim             = light[6];
    len             = frame[1];
    frame[0x30 / 4] = lim;
    if (len >= lim) {
        return;
    }
    Vec3_Normalize(&frame[0x120 / 4]);

    frame[0x64 / 4] = -0x1000;
    lo              = frame[0x64 / 4];
    x               = frame[0x120 / 4];
    frame[0x68 / 4] = 0xfff;
    frame[0xac / 4] = x;
    frame[0xb0 / 4] = lo;
    frame[0xf4 / 4] = lo;
    if (x < lo) {
        frame[0x60 / 4] = lo;
        p               = &frame[0x60 / 4];
    } else {
        frame[0x60 / 4] = x;
        p               = &frame[0x60 / 4];
    }
    hi              = frame[0x68 / 4];
    frame[0xb8 / 4] = hi;
    m               = *p;
    frame[0xb4 / 4] = m;
    frame[0xf8 / 4] = hi;
    if (m < hi) {
        frame[0x5c / 4] = m;
        p               = &frame[0x5c / 4];
    } else {
        frame[0x5c / 4] = hi;
        p               = &frame[0x5c / 4];
    }
    r                = *p;
    frame[0x8 / 4]   = r;
    frame[0x34 / 4]  = r;
    frame[0x120 / 4] = r;

    frame[0x74 / 4] = -0x1000;
    lo              = frame[0x74 / 4];
    x               = frame[0x124 / 4];
    frame[0x78 / 4] = 0xfff;
    frame[0xbc / 4] = x;
    frame[0xc0 / 4] = lo;
    frame[0xfc / 4] = lo;
    if (x < lo) {
        frame[0x70 / 4] = lo;
        p               = &frame[0x70 / 4];
    } else {
        frame[0x70 / 4] = x;
        p               = &frame[0x70 / 4];
    }
    hi               = frame[0x78 / 4];
    frame[0xc8 / 4]  = hi;
    m                = *p;
    frame[0xc4 / 4]  = m;
    frame[0x100 / 4] = hi;
    if (m < hi) {
        frame[0x6c / 4] = m;
        p               = &frame[0x6c / 4];
    } else {
        frame[0x6c / 4] = hi;
        p               = &frame[0x6c / 4];
    }
    r                = *p;
    frame[0xc / 4]   = r;
    frame[0x38 / 4]  = r;
    frame[0x124 / 4] = r;

    frame[0x84 / 4]  = -0x1000;
    lo               = frame[0x84 / 4];
    x                = frame[0x128 / 4];
    frame[0x88 / 4]  = 0xfff;
    frame[0xcc / 4]  = x;
    frame[0xd0 / 4]  = lo;
    frame[0x104 / 4] = lo;
    if (x < lo) {
        frame[0x80 / 4] = lo;
        p               = &frame[0x80 / 4];
    } else {
        frame[0x80 / 4] = x;
        p               = &frame[0x80 / 4];
    }
    hi               = frame[0x88 / 4];
    frame[0xd8 / 4]  = hi;
    m                = *p;
    frame[0xd4 / 4]  = m;
    frame[0x108 / 4] = hi;
    if (m < hi) {
        frame[0x7c / 4] = m;
        p               = &frame[0x7c / 4];
    } else {
        frame[0x7c / 4] = hi;
        p               = &frame[0x7c / 4];
    }
    r                = *p;
    frame[0x10 / 4]  = r;
    frame[0x3c / 4]  = r;
    frame[0x128 / 4] = r;

    c2               = light[5];
    c1               = light[4];
    c0               = light[3];
    innerRadius      = light[7];
    outerRadius      = light[6];
    len              = frame[1];
    frame[0x11c / 4] = innerRadius;
    frame[0x40 / 4]  = innerRadius;
    len2             = *(volatile s32 *) &frame[1];
    if (len < innerRadius) {
        r0              = light[3];
        frame[0x8c / 4] = r0;
        r1              = light[4];
        frame[0x90 / 4] = r1;
        r2              = light[5];
        frame[0x94 / 4] = r2;
    } else {
        d                = len2 - innerRadius;
        t                = (outerRadius - innerRadius) - d;
        frame[0xe0 / 4]  = innerRadius;
        frame[0xdc / 4]  = innerRadius;
        frame[0x14 / 4]  = d;
        frame[0xe4 / 4]  = d;
        c2               = (c2 * t + 0x800) >> 12;
        c1               = (c1 * t + 0x800) >> 12;
        s                = light[9];
        frame[0x118 / 4] = s;
        frame[0x10c / 4] = s;
        frame[0x110 / 4] = s;
        frame[0x114 / 4] = s;
        c0               = (c0 * t + 0x800) >> 12;
        r0               = ((s64) (s32) c0 * s + 0x800) >> 12;
        r1               = ((s64) (s32) c1 * s + 0x800) >> 12;
        r2               = ((s64) (s32) c2 * s + 0x800) >> 12;
        frame[0x12c / 4] = r0;
        frame[0x130 / 4] = r1;
        frame[0x134 / 4] = r2;
        frame[0x98 / 4]  = r1;
        frame[0x9c / 4]  = r2;
    }

    frame[0x18 / 4] = 0x1f000;
    lim             = frame[0x18 / 4];
    frame[0x44 / 4] = lim;
    if (r0 >= lim) {
        r0              = lim;
        frame[0x1c / 4] = lim;
        frame[0x48 / 4] = lim;
    }
    frame[0x20 / 4] = 0x1f000;
    lim             = frame[0x20 / 4];
    frame[0x4c / 4] = lim;
    if (r1 >= lim) {
        r1              = lim;
        frame[0x24 / 4] = lim;
        frame[0x50 / 4] = lim;
    }
    frame[0x28 / 4] = 0x1f000;
    lim             = frame[0x28 / 4];
    frame[0x54 / 4] = lim;
    if (r2 >= lim) {
        r2              = lim;
        frame[0x2c / 4] = lim;
        frame[0x58 / 4] = lim;
    }
    *(u16 *) frame = (r0 >> 12) | ((r1 >> 12) << 5) | ((r2 >> 12) << 10);
    Render3D_SetOption(gRenderer, lightIndex + 5, 1);
    rgbColor             = *(volatile u16 *) frame;
    q                    = (u8 *) gRenderer + lightIndex * 16;
    *(u16 *) (q + 0x1cc) = rgbColor;
    v                    = frame[0x120 / 4];
    frame[0xe8 / 4]      = v;
    *(s32 *) (q + 0x1c0) = v;
    v                    = frame[0x124 / 4];
    frame[0xec / 4]      = v;
    *(s32 *) (q + 0x1c4) = v;
    v                    = frame[0x128 / 4];
    frame[0xf0 / 4]      = v;
    *(s32 *) (q + 0x1c8) = v;
}
