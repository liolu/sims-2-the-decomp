/* compiler: 1.2/sp2p3 */
#include "m2c.h"

/* Returns the actor of rank rank (from 1, 0 = none) of spawn group group. */
s32 ScriptGroup_GetActor(s32 *group, s32 rank) {
    u16 slotIndex;
    if (rank == 0) {
        return 0;
    }
    slotIndex = (u16) (rank - 1);
    return *(s32 *) (*(u8 **) group + (slotIndex * 8));
}
