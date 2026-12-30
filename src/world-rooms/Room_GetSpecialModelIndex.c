#include "globals.h"
#include "m2c.h"

typedef struct Func0208822CEntry {
    u8 unk_00[0x10];
    u16 unk_10;
} Func0208822CEntry;

/* Returns the number of the model of room room drawn separately (flag 0x10000, probably sky or distant scenery);
 * 0xFFFF = none. */
u16 Room_GetSpecialModelIndex(s32 room) {
    Func0208822CEntry **table = (Func0208822CEntry **) &gRoomModelTable;

    return table[room]->unk_10;
}
