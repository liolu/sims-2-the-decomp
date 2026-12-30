/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 a, b, c, d;
} Bytes4;
typedef struct {
    s16 e, f;
} Shorts2;

void Screen_GetVideoMode(s32, s32, s32, s32);

/* Copies a 16-bit map rectangle to an extended affine layer, with tile and palette offsets. */
void Bg_CopyExtendedMapRect(s32 source, s32 srcWidth, s32 dest, s32 sizeShift, Bytes4 rect, Shorts2 destPos, s32 tileBase,
                            s32 h) {
    s32 rows;
    s32 cols;
    u16 *dst;
    u16 *src;
    s32 hw;
    s32 dst_stride;
    s32 src_stride;

    Screen_GetVideoMode(source, srcWidth, dest, sizeShift);
    dst  = (u16 *) ((u8 *) dest + 2 * (destPos.f * (0x10 << sizeShift))) + destPos.e;
    src  = (u16 *) ((u8 *) source + 2 * (rect.b * srcWidth)) + rect.a;
    rows = rect.d;
    if (rows <= 0) {
        return;
    }
    hw         = h << 12;
    dst_stride = 2 * ((0x10 << sizeShift) - rect.c);
    src_stride = 2 * (srcWidth - rect.c);
    do {
        cols = rect.c;
        if (cols > 0) {
            do {
                cols -= 1;
                *dst = (u16) (tileBase + (*src + hw));
                dst += 1;
                src += 1;
            } while (cols > 0);
        }
        rows -= 1;
        dst = (u16 *) ((u8 *) dst + dst_stride);
        src = (u16 *) ((u8 *) src + src_stride);
    } while (rows > 0);
}
