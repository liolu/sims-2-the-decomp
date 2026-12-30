#include "m2c.h"

/* Writes into +0 of the mover the body (body) to test against other actors; not given if the actor ignores those
 * collisions. */
void GroundMover_SetBody(s32 *mover, s32 body) {
    *mover = body;
}
