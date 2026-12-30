#include "m2c.h"
extern u8 gBgLayers;
extern s32 gScreen;

/* Returns 1 if layer layer uses 256 colors. */
s32 Bg_Is256Colors(s32 layer) {
    u8 *p;
    p = (u8 *) &gBgLayers + gScreen * 0x1D8;
    if (((u32) (M2C_FIELD((u8 *) p + layer * 0x74, u16 *, 8) << 0x18) >> 0x1F) != 0) {
        return 1;
    }
    return 0;
}
