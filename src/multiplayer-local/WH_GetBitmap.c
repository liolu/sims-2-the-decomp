#include "globals.h"
#include "m2c.h"

/* Returns the bit mask of connected players (bit 0 = host). */
u16 WH_GetBitmap(void) {
    return data_0214017c;
}
