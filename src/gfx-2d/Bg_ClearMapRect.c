/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 gScreen[];
extern u8 gBgLayers[];

/* Zeroes the rectangle at x left, y top, width width, height height of the map of layer layer. */
void Bg_ClearMapRect(s32 layer, s32 left, s32 top, s32 width, s32 height) {
    u8 *layerState;
    u8 *map;
    s32 j;
    s32 i;
    u8 *t;
    u16 *row;

    layerState = gBgLayers + *(s32 *) gScreen * 0x1d8 + layer * 0x74;
    map        = *(u8 **) (layerState + 0x14);
    for (i = 0; i < height; i++) {
        t   = map + (top + i) * 0x40;
        row = (u16 *) (t + left * 2);
        for (j = 0; j < width; j++) {
            *row++ = 0;
        }
    }
}
