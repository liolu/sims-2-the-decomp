#include "m2c.h"

extern s32 *gState;

/* Script command 0x44: sets mask 4 of the general flags at State+0; exact role unknown. */
void Script_OpSetStateFlag4(void) {
    *gState |= 4;
}
