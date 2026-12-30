#include "m2c.h"

extern M2C_UNK gRoomBuildInfo;

/* Returns the record of room room in gRoomBuildInfo (4 bytes): u16 price or value, u8 score, u8 link to another
 * room. */
void *Hotel_GetRoomInfo(s32 room) {
    return (M2C_UNK *) ((s8 *) &gRoomBuildInfo + (room * 4));
}
