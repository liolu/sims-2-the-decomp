#include "m2c.h"

extern M2C_UNK gScreen;

/* End of frame interrupt: tells the system that the vertical blank happened (bit 0 of the received interrupts, in
 * DTCM). */
void VBlankIntr(void) {
    M2C_FIELD(&gScreen, s32 *, 0x3FF8) = (s32) (M2C_FIELD(&gScreen, s32 *, 0x3FF8) | 1);
}
