#include "m2c.h"

extern M2C_UNK gRoomModelTable;

/* Returns the description of 3D model modelIndex of room room: table gRoomModelTable, 8-byte entry at +0x14
 * (animations, file, count). */
s32 Room_GetModelDesc(s32 room, s32 modelIndex) {
    return *((M2C_UNK *) ((s8 *) &gRoomModelTable + (room * 4))) + 0x14 + (modelIndex * 8);
}
