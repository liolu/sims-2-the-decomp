#include "globals.h"
#include "m2c.h"

typedef struct Func02088254Entry {
    u8 unk_00[6];
    u16 unk_06[4];
} Func02088254Entry;

/* Returns the music of room room for time of day timeOfDay (0 morning, 1 day, 2 evening, 3 night), a u16 array at
 * +6. */
u16 Room_GetMusic(s32 room, s32 timeOfDay) {
    Func02088254Entry **table = (Func02088254Entry **) &gRoomModelTable;

    return table[room]->unk_06[timeOfDay];
}
