#include "m2c.h"

/* Gives the palette the color pointer colors and its byteCount byteCount in bytes; always returns 1. */
s32 TexPalette_SetData(void *arg0, s32 colors, s16 byteCount) {
    M2C_FIELD(arg0, s32 *, 0) = colors;
    M2C_FIELD(arg0, s16 *, 4) = byteCount;
    return 1;
}
