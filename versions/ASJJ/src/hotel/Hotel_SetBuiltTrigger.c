/* compiler: 1.2/sp2p3 -O2 */
#include "game.h"
#include "m2c.h"

/* Remembers that the end of construction of room roomIndex must set flag flagId (a single pair, at +0x336; 0x21
 * and 0x58 = empty). */
void Hotel_SetBuiltTrigger(HotelData *hotel, u8 roomIndex, s8 flagId) {
    s32 slot;
    void *pair;

    slot = 0;
    if (roomIndex == hotel->builtTriggerRoom) {
        hotel->builtTriggerRoom = 0x21U;
        hotel->builtTriggerFlag = 0x58;
    }
loop_2:
    pair = (u8 *) hotel + (slot * 2);
    if (M2C_FIELD(pair, u8 *, 0x336) == 0x21) {
        M2C_FIELD(pair, u8 *, 0x336) = roomIndex;
        M2C_FIELD(pair, s8 *, 0x337) = flagId;
        return;
    }
    slot += 1;
    if (slot >= 1) {
        return;
    }
    goto loop_2;
}
