#include "m2c.h"

/* Returns byte +0x14 of the mover (CActor+0x34): 1 when the actor is on the ground, else 0 and gravity applies. */
u8 GroundMover_IsOnGround(void *mover) {
    return M2C_FIELD(mover, u8 *, 0x14);
}
