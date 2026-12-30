#include "game.h"
#include "m2c.h"

/* Returns 1 if the current guest room (+0x2E0) holds an object 6 to 8 (debris), which blocks some furniture
 * actions. */
s32 Hotel_HasTrashInRoom(HotelData *hotel) {
    s32 count;
    s32 i;
    u8 *room;
    room  = (u8 *) hotel + hotel->currentRoom * 0x58;
    count = M2C_FIELD(room, s32 *, 0x54);
    i     = 0;
    if (count > 0) {
        do {
            s32 objectId = room[i * 4];
            if (objectId >= 6) {
                if (objectId <= 8) {
                    return 1;
                }
            }
            i += 1;
        } while (i < count);
    }
    return 0;
}
