#include "m2c.h"
#include "nds_regs.h"

/* Chooses the background mode (0 to 5) of the sub screen: replaces the 3 low bits of DISPCNT at 0x04001000 with
 * bgMode. */
void GXS_SetGraphicsMode(s32 bgMode) {
    *(s32 *) REG_DISPCNT_SUB = (*(s32 *) REG_DISPCNT_SUB & ~7) | bgMode;
}
