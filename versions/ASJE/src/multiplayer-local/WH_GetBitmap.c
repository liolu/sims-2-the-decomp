#include "m2c.h"

extern u16 data_0214003c;

/* Returns the bit mask of connected players (bit 0 = host). */
u16 WH_GetBitmap(void) {
    return data_0214003c;
}
