/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u8 gBgLayers[];
extern s32 gScreen;

/* Fills with entry entry the rectangle at x left, y top, width width, height height of the map of layer layer. */
void Bg_FillMapRect(s32 layer, s32 left, s32 top, s32 width, s32 height, s16 entry) {
    u8 *map;
    s16 *dst;
    s32 x;
    s32 y;
    s32 idx = gScreen;

    map = *(u8 **) (gBgLayers + idx * 0x1D8 + layer * 0x74 + 0x14);
    for (y = 0; y < height; y++) {
        dst = (s16 *) (map + ((top + y) << 6) + left * 2);
        for (x = 0; x < width; x++) {
            *dst++ = entry;
        }
    }
}
