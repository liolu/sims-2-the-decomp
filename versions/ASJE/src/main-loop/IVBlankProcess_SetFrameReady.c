#include "m2c.h"

/* Signals at the end of a frame that the VBlank processes may run (byte +0x34 of the list). */
void IVBlankProcess_SetFrameReady(void *self) {
    M2C_FIELD(self, s8 *, 0x34) = 1;
}
