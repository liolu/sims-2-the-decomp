#include "m2c.h"

typedef struct Obj {
    s32 x;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    s32 f20;
    s32 f24;
    u8 pad[0x50 - 0x28];
    u32 f50;
} Obj;

typedef void (*DrawFn)(Obj *, u32, u32);

typedef struct {
    u8 pad[0x78];
    DrawFn fn;
} Ctx;

extern Ctx gBinkYuv;

/* Converts the same source line twice onto two output lines to double the height of the picture. */
void BinkYuv_ConvertTwice(Obj *blit, u32 count, u32 column) {
    DrawFn convert;
    s32 fc;
    s32 f8;
    s32 f10;
    s32 f4;
    s32 endCr;
    s32 x;
    s32 f18;
    s32 endCb;
    s32 f14;
    s32 endDest;
    convert = gBinkYuv.fn;
    f8      = blit->f8;
    x       = blit->x;
    f14     = blit->f14;
    f18     = blit->f18;
    f4      = blit->f4;
    f10     = blit->f10;
    fc      = blit->fc;
    convert(blit, count, column);
    endDest   = blit->x;
    endCb     = blit->f14;
    endCr     = blit->f18;
    blit->x   = x + blit->f24;
    blit->f14 = f14 + (blit->f50 >> 1);
    blit->f18 = f18 + (blit->f50 >> 1);
    blit->f4  = f4;
    blit->f10 = f10;
    blit->f8  = f8;
    blit->fc  = fc;
    gBinkYuv.fn(blit, count, column);
    blit->x   = endDest;
    blit->f14 = endCb;
    blit->f18 = endCr;
}
