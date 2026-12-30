#include "m2c.h"

M2C_UNK TexPalette_Load(s32);

/* Loads the palette of texture image arg0 from a game file. */
void TexImage_LoadPalette(s32 arg0) {
    TexPalette_Load(arg0 + 4);
}
