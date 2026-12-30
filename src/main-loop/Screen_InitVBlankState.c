#include "m2c.h"

extern M2C_UNK *gPendingDisplay;
extern M2C_UNK data_027e00c8;

/* Points gPendingDisplay to the global VBlank state (frame counters, transfers). */
void Screen_InitVBlankState(void) {
    gPendingDisplay = &data_027e00c8;
}
