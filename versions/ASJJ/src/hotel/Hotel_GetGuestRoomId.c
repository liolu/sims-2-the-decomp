#include "m2c.h"

extern M2C_UNK gGuestRooms;

/* Returns the room number of guest room slot (0 to 5): 8, 29, 17, 15, 18 or 20 (table gGuestRooms). */
s32 Hotel_GetGuestRoomId(s32 slot) {
    return *((M2C_UNK *) ((s8 *) &gGuestRooms + (slot * 4)));
}
