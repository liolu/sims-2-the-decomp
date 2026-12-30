/* compiler: 1.2/sp2p3 */
#include "m2c.h"

typedef struct {
    u8 x, y, w, h;
} Rect8;
typedef struct {
    s16 x, y;
} Pos16;

/* Copies a 16-bit map rectangle to a text layer, with tile offset, palette, horizontal mirroring and splitting
 * into 32x32 blocks. */
void Bg_CopyTextMapRect(u16 *source, s32 srcWidth, u16 *dst, s32 mode, Rect8 rect, Pos16 destPos, s32 tileBase, s32 pal,
                        u8 flip) {
    s32 c2;
    s32 sy;
    s32 t;
    s32 cols;
    s32 dx;
    s32 w;
    s32 rows;
    s32 j;
    s32 dy;
    s32 i;
    s32 h;
    s32 y;
    s32 sx;
    u16 *src;

    y   = rect.y;
    dx  = destPos.x;
    dy  = destPos.y;
    src = source + (y * srcWidth + rect.x);
    dst += dx + dy * 32;
    w    = rect.w;
    t    = 32 - dx;
    cols = (w < t) ? w : t;
    h    = rect.h;
    rows = 32 - dy;
    rows = (h < rows) ? h : rows;
    if (flip == 1) {
        dst += cols - 1;
        for (i = rows; i > 0; i--) {
            for (j = cols; j > 0; j--) {
                *dst-- = (tileBase + (*src++ + (pal << 12))) ^ 0x400;
            }
            dst += cols + 32;
            src += srcWidth - cols;
        }
    } else {
        for (i = rows; i > 0; i--) {
            for (j = cols; j > 0; j--) {
                *dst++ = tileBase + (*src++ + (pal << 12));
            }
            dst += 32 - cols;
            src += srcWidth - cols;
        }
    }
    sx = dx + w;
    if (sx >= 32 && (mode == 1 || mode == 3)) {
        dst += (32 - rows) * 32 - dx;
        src += -rows * srcWidth + cols;
        cols = w - cols;
        if (cols >= 32) {
            cols = 32;
        }
        for (i = rows; i > 0; i--) {
            for (j = cols; j > 0; j--) {
                *dst++ = tileBase + (*src++ + (pal << 12));
            }
            dst += 32 - cols;
            src += srcWidth - cols;
        }
        dst += rect.x;
    }
    sy = dy + h;
    if (sy >= 32 && (u32) (mode - 2) <= 1) {
        src = source + srcWidth * (y + rows) + rect.x;
        if (w < t) {
            t = w;
        }
        cols = t;
        rows = h - rows;
        if (rows >= 32) {
            rows = 32;
        }
        for (i = rows; i > 0; i--) {
            for (j = cols; j > 0; j--) {
                *dst++ = tileBase + (*src++ + (pal << 12));
            }
            dst += 32 - t;
            src += srcWidth - t;
        }
    }
    if (sx < 32) {
        return;
    }
    if (sy < 32) {
        return;
    }
    if (mode != 3) {
        return;
    }
    dst += (32 - rows) * 32 - dx;
    src += -rows * srcWidth + cols;
    c2 = w - cols;
    if (c2 >= 32) {
        c2 = 32;
    }
    for (; rows > 0;) {
        for (j = c2; j > 0;) {
            j--;
            *dst = tileBase + (*src + (pal << 12));
            dst++;
            src++;
        }
        rows--;
        dst += 32 - c2;
        src += srcWidth - c2;
    }
}
