/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u16 p;
    u8 a;
    u8 b;
    s16 c;
    s16 d;
    s32 e;
} S;

/* Copies an 8-bit map rectangle to an affine layer, adding a tile offset. */
void Bg_CopyAffineMapRect(u8 *source, s32 srcWidth, s32 dest, s32 sizeShift, S s) {
    s32 tileBase;
    s32 cols;
    s32 rows;
    s32 address;
    s32 w;
    u16 *out;
    s32 step;
    s32 dstWidth;
    s32 d;

    dstWidth = 0x10 << sizeShift;
    d        = s.d;
    rows     = s.b;
    tileBase = s.e;
    address  = (d * dstWidth) + dest;
    address += s.c;
    w = s.a;
    if (rows <= 0) {
        return;
    }
    step = dstWidth - srcWidth;
    do {
        cols = w;
        out  = (u16 *) ((u32) address & ~1);
        if (cols > 0) {
            do {
                if (address & 1) {
                    *out = (u16) ((*out & 0xFF) | (tileBase + (*source << 8)));
                } else if (cols == 1) {
                    *out = (u16) ((*out & 0xFF00) | (*source + tileBase));
                } else {
                    address += 1;
                    *out = (u16) ((*source + tileBase) | ((source[1] + tileBase) << 8));
                    source += 1;
                    cols -= 1;
                }
                cols -= 1;
                out += 1;
                address += 1;
                source += 1;
            } while (cols > 0);
        }
        rows -= 1;
        address += step;
    } while (rows > 0);
}
