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
    u32 f8c;
} G;

extern G gBinkYuv;

Ctx BinkYuv_InitBlit(s32 a1, u32 a2, u32 a3, u32 a4, u32 a5, void *src, u32 x, s32 y, u32 w, u32 h, u32 flags, void *buf);

/* Converts and copies only the 16-pixel blocks marked as changed in the mask of the Bink frame. */
void BinkYuv_BlitMasked(s32 dest, s32 destX, s32 destY, s32 destPitch, s32 destHeight, u8 *changeMask, u32 maskPitch,
                        void *src, u32 x, u32 y, u32 w, u32 h, u32 flags) {
    u8 buf1[512 + 16];
    u8 buf2[256 + 16];
    Ctx ctx;
    s32 maskAdvance[2];
    u32 headChroma;
    u8 *greyBuffer;
    u32 headWidth;
    u32 headBytes;
    u32 headChromaBytes;
    u32 blockBytes;
    u8 *outPos;
    u32 tailBytes;
    u32 tailWidth;
    s32 tmp;
    u32 chunkWidth;
    u8 *rowBuffer;
    u32 halfBlockBytes;
    u8 *mask;
    u32 runWidth;
    s32 column;
    u32 remaining;

    if (gBinkYuv.f6c == NULL) {
        return;
    }
    if (w == 0) {
        return;
    }
    if (h == 0) {
        return;
    }
    rowBuffer      = (u8 *) (((u32) buf1 + 15) & ~15);
    greyBuffer     = (u8 *) (((u32) buf2 + 15) & ~15);
    ctx            = BinkYuv_InitBlit(dest, destX, destY, destPitch, destHeight, src, x, y, w, h, flags, greyBuffer);
    mask           = changeMask + maskPitch * (y >> 4) + (x >> 4);
    maskAdvance[0] = -((w + (x & 15) + 15) >> 4);
    maskAdvance[1] = maskPitch + maskAdvance[0];
    headWidth      = (16 - (x & 15)) & 15;
    if (headWidth > w) {
        headWidth = w;
    }
    if ((flags & 15) == 15) {
        headChroma = (headWidth + 1) >> 1;
    } else {
        headChroma = ((headWidth + (x & 1)) >> 1) + ((x + headWidth) & 1);
    }
    headBytes       = headWidth * gBinkYuv.f8c;
    headChromaBytes = headChroma * gBinkYuv.f8c;
    blockBytes      = gBinkYuv.f8c * 16;
    halfBlockBytes  = gBinkYuv.f8c * 8;
    tailWidth       = (w - headWidth) & 15;
    if (tailWidth == 0) {
        tailWidth = 16;
    }
    tailBytes = tailWidth * gBinkYuv.f8c;
    for (; ctx.y < ctx.lim; ctx.y++) {
        outPos    = NULL;
        remaining = w;
        column    = x;
        ctx.f1c   = ctx.f14;
        ctx.f20   = ctx.f18;
        runWidth  = headWidth;
        if (headWidth != 0) {
            if (*mask++ == 0) {
                ctx.f14 += headChromaBytes;
                ctx.f18 += headChromaBytes;
                ctx.f04 += runWidth;
                ctx.f10 += runWidth;
                remaining -= runWidth;
                column += runWidth;
                ctx.f08 += headChroma;
                ctx.f0c += headChroma;
                runWidth = 0;
                ctx.p += headBytes;
            } else {
                remaining -= runWidth;
                if (remaining != 0) {
                    goto run;
                }
                goto draw;
            }
        }
        while (remaining != 0) {
            while (*mask == 0) {
                mask++;
                if (remaining <= 16) {
                    ctx.f04 += remaining;
                    ctx.f10 += remaining;
                    ctx.f08 += (remaining + 1) >> 1;
                    ctx.f0c += (remaining + 1) >> 1;
                    ctx.p += tailBytes;
                    goto next;
                }
                ctx.f04 += 16;
                ctx.f10 += 16;
                ctx.f08 += 8;
                ctx.f0c += 8;
                ctx.f14 += halfBlockBytes;
                ctx.f18 += halfBlockBytes;
                ctx.p += blockBytes;
                remaining -= 16;
                column += 16;
            }
        run:
            while (*mask != 0) {
                mask++;
                if (remaining <= 16) {
                    runWidth += remaining;
                    remaining = 0;
                    break;
                }
                runWidth += 16;
                remaining -= 16;
            }
        draw:
            if (gBinkYuv.f88 != 0) {
                outPos = ctx.p;
                ctx.p  = rowBuffer;
            }
            while (runWidth != 0) {
                if (flags & 0x20000) {
                    ctx.f08 = greyBuffer;
                    ctx.f0c = greyBuffer;
                }
                chunkWidth = runWidth <= ctx.chunk ? runWidth : ctx.chunk;
                chunkWidth -= gBinkYuv.f6c(&ctx, chunkWidth, column);
                runWidth -= chunkWidth;
                column += chunkWidth;
                if (gBinkYuv.f88 != 0) {
                    outPos = gBinkYuv.f70(&ctx, outPos, rowBuffer, ctx.p);
                    ctx.p  = rowBuffer;
                }
            }
            if (gBinkYuv.f88 != 0) {
                ctx.p = outPos;
            }
        }
    next:
        ctx.f04 += ctx.f38;
        ctx.f10 += ctx.f3c;
        ctx.f08 += ctx.f40[ctx.y & 1];
        ctx.f0c += ctx.f48[ctx.y & 1];
        ctx.f14 = ctx.f1c + ctx.f50[ctx.y & 1];
        ctx.f18 = ctx.f20 + ctx.f50[ctx.y & 1];
        ctx.p += ctx.stride;
        mask += maskAdvance[((ctx.y & 15) + 1) >> 4];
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
