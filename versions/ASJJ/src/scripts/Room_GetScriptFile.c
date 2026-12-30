#include "m2c.h"

extern M2C_UNK gRoomModelTable;

/* Returns the rom.bin id of the script file of room room (u16 at +4 of the gRoomModelTable entry). */
u16 Room_GetScriptFile(s32 room) {
    return M2C_FIELD(*((M2C_UNK *) ((s8 *) &gRoomModelTable + (room * 4))), u16 *, 4);
}
