#include "classes.h"
#include "m2c.h"

/* Enables or disables the execution of the actor's controllers (+0x20C). */
void CModelAnimActor_EnableControllers(CModelAnimActor *self, s8 enabled) {
    self->unk_20C = enabled;
}
