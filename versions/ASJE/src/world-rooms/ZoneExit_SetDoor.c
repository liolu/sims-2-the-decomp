#include "m2c.h"

/* Attaches the CActorMapExit door actor (door, kept at +0x1C) to the exit zone. */
void ZoneExit_SetDoor(void *arg0, s32 door) {
    M2C_FIELD(arg0, s32 *, 0x1C) = door;
}
