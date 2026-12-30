/* compiler: 2.0/sp1p5 -O4,s */
#include "m2c.h"

extern M2C_UNK gGuestRooms;

/* Returns the index 0 to 5 of the furnishable guest room matching room room, or -1 if it is not one. */
s32 Hotel_FindGuestRoom(s32 room) {
    s32 slot;

    slot = 0;
loop_1:
    if (room == *((M2C_UNK *) ((s8 *) &gGuestRooms + (slot * 4)))) {
        return slot;
    }
    slot += 1;
    if (slot >= 6) {
        return -1;
    }
    goto loop_1;
}
