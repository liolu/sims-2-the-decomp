#include "m2c.h"

/* Returns 1 if bit 0 (visible) of the flags +4 of sprite self is set. */
s32 GPMenu_IsSpriteVisible(void *self) {
    if ((M2C_FIELD(self, s32 *, 4) & 1) == 1) {
        return 1;
    }
    return 0;
}
