#include "m2c.h"

/* Destructor of an image palette: resets all fields to empty without freeing any file. */
void TexPalette_Dtor(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, u16 *, 4) = 0;
    M2C_FIELD(arg0, u16 *, 6) = 0xFFFF;
    M2C_FIELD(arg0, u8 *, 8)  = 0;
}
