/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern M2C_UNK gDustRooms;

/* Removes one dust pile from the count of the current room (dust+0), when the player has just cleaned one. */
void Dust_RemoveFromCurrentRoom(u8 *dust) {
    s32 i        = *(s32 *) dust;
    u8 *canDirty = (u8 *) &gDustRooms;
    u8 *counts;
    if (canDirty[i] == 0) {
        return;
    }
    counts = dust + 8;
    if (counts[i] != 0) {
        counts[i] = counts[i] - 1;
    }
}
