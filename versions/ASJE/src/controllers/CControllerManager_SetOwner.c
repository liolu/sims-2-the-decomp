#include "classes.h"
#include "m2c.h"

/* Stores at +0x4C the actor that owns the controller manager. */
void CControllerManager_SetOwner(CControllerManager *self, s32 owner) {
    self->ownerActor = owner;
}
