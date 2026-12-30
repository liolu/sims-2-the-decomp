/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Unpacks a 48x32 painting: packed = 0x300 bytes at 4 bits per cell, canvas = canvas at one byte per cell; returns
 * the end of the source. */
u8 *Painting_Unpack(s32 canvas, u8 *packed) {
    s32 j;
    s32 i;
    u32 k;
    u8 *dst;
    u8 *src;
    u8 t;
    src = packed;
    dst = (u8 *) canvas;
    for (j = 0; j < 0x20; j++) {
        for (i = 0; i < 0x30; i += 2) {
            t = *src;
            src++;
            k                       = i + 1;
            dst[i]                  = t & 0xF;
            ((u8 *volatile) dst)[k] = t >> 4;
        }
        dst += 0x30;
    }
    return src;
}
