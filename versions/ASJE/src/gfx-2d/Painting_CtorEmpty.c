#include "m2c.h"

/* Constructor of a saved painting (0x302 bytes, 6 in gPaintings): zeroes the flags at +0x300 and the palette at
 * +0x301. */
void Painting_CtorEmpty(void *painting) {
    M2C_FIELD(painting, s8 *, 0x300) = 0;
    M2C_FIELD(painting, s8 *, 0x301) = 0;
}
