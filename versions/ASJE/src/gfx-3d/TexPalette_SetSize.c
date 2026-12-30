#include "m2c.h"

/* Sets the size in bytes of a texture image's palette (field +4). */
void TexPalette_SetSize(void *arg0, s16 byteCount) {
    M2C_FIELD(arg0, s16 *, 4) = byteCount;
}
