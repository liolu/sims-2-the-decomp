#include "m2c.h"

/* Writes value into the +8 field of arg0; exact role unknown, only called when the music game starts. */
void SpriteGroup_SetField8(void *arg0, s32 value) {
    M2C_FIELD(arg0, s32 *, 8) = value;
}
