/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 a, b, c, d;
} U8x4;
typedef struct {
    u16 lo, hi;
} U16Pair;

s32 Bg_GetMapBlockAddress(u32 x);
void Bg_CopyExtendedMapRect(U16Pair *p, u32 A, s32 res, s32 c, U8x4 e, U16Pair f, s32 g, s32 h);
void Bg_CopyAffineMapRect(U16Pair *p, u32 A, s32 res, s32 c, U8x4 e, U16Pair f, s32 g);
void Bg_CopyTextMapRect(U16Pair *p, u32 A, s32 res, s32 c, U8x4 e, U16Pair f, s32 g, s32 h, u8 i);

/* Copies a map (width, height then entries) to block block according to the layer type layerType, and returns the
 * copied size. */
U16Pair Bg_CopyMapRect(U16Pair *mapData, u32 block, s32 c, s32 layerType, U8x4 rect, U16Pair destPos, s32 tileBase,
                       s32 palette, u8 flip) {
    volatile U16Pair A;
    volatile U16Pair r;
    volatile U16Pair t;
    s32 res;
    u16 x;
    u16 y;
    s32 v;

    res  = Bg_GetMapBlockAddress(block);
    t.lo = mapData->lo;
    x    = t.lo;
    t.hi = mapData->hi;
    y    = t.hi;
    A.lo = x;
    A.hi = y;
    if (rect.a == 0 && rect.b == 0 && rect.c == 0 && rect.d == 0) {
        rect.c = (u8) A.lo;
        rect.d = (u8) A.hi;
    }
    v = A.lo - rect.a;
    if ((s32) rect.c > v) {
        rect.c = (u8) v;
    }
    v = A.hi - rect.b;
    if ((s32) rect.d > v) {
        rect.d = (u8) v;
    }
    if (layerType == 2) {
        Bg_CopyExtendedMapRect(mapData + 1, A.lo, res, c, rect, destPos, tileBase, palette);
    } else if (layerType == 1) {
        Bg_CopyAffineMapRect(mapData + 1, A.lo, res, c, rect, destPos, tileBase);
    } else {
        Bg_CopyTextMapRect(mapData + 1, A.lo, res, c, rect, destPos, tileBase, palette, flip);
    }
    r.lo = rect.c;
    r.hi = rect.d;
    return r;
}
