#include "game.h"
#include "m2c.h"

/* Adds flags to the controller (+0x12); bit 0 requests its destruction at the next purge. */
void CController_AddFlags(CController *self, s32 newFlags) {
    self->flags = (u8) ((u8) self->flags | newFlags);
}
