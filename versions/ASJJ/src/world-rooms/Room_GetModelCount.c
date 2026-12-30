#include "m2c.h"

extern M2C_UNK gRoomModelTable;

/* Returns the number of 3D models of room room (u16 +0xE of its description). */
u16 Room_GetModelCount(s32 room) {
    return M2C_FIELD(*((M2C_UNK *) ((s8 *) &gRoomModelTable + (room * 4))), u16 *, 0xE);
}
