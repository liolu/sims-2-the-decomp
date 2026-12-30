#include "m2c.h"

/* Copies the hardware attributes of an OAM sprite from arg1 to dest. */
void Oam_CopyAttributes(void *dest, void *arg1) {
    M2C_FIELD(dest, s32 *, 0) = (s32) M2C_FIELD(arg1, s32 *, 0);
    M2C_FIELD(dest, s32 *, 4) = (s32) M2C_FIELD(arg1, s32 *, 4);
}
