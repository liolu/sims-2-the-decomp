/* compiler: 1.2/sp2p3 */
#include "m2c.h"

extern u8 *gArcadeCopterImage;
extern u8 *data_0213f928;

/* Draws 8x8 tile tile at (x, y), clipped to the 128x128 image; 0 pixels stay transparent. */
void ArcadeCopter_DrawTileMasked(s32 tile, s32 x, s32 y) {
    s32 drawY = y;
    s32 srcY  = 0;
    s32 srcX;
    s32 drawX;
    u8 *src;
    u8 *dst;
    if (y < 0) {
        srcY -= y;
        drawY = 0;
    }
    for (; drawY < y + 8 && drawY < 128; srcY++, drawY++) {
        drawX = x;
        srcX  = 0;
        if (x < 0) {
            drawX = 0;
            srcX -= x;
        }
        src = data_0213f928 + tile * 64 + srcY * 8 + srcX;
        dst = gArcadeCopterImage + drawY * 128 + drawX;
        for (; drawX < x + 8 && drawX < 128; src++, drawX++, dst++) {
            u8 pixel = *src;
            if (pixel != 0) {
                *dst = pixel & 3;
            }
        }
    }
}
