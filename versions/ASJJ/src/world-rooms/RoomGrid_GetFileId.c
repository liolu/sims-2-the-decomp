#include "m2c.h"

extern M2C_UNK gRoomGridFiles;

/* Returns the file number of the placement grid of furnishable room roomIndex (table gRoomGridFiles). */
u16 RoomGrid_GetFileId(s32 roomIndex) {
    return *((u16 *) ((s8 *) &gRoomGridFiles + (roomIndex * 2)));
}
