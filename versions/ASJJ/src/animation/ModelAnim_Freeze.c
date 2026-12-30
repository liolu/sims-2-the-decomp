#include "m2c.h"

/* Clears bit 4 (playing) of the +0xAC flags: the pose stays frozen on the current frame. */
void ModelAnim_Freeze(void *anim) {
    M2C_FIELD(anim, u16 *, 0xAC) = (u16) (M2C_FIELD(anim, u16 *, 0xAC) & ~4);
}
