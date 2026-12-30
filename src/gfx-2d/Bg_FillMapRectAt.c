/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Fills with value value the rectangle at x left, y top, width width, height height of the map pointed to by map. */
void Bg_FillMapRectAt(u8 *map, s32 left, s32 top, s32 width, s32 height, u16 value) {
    s32 x;
    s32 y;
    u16 *p;

    for (y = 0; y < height; y++) {
        p = (u16 *) (map + ((top + y) << 6) + left * 2);
        for (x = 0; x < width; x++) {
            *p++ = value;
        }
    }
}
