#include "m2c.h"

M2C_UNK TexPalette_SetSize(s32);

/* Sets the size in bytes of the texture image's palette (palette at +4). */
void TexImage_SetPaletteSize(s32 arg0) {
    TexPalette_SetSize(arg0 + 4);
}
