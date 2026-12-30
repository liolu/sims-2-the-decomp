#include "m2c.h"

/* Returns the second zone list of World (+0x34), the one of exits (0x12) and script triggers (0x13). */
s32 World_GetTriggerZones(s32 world) {
    return world + 0x34;
}
