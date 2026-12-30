/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Marks for removal (flags 0x82) the actor of rank rank of group group and empties its slot. */
void ScriptSet_RemoveActor(u8 *scriptSet, u32 group, s32 rank) {
    u8 *groupPtr;
    u16 idx;
    s32 *actorFlags;

    groupPtr = *(u8 **) (scriptSet + 4) + group * 8;
    if (rank == 0) {
        return;
    }
    idx        = (u16) (rank - 1);
    actorFlags = *(s32 **) (*(u8 **) groupPtr + idx * 8);
    if (actorFlags == 0) {
        return;
    }
    actorFlags[1]                          = actorFlags[1] | 0x82;
    *(s32 *) (*(u8 **) groupPtr + idx * 8) = 0;
}
