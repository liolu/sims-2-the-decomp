/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Fills with value value the rectangle at x left, y top, width width, height height of the map pointed to by map. */
void Bg_FillMapRectAt(u8 *map, s32 left, s32 top, s32 width, s32 height, u16 value) {
    volatile s32 pad[1];
    s32 x;
    s32 y;
    s32 off;
    u16 *p;

    y = 0;
    if (height <= 0) {
        return;
    }
    off  = left * 2;
    left = y;
    do {
        p = (u16 *) (map + ((top + y) << 6) + off);
        x = left;
        if (width > 0) {
            do {
                x += 1;
                *p = value;
                p += 1;
            } while (x < width);
        }
        y += 1;
    } while (y < height);
}
