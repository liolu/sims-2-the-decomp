#include "m2c.h"

/* Returns the address of the parameters (+0x18) of the waypoint path controller (type 0x1B). */
s32 CWaypointController_GetParams(s32 arg0) {
    return arg0 + 0x18;
}
