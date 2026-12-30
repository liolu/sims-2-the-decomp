/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern void (*gHBlankCallback)(s32);
extern u8 gScreen;
extern u32 *gBgPerspectiveLines;
extern u32 *data_027e1100;

/* HBlank interrupt of the perspective background (credits): writes the affine parameters from gBgPerspectiveLines
 * for each line, then calls an optional callback. */
void Bg_PerspectiveHBlank(void) {
    s32 line = *(volatile u16 *) 0x4000006;
    u32 *dst;
    u32 *src;
    s32 i;

    if (line > 0xBF) {
        *(u32 *) ((u32) &gScreen + 0x3FF8) |= 2;
        return;
    }
    i      = (line + 1) * 4;
    src    = &gBgPerspectiveLines[i];
    dst    = data_027e1100;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    if (gHBlankCallback != 0) {
        gHBlankCallback(line);
    }
    *(u32 *) ((u32) &gScreen + 0x3FF8) |= 2;
}
