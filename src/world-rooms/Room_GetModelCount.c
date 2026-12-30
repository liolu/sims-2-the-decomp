#include "globals.h"
#include "m2c.h"

typedef struct Func02088240Entry {
    u8 unk_00[0xE];
    u16 unk_0E;
} Func02088240Entry;

/* Returns the number of 3D models of room room (u16 +0xE of its description). */
u16 Room_GetModelCount(s32 room) {
    Func02088240Entry **table = (Func02088240Entry **) &gRoomModelTable;

    return table[room]->unk_0E;
}
