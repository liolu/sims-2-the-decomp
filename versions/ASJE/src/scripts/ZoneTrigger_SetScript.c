#include "m2c.h"

/* Configures a trigger: arg1 mode (+0x1C, 0 = only once), groupId actor group (+0x1D), scriptId script to run
 * (+0x1E). */
void ZoneTrigger_SetScript(void *zone, s8 arg1, s8 groupId, s8 scriptId) {
    M2C_FIELD(zone, s8 *, 0x1C) = arg1;
    M2C_FIELD(zone, s8 *, 0x1D) = groupId;
    M2C_FIELD(zone, s8 *, 0x1E) = scriptId;
}
