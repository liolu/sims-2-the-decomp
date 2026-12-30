#include "globals.h"
#include "m2c.h"

typedef struct Func0208826CEntry {
    u8 unk_00[0x4];
    u16 unk_04;
} Func0208826CEntry;

/* Returns the rom.bin id of the script file of room room (u16 at +4 of the gRoomModelTable entry). */
u16 Room_GetScriptFile(s32 room) {
    Func0208826CEntry **table = (Func0208826CEntry **) &gRoomModelTable;

    return table[room]->unk_04;
}
