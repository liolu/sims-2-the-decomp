#include "m2c.h"

/* Empties the palette of a texture image: null pointer and size, file 0xFFFF, not loaded. */
void TexPalette_Release(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, u16 *, 4) = 0;
    M2C_FIELD(arg0, u16 *, 6) = 0xFFFF;
    M2C_FIELD(arg0, u8 *, 8)  = 0;
}
