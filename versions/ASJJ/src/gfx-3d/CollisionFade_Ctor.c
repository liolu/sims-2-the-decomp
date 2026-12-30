#include "m2c.h"

/* Prepares the scenery transparency manager for model model: no group, callback not installed, special nodes set
 * to 0xFF (none). */
void CollisionFade_Ctor(void *arg0, s32 model) {
    M2C_FIELD(arg0, s32 *, 0)  = model;
    M2C_FIELD(arg0, s32 *, 4)  = 0;
    M2C_FIELD(arg0, s8 *, 8)   = 0;
    M2C_FIELD(arg0, s8 *, 9)   = 0;
    M2C_FIELD(arg0, s8 *, 0xC) = 0;
    M2C_FIELD(arg0, u8 *, 0xA) = 0xFF;
    M2C_FIELD(arg0, u8 *, 0xB) = 0xFF;
}
