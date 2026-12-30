#include "classes.h"
#include "m2c.h"

extern s32 gState;

/* Allows picking up while counter State+0x24+type (+0x20) is below 250. */
s32 CInteractableCountable_IsActionEnabled(CInteractableCountable *self) {
    if ((u32) M2C_FIELD((gState + self->counterType), u8 *, 0x24) < 0xFAU) {
        return 1;
    }
    return 0;
}
