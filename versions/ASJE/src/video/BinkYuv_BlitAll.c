/* compiler: 1.2/sp3 */
#include "m2c.h"

typedef struct Ctx {
    u8 *p;
    s32 f04;
    u8 *f08;
    u8 *f0c;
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

typedef struct G {
    u8 pad[0x40];
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4c;
    s32 f50;
    s32 f54;
    u8 pad2[0x14];
    s32 (*f6c)(Ctx *, u32, s32);
    u8 *(*f70)(Ctx *, u8 *, u8 *, u8 *);
    u8 pad3[0x14];
    s32 f88;
} G;

extern G gBinkYuv;

Ctx BinkYuv_InitBlit(s32 a1, u32 a2, u32 a3, u32 a4, u32 a5, void *src, u32 x, s32 y, u32 w, u32 h, u32 flags, void *buf);

/* Converts and copies every pixel of the requested rectangle from the YUV planes of the Bink frame, ignoring the
 * change mask. */
void BinkYuv_BlitAll(s32 dest, s32 destX, s32 destY, s32 destPitch, s32 destHeight, void *src, u32 x, u32 y, u32 w, u32 h,
                     u32 flags) {
    u8 buf1[512 + 16];
    u8 buf2[256 + 16];
    Ctx ctx;
    u8 *greyBuffer;
    u8 *rowBuffer;
    u32 remaining;
    u32 chunkWidth;
    s32 column;
    s32 parity;
    s32 tmp;
    u8 *outPos;

    if (gBinkYuv.f6c == NULL) {
        return;
    }
    if (w == 0) {
        return;
    }
    if (h == 0) {
        return;
    }
    rowBuffer  = (u8 *) (((u32) buf1 + 15) & ~15);
    greyBuffer = (u8 *) (((u32) buf2 + 15) & ~15);
    ctx        = BinkYuv_InitBlit(dest, destX, destY, destPitch, destHeight, src, x, y, w, h, flags, greyBuffer);
    for (; ctx.y < ctx.lim; ctx.y++) {
        ctx.f1c   = ctx.f14;
        ctx.f20   = ctx.f18;
        outPos    = NULL;
        remaining = w;
        column    = x;
        if (gBinkYuv.f88 != 0) {
            outPos = ctx.p;
            ctx.p  = rowBuffer;
        }
        do {
            if (flags & 0x20000) {
                ctx.f08 = greyBuffer;
                ctx.f0c = greyBuffer;
            }
            chunkWidth = remaining <= ctx.chunk ? remaining : ctx.chunk;
            chunkWidth -= gBinkYuv.f6c(&ctx, chunkWidth, column);
            remaining -= chunkWidth;
            column += chunkWidth;
            if (gBinkYuv.f88 != 0) {
                outPos = gBinkYuv.f70(&ctx, outPos, rowBuffer, ctx.p);
                ctx.p  = rowBuffer;
            }
        } while (remaining != 0);
        if (gBinkYuv.f88 != 0) {
            ctx.p = outPos;
        }
        ctx.f04 += ctx.f38;
        ctx.f10 += ctx.f3c;
        parity = ctx.y & 1;
        ctx.f08 += ctx.f40[parity];
        ctx.f0c += ctx.f48[parity];
        ctx.f14 = ctx.f1c + ctx.f50[parity];
        ctx.f18 = ctx.f20 + ctx.f50[parity];
        ctx.p += ctx.stride;
        tmp          = gBinkYuv.f40;
        gBinkYuv.f40 = gBinkYuv.f44;
        gBinkYuv.f44 = tmp;
        tmp          = gBinkYuv.f48;
        gBinkYuv.f48 = gBinkYuv.f4c;
        gBinkYuv.f4c = tmp;
        tmp          = gBinkYuv.f50;
        gBinkYuv.f50 = gBinkYuv.f54;
        gBinkYuv.f54 = tmp;
    }
}
