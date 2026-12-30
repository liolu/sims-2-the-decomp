/* compiler: 1.2/sp2p3 */
#include "m2c.h"
extern u8 gDustRooms;
extern u8 gState;
extern "C" s32 Hotel_IsRoomBuilt(void *, s32);

/* Adds amount dust piles to room room (9 at most), if it is built and the gDustRooms table allows it to get dirty. */
extern "C" void Dust_Add(u8 *dust, s32 room, s32 amount) {
    u8 *counts;
    u8 *roomCount;
    u8 *base;
    u8 canDirty;
    canDirty = *(u8 *) (&gDustRooms + room);
    if (canDirty == 0) {
        return;
    }
    base = *(u8 **) &gState;
    if (Hotel_IsRoomBuilt(base + 0x41f8, room) == 0) {
        return;
    }
    counts     = dust + 8;
    roomCount  = counts + room;
    *roomCount = (u8) (*roomCount + (u8) amount);
    if (*roomCount > 9) {
        *roomCount = 9;
    }
}
