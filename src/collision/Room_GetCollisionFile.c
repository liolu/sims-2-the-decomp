#include "globals.h"
#include "m2c.h"

typedef struct Func02088280Entry {
    u16 unk_00;
} Func02088280Entry;

/* Returns the rom.bin id of the collision mesh of room room (u16 +0 of its description), loaded at CScene+0x38. */
u16 Room_GetCollisionFile(s32 room) {
    Func02088280Entry **table = (Func02088280Entry **) &gRoomModelTable;

    return table[room]->unk_00;
}
