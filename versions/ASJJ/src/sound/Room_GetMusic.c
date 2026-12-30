#include "m2c.h"

extern M2C_UNK gRoomModelTable;

/* Returns the music of room room for time of day timeOfDay (0 morning, 1 day, 2 evening, 3 night), a u16 array at
 * +6. */
u16 Room_GetMusic(s32 room, s32 timeOfDay) {
    return M2C_FIELD((*((M2C_UNK *) ((s8 *) &gRoomModelTable + (room * 4))) + (timeOfDay * 2)), u16 *, 6);
}
