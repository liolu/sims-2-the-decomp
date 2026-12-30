#include "m2c.h"

/* Sets the bits spriteFlags in the flags +4 of sprite self (1 = visible, 0x10 = animation). */
void GPMenu_SetSpriteFlags(void *self, s32 spriteFlags) {
    M2C_FIELD(self, s32 *, 4) = (s32) (M2C_FIELD(self, s32 *, 4) | spriteFlags);
}
