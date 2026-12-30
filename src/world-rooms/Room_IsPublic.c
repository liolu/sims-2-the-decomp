#include "globals.h"
#include "m2c.h"

/* Returns 1 if NPCs may walk around in room room, according to the gRoomIsPublic byte table (33 rooms); unused is
 * ignored. */
u8 Room_IsPublic(s32 unused, s32 room) {
    return ((s8 *) &gRoomIsPublic)[room];
}
