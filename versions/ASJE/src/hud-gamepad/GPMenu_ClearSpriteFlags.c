#include "m2c.h"

/* Clears the bits mask in the flags +4 of sprite self (1 = visible, 0x10 = animation). */
void GPMenu_ClearSpriteFlags(void *self, s32 mask) {
    M2C_FIELD(self, s32 *, 4) = (s32) (M2C_FIELD(self, s32 *, 4) & ~mask);
}
