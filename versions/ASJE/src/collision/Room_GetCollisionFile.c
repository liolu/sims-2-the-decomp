#include "m2c.h"

extern M2C_UNK gRoomModelTable;

/* Returns the rom.bin id of the collision mesh of room room (u16 +0 of its description), loaded at CScene+0x38. */
u16 Room_GetCollisionFile(s32 room) {
    return M2C_FIELD(*((M2C_UNK *) ((s8 *) &gRoomModelTable + (room * 4))), u16 *, 0);
}
