#include "m2c.h"

extern M2C_UNK gRoomModelTable;

/* Returns the numbers of the two scenery parts visible at night in room room (bytes of the u16 at +0x12, 0xFFFF =
 * none). */
u16 Room_GetNightNodes(s32 room) {
    return M2C_FIELD(*((M2C_UNK *) ((s8 *) &gRoomModelTable + (room * 4))), u16 *, 0x12);
}
