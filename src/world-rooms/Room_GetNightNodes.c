#include "globals.h"
#include "m2c.h"

typedef struct Func02088218Entry {
    u8 unk_00[0x12];
    u16 unk_12;
} Func02088218Entry;

/* Returns the numbers of the two scenery parts visible at night in room room (bytes of the u16 at +0x12, 0xFFFF =
 * none). */
u16 Room_GetNightNodes(s32 room) {
    Func02088218Entry **table = (Func02088218Entry **) &gRoomModelTable;

    return table[room]->unk_12;
}
