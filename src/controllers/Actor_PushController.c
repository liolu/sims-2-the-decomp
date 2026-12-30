#include "m2c.h"

M2C_UNK CControllerManager_PushController(s32);

/* Pushes a controller under the actor's current one (+0xE0); the old one is suspended until the new one ends. */
void Actor_PushController(s32 actorAddr) {
    CControllerManager_PushController(actorAddr + 0xE0);
}
