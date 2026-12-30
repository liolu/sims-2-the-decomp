#include "m2c.h"

/* Writes into +4 of the mover the pointer to the collision box (box) to use for the next move. */
void GroundMover_SetBox(void *mover, s32 box) {
    M2C_FIELD(mover, s32 *, 4) = box;
}
