#include "m2c.h"

/* Copies a set of controller parameters: animation, user data, end callback and type. */
void ControllerParams_Copy(void *dest, void *source) {
    M2C_FIELD(dest, u16 *, 0) = (u16) M2C_FIELD(source, u16 *, 0);
    M2C_FIELD(dest, u8 *, 2)  = (u8) M2C_FIELD(source, u8 *, 2);
    M2C_FIELD(dest, s32 *, 4) = (s32) M2C_FIELD(source, s32 *, 4);
    M2C_FIELD(dest, s32 *, 8) = (s32) M2C_FIELD(source, s32 *, 8);
}
