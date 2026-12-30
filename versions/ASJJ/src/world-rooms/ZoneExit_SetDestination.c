#include "m2c.h"

/* Sets the destination of an exit zone: room = room (+0x19), entrance = entrance number in that room (+0x1A). */
void ZoneExit_SetDestination(void *arg0, s8 room, s8 entrance) {
    M2C_FIELD(arg0, s8 *, 0x19) = room;
    M2C_FIELD(arg0, s8 *, 0x1A) = entrance;
}
