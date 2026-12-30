#include "m2c.h"

/* Constructor of the controller parameters: data (+4), end callback (+8) and type (+0xC) set to zero. */
void ControllerParams_Ctor(void *params) {
    M2C_FIELD(params, s32 *, 0xC) = 0;
    M2C_FIELD(params, s8 *, 2)    = 1;
    M2C_FIELD(params, s16 *, 0)   = 0;
    M2C_FIELD(params, s32 *, 8)   = 0;
    M2C_FIELD(params, s32 *, 4)   = 0;
}
