#include "m2c.h"

/* Copy constructor of the base controller parameters: animation, byte +2, data (+4), end callback (+8) and type
 * (+0xC). */
void ControllerParams_CopyCtor(void *dest, void *source) {
    M2C_FIELD(dest, u16 *, 0)   = (u16) M2C_FIELD(source, u16 *, 0);
    M2C_FIELD(dest, u8 *, 2)    = (u8) M2C_FIELD(source, u8 *, 2);
    M2C_FIELD(dest, s32 *, 4)   = (s32) M2C_FIELD(source, s32 *, 4);
    M2C_FIELD(dest, s32 *, 8)   = (s32) M2C_FIELD(source, s32 *, 8);
    M2C_FIELD(dest, s32 *, 0xC) = (s32) M2C_FIELD(source, s32 *, 0xC);
}
