/* compiler: 1.2/sp2p3 -nointerworking */
#include "m2c.h"

typedef struct Ctx {
    u8 *p;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 y;
    s32 lim;
    u32 chunk;
    s32 stride;
    s32 f38;
    s32 f3c;
    s32 f40[2];
    s32 f48[2];
    s32 f50[2];
    u32 pitch;
    s32 f5c;
    s32 f60;
    s32 f64;
    s32 f68;
    s32 base;
} Ctx;

typedef struct Src {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    s32 f28;
} Src;

typedef struct G {
    u8 pad[0x40];
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4c;
    s32 f50;
    s32 f54;
    u8 pad2[0x28];
    s32 f80;
    s32 f84;
    s32 f88;
    s32 f8c;
} G;

extern G gBinkYuv;

void *memset(void *dst, s32 val, u32 n);

/* Prepares a Bink frame copy: pointers to the Y, Cr, Cb and alpha planes, line strides, zoom, grayscale mode and
 * color swap according to the flags. */
Ctx BinkYuv_InitBlit(s32 dest, u32 destX, u32 destY, u32 destPitch, u32 destHeight, Src *src, u32 srcX, s32 srcY, u32 width,
                     u32 height, u32 flags, void *buf) {
    Ctx blit;
    s32 f;
    u32 mode;
    u32 grayMode;
    s32 t;
    u32 n;

    f          = flags;
    blit.pitch = destPitch;
    blit.f5c   = src->f08;
    blit.f60   = src->f08;
    mode       = f & 0x70000000;
    blit.f64   = src->f14;
    blit.f68   = src->f20;
    blit.f24   = destPitch;
    blit.y     = srcY;
    if (mode == 0x60000000) {
        blit.y = blit.y / 2;
        height >>= 1;
        blit.f24 = destPitch << 1;
        blit.f5c = blit.f5c << 1;
        blit.f60 = blit.f60 << 1;
        blit.f64 = blit.f64 << 1;
        blit.f68 = blit.f68 << 1;
    }
    blit.lim  = blit.y + height;
    blit.base = dest;
    blit.p    = (u8 *) (dest + (destY * blit.pitch + destX * gBinkYuv.f80));
    if (mode == 0x20000000 || mode == 0x50000000) {
        blit.f24 <<= 1;
    }
    if ((f & 0x800) == 0) {
        blit.f04 = src->f04;
        blit.f10 = src->f28;
    } else {
        blit.f04 = src->f28;
        blit.f10 = src->f04;
        t        = blit.f5c;
        blit.f5c = blit.f60;
        blit.f60 = t;
    }
    blit.f04 = blit.f04 + srcX + blit.y * blit.f5c;
    blit.f10 = blit.f10 + srcX + blit.y * blit.f60;
    grayMode = f & 0x20000;
    if (grayMode != 0) {
        blit.f68 = 0;
        blit.f64 = 0;
    } else {
        if ((f & 0x10000) == 0) {
            blit.f08 = src->f10;
            blit.f0c = src->f1c;
        } else {
            blit.f08 = src->f1c;
            blit.f0c = src->f10;
            t        = blit.f64;
            blit.f64 = blit.f68;
            blit.f68 = t;
        }
        blit.f08 = blit.f08 + (srcX >> 1) + (blit.y / 2) * blit.f64;
        blit.f0c = blit.f0c + (srcX >> 1) + (blit.y / 2) * blit.f68;
    }
    blit.stride = blit.f24 - width * gBinkYuv.f8c;
    blit.f38    = blit.f5c - width;
    blit.f3c    = blit.f60 - width;
    if ((flags & 0xf) == 0xf) {
        u32 hp      = blit.pitch >> 1;
        blit.f14    = destHeight * blit.pitch + blit.base;
        blit.f18    = blit.f14 + (destHeight >> 1) * hp;
        blit.f50[0] = blit.f24 / 2;
        blit.f50[1] = 0;
        blit.f14 += (destY >> 1) * hp + (destX >> 1);
        blit.f18 += (destY >> 1) * hp + (destX >> 1);
        blit.f40[0] = -((width + 1) >> 1);
    } else {
        blit.f40[0] = -(((width + (srcX & 1)) >> 1) + ((srcX + width) & 1));
    }
    blit.f40[1] = blit.f64 + blit.f40[0];
    blit.f48[0] = blit.f40[0];
    blit.f48[1] = blit.f68 + blit.f40[0];
    if (mode == 0x40000000 || mode == 0x10000000) {
        blit.stride += blit.f24;
        blit.f50[0] += blit.pitch >> 1;
    }
    if (blit.y & 1) {
        t            = gBinkYuv.f40;
        gBinkYuv.f40 = gBinkYuv.f44;
        gBinkYuv.f44 = t;
        t            = gBinkYuv.f48;
        gBinkYuv.f48 = gBinkYuv.f4c;
        gBinkYuv.f4c = t;
        t            = gBinkYuv.f50;
        gBinkYuv.f50 = gBinkYuv.f54;
        gBinkYuv.f54 = t;
    }
    if (gBinkYuv.f88 != 0) {
        blit.chunk = 0x200 >> gBinkYuv.f84;
        if (grayMode != 0) {
            goto clear;
        }
    } else if (grayMode != 0) {
        blit.chunk = 0x100;
    clear:
        if (blit.chunk > width) {
            blit.chunk = width;
        }
        n = blit.chunk;
        if (n > 0x100) {
            n = 0x100;
        }
        memset(buf, 0x80, n);
    } else {
        blit.chunk = -1;
    }
    return blit;
}
