#include "m2c.h"

M2C_UNK CControllerManager_AddController(s32);

/* Adds a controller next to the actor's current controller, through the manager at +0xE0. */
void Actor_AddController(s32 actorAddr) {
    CControllerManager_AddController(actorAddr + 0xE0);
}
