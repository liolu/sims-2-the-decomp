/* compiler: 1.2/sp2p3 */
#include "game.h"
#include "m2c.h"
extern GameWorld *gWorld;
extern u32 gPlateRooms[];

/* Returns the license plate number (0 to 23) of the current room, from the gPlateRooms room list; 24 if none. */
s32 Player_GetRoomPlateIndex(void) {
    u32 currentRoom;
    s32 i;
    currentRoom = (u32) gWorld->roomId;
    for (i = 0; i < 0x18; i++) {
        if (gPlateRooms[i] == currentRoom) {
            return i;
        }
    }
    return i;
}
