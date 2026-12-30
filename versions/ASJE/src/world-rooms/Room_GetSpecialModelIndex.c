#include "m2c.h"

extern M2C_UNK gRoomModelTable;

/* Returns the number of the model of room room drawn separately (flag 0x10000, probably sky or distant scenery);
 * 0xFFFF = none. */
u16 Room_GetSpecialModelIndex(s32 room) {
    return M2C_FIELD(*((M2C_UNK *) ((s8 *) &gRoomModelTable + (room * 4))), u16 *, 0x10);
}
