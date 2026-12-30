#include "m2c.h"

/* Copies into *endTime the end date of the waiting or stay (+0x20, in seconds) of NPC record record. */
void Npc_GetStayEndTime(s32 *endTime, void *record) {
    *endTime = M2C_FIELD(record, s32 *, 0x20);
}
