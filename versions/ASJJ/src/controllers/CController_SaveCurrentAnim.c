#include "game.h"
#include "m2c.h"

/* Stores the actor's current animation (+0x1FE) in the first field of the controller parameters. */
void CController_SaveCurrentAnim(CController *self) {
    *M2C_FIELD(((void *) self), u16 **, 8) = M2C_FIELD(M2C_FIELD(((void *) self), void **, 4), u16 *, 0x1FE);
}
