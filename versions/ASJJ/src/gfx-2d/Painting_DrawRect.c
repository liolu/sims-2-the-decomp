/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Draws a rectangle from (x0, y0) to (x1, y1) with the color at +0x600; non-zero filled = filled, otherwise
 * outline only. */
void Painting_DrawRect(u8 *canvas, s32 x0, s32 y0, s32 x1, s32 y1, u8 filled) {
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    s32 r2;
    s32 r5;
    s32 r6;
    s32 r7;
    u8 color;
    u8 *r0;

    color = (u8) * (s32 *) (canvas + 0x600);
    if (x0 < x1) {
        left  = x0;
        right = x1;
    } else {
        left  = x1;
        right = x0;
    }
    if (y0 < y1) {
        top    = y0;
        bottom = y1;
    } else {
        top    = y1;
        bottom = y0;
    }
    if (filled != 0) {
        if (top > bottom) {
            return;
        }
        r0 = canvas + top * 0x30;
        do {
            for (r2 = left; r2 <= right; r2++) {
                r0[r2] = color;
            }
            top++;
            r0 += 0x30;
        } while (top <= bottom);
    } else {
        r7 = top;
        if (top <= bottom) {
            r6 = top * 0x30;
            r5 = (s32) (canvas + left + r6);
            r2 = (s32) (canvas + right + r6);
            do {
                *(u8 *) r5 = color;
                r7++;
                *(u8 *) r2 = color;
                r5 += 0x30;
                r2 += 0x30;
            } while (r7 <= bottom);
        }
        r5 = left;
        if (left <= right) {
            r0 = canvas + top * 0x30 + left;
            do {
                r5++;
                *r0 = color;
                r0++;
            } while (r5 <= right);
        }
        if (left > right) {
            return;
        }
        r0 = canvas + bottom * 0x30 + left;
        do {
            left++;
            *r0 = color;
            r0++;
        } while (left <= right);
    }
}
